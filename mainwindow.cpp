#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mcu_comms = new uart_mcu_comms();
    update_packet_timer_id = startTimer(15);
    update_rotation_timer_id = startTimer(5);
    initialStyleSheet_updateLabel = ui->extra_status_fr->lastUpdateValueLabel->styleSheet();
    for(int i = 0; i < Ui::max_iterations; i++)
    {
        staleTimes[i] = 0;
    }
}

MainWindow::~MainWindow()
{
    delete mcu_comms;
    killTimer(update_packet_timer_id);
    killTimer(update_rotation_timer_id);
    delete ui;
}

void MainWindow::update_packet_data_ui(bool result, QString last_update_text, QString stale_text, QString average_lag_text, float dt)
{
    QString addition;
    set_physical_packet(&mcu_comms->packet->part1, dt);
    set_electrical_packet(&mcu_comms->packet->part2, dt);
    if(result)
    {
        ui->extra_status_fr->lastUpdateValueLabel->setText(last_update_text);
        addition = "color: rgb(0,255,0);";
        addition.append(MainWindow::initialStyleSheet_updateLabel);
        hasPacketChanged = true;
    }
    else
    {
        ui->extra_status_fr->lastUpdateValueLabel->setText(last_update_text);
        addition = "color: rgb(255,0,0);";
        addition.append(initialStyleSheet_updateLabel);
    }

    ui->extra_status_fr->lastUpdateValueLabel->setStyleSheet(addition);
    ui->extra_status_fr->staleTimeValueLabel->setText(stale_text);
    ui->extra_status_fr->averageLagValueLabel->setText(average_lag_text);
}

void MainWindow::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == update_packet_timer_id)
    {
        bool result = mcu_comms->timeSinceDataReceived == 0;
        QString str;
        hasPacketChanged = false;
        std::chrono::milliseconds diff = QDateTime::currentDateTime() - last_update;
        last_update = QDateTime::currentDateTime();
        float ms = diff.count();
        mcu_comms->timeSinceDataReceived += ms;
        if(iteration >= Ui::max_iterations) { iteration = 0; }
        staleTimes[iteration++] = mcu_comms->timeSinceDataReceived;
        auto temp = last_update;
        float max = *std::max_element(std::begin(staleTimes), std::end(staleTimes));
        update_packet_data_ui(result, (temp.addMSecs(-mcu_comms->timeSinceDataReceived)).toString("HH:mm:ss"),
                              QString::asprintf("%.2f s", mcu_comms->timeSinceDataReceived / 1000.0f),
                              QString::asprintf("%.2f ms", max), ms);
    }
    else if(event->timerId() == update_rotation_timer_id
               && (mcu_comms->timeSinceDataReceived) < 10000)
    {
        float dt = (QDateTime::currentDateTime() - rot_last_update).count();
        rot_last_update = QDateTime::currentDateTime();
        QQuickItem *rootObject = ui->plane_rot_frame->view->rootObject();
        if(rootObject == nullptr)
        {
            return;
        }
        x += mcu_comms->packet->part1.gyrox * dt/1000.0f;
        y += mcu_comms->packet->part1.gyroy * dt/1000.0f;
        z += mcu_comms->packet->part1.gyroz * dt/1000.0f;
        if(x > 360)
        {
            x -= 360;
        }
        if(y > 360)
        {
            y -= 360;
        }
        if(z > 360)
        {
            z -= 360;
        }
        QVector3D newRotation(x, y, z);
        // 3. Update the QML property
        auto str =QString::asprintf("x:%.2f, y:%.2f, z:%.2f", x, y, z);
        ui->console_text->setText(str);
        ui->plane_rot_frame->setRotation(newRotation);
    }
}

void MainWindow::set_physical_packet(plane_packet_physical* part1, float dt)
{
    QTableWidgetItem* item;
    float* ptr_packet = (float*) part1;
    for(int i = 0; i < sizeof(plane_packet_physical); i+=4)
    {
        float data_part = *(ptr_packet + i/4);
        if(i <= 8)
        {
            item = ui->status_fr->findChild<QTableWidget*>("accel_widget")->item(0, i/4);
            item->setText(QString::asprintf("%.2f m/s2", data_part));
        }
        else if(i >= 12 && i <= 20)
        {
            item = ui->status_fr->findChild<QTableWidget*>("speed_widget")->item(0, (i-12)/4);
            item->setText(QString::asprintf("%.2f m/s", data_part));
        }
        else if(i >= 24 && i <= 32)
        {
            item = ui->status_fr->findChild<QTableWidget*>("gyro_widget")->item(0, (i-24)/4);
            item->setText(QString::asprintf("%.2f deg/s", data_part));
        }
        else if(i >= 36 && i <= 44)
        {
            auto itemNum = (i-36)/4;
            item = ui->status_fr->findChild<QTableWidget*>("temp_widget")->item(0, itemNum);
            auto str = QString::asprintf("%.2f", data_part);
            switch(itemNum)
            {
            case 0:
                str.append(" C");
                break;
            case 1:
                str.append(" m");
                break;
            case 2:
                str.append(" bar");
                break;
            }

            item->setText(str);
        }
    }
    double speed = sqrt(part1->speedx * part1->speedx +
                        part1->speedy * part1->speedy +
                        part1->speedz * part1->speedz);
    ui->extra_status_fr->distanceTravelled += speed * dt/1000.0f;

    ui->extra_status_fr->distanceTravelledValueLabel->setText(QString::asprintf("%.2f m", ui->extra_status_fr->distanceTravelled));
}
void MainWindow::set_electrical_packet(plane_packet_electrical* part2, float dt)
{
    QTableWidgetItem* item;
    float* ptr_packet = (float*) part2;
    for(int i = 0; i < sizeof(plane_packet_electrical); i+=4)
    {
        float data_part = *(ptr_packet + i/4);
        item = ui->status_fr->findChild<QTableWidget*>("electrical_widget")->item(i/8, i < 8 ? i/4 : (i-8)/4);
        item->setText(QString::asprintf((i/4) == 0 || (i/4) == 2 ? "%.3f V" : "%.3f A", data_part));
    }
    item = ui->status_fr->findChild<QTableWidget*>("electrical_widget")->item(0, 2);
    auto current_time = QTime::currentTime().msecsSinceStartOfDay();

    ui->status_fr->capacity_spent_mAh_battery += (part2->batcurrent * (dt)) / 3600.0f;
    ui->status_fr->capacity_spent_Joules_battery += (part2->vbat * (part2->batcurrent) * (dt/1000));
    ui->status_fr->capacity_spent_mAh_eq_solar += ((part2->solarcurrent) * (dt)) / 3600.0f;
    ui->status_fr->capacity_spent_Joules_eq_solar += (part2->vsolar * (part2->solarcurrent) * (dt/1000));

    item->setText(QString::asprintf("%.2f W", part2->batcurrent*part2->vbat));
    item = ui->status_fr->findChild<QTableWidget*>("electrical_widget")->item(1, 2);
    item->setText(QString::asprintf("%.2f W", part2->solarcurrent*part2->vsolar));

    ui->extra_status_fr->SolarEnergyDrainedValueLabel->setText(QString::asprintf("%.3f J", ui->status_fr->capacity_spent_Joules_eq_solar));
    ui->extra_status_fr->BatteryCapDrainedValueLabel->setText(QString::asprintf("%.3f J", ui->status_fr->capacity_spent_Joules_battery));

}

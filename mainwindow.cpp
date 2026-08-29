#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "location_dialog.h"
#include <QTimer>
#include <QtMath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mcu_comms = new uart_mcu_comms();
    update_packet_timer_id = startTimer(15);
    update_rotation_timer_id = startTimer(30);
    sim_plane_timer_id = startTimer(50); // 20 Hz simulation / map refresh

    initialStyleSheet_updateLabel = ui->extra_status_fr->lastUpdateValueLabel->styleSheet();
    for(int i = 0; i < Ui::max_iterations; i++)
    {
        staleTimes[i] = 0;
    }
    mcu_comms->connect_mcu("COM15", 115200);

    // Connect map coordinate dialog request
    connect(ui->map_fr, &map_widget::coordinateDialogRequested, this, &MainWindow::showCoordinateDialog);

    // Initialize plane position on map
    ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed);
    ui->map_fr->setMapCenter(plane_lat, plane_lon, 14);

    // Prompt the user to input initial coordinates at startup
    QTimer::singleShot(250, this, &MainWindow::showCoordinateDialog);
}

MainWindow::~MainWindow()
{
    delete mcu_comms;
    killTimer(update_packet_timer_id);
    killTimer(update_rotation_timer_id);
    killTimer(sim_plane_timer_id);
    delete ui;
}

void MainWindow::showCoordinateDialog()
{
    LocationDialog dlg(this);
    dlg.setCoordinates(plane_lat, plane_lon, plane_alt);

    if (dlg.exec() == QDialog::Accepted) {
        plane_lat = dlg.latitude();
        plane_lon = dlg.longitude();
        plane_alt = dlg.altitude();
        simulation_enabled = dlg.isSimulationEnabled();

        ui->map_fr->setMapCenter(plane_lat, plane_lon, dlg.zoomLevel());
        ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed);

        ui->console_text->setText(
            QString::asprintf("[TACTICAL NAV] Initialized mission coordinates at Lat: %.6f, Lon: %.6f | Alt: %.1f m",
                              plane_lat, plane_lon, plane_alt));
    }
}

void MainWindow::update_plane_coordinates(double lat, double lon, double heading, double altitude, double speed)
{
    plane_lat = lat;
    plane_lon = lon;
    plane_heading = heading;
    plane_alt = altitude;
    plane_speed = speed;
    ui->map_fr->setPlanePosition(lat, lon, heading, altitude, speed);
}

void MainWindow::update_packet_data_ui(bool result, QString last_update_text, QString stale_text, QString average_lag_text, float dt)
{
    QString addition;
    if(result)
    {
        set_physical_packet(&mcu_comms->packet->part1, dt);
        set_electrical_packet(&mcu_comms->packet->part2, dt);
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
               && (mcu_comms->timeSinceDataReceived) < 1000)
    {
        float dt = (QDateTime::currentDateTime() - rot_last_update).count();
        rot_last_update = QDateTime::currentDateTime();
        QQuickItem *rootObject = ui->plane_rot_frame->view->rootObject();
        if(rootObject == nullptr)
        {
            return;
        }
        x = mcu_comms->packet->part1.gyrox;
        y = mcu_comms->packet->part1.gyroy;
        z = mcu_comms->packet->part1.gyroz;
        QVector3D newRotation(y, z, x);
        // 3. Update the QML property
        auto str =QString::asprintf("x:%.2f, y:%.2f, z:%.2f", y, z, x);
        ui->console_text->setText(str);
        ui->plane_rot_frame->setRotation(newRotation);
    }
    else if (event->timerId() == sim_plane_timer_id && simulation_enabled)
    {
        // Smoothly simulate plane flight dynamics for demo/testing
        double dt = 0.05; // 50 ms
        plane_heading += 0.4;
        if (plane_heading >= 360.0) {
            plane_heading -= 360.0;
        }

        double hdgRad = qDegreesToRadians(plane_heading);
        // Earth radius ~ 6,378,137 m, ~ 111,319 meters per latitude degree
        double dLat = (plane_speed * dt * qCos(hdgRad)) / 111319.0;
        double latRad = qDegreesToRadians(plane_lat);
        double dLon = (plane_speed * dt * qSin(hdgRad)) / (111319.0 * qCos(latRad));

        plane_lat += dLat;
        plane_lon += dLon;

        ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed);
    }
}

void MainWindow::set_physical_packet(plane_packet_physical* part1, float dt)
{
    ui->status_fr->setPhysicalData(part1);

    double speed = sqrt(part1->speedx * part1->speedx +
                        part1->speedy * part1->speedy +
                        part1->speedz * part1->speedz);
    ui->extra_status_fr->distanceTravelled += speed * dt / 1000.0f;

    ui->extra_status_fr->distanceTravelledValueLabel->setText(
        QString::asprintf("%.2f m", ui->extra_status_fr->distanceTravelled));
}

void MainWindow::set_electrical_packet(plane_packet_electrical* part2, float dt)
{
    ui->status_fr->setElectricalData(part2);

    ui->status_fr->capacity_spent_mAh_battery += (part2->batcurrent * (dt)) / 3600.0f;
    ui->status_fr->capacity_spent_Joules_battery += (part2->vbat * (part2->batcurrent) * (dt / 1000.0f));
    ui->status_fr->capacity_spent_mAh_eq_solar += ((part2->solarcurrent) * (dt)) / 3600.0f;
    ui->status_fr->capacity_spent_Joules_eq_solar += (part2->vsolar * (part2->solarcurrent) * (dt / 1000.0f));

    ui->extra_status_fr->SolarEnergyDrainedValueLabel->setText(
        QString::asprintf("%.3f J", ui->status_fr->capacity_spent_Joules_eq_solar));
    ui->extra_status_fr->BatteryCapDrainedValueLabel->setText(
        QString::asprintf("%.3f J", ui->status_fr->capacity_spent_Joules_battery));
}

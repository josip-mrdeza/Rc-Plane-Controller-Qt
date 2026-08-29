#include "stats_widget.h"
#include "ui_stats_widget.h"

stats_widget::stats_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::stats_widget)
{
    ui->setupUi(this);
}

stats_widget::~stats_widget()
{
    delete ui;
}

void stats_widget::setPlaneName(const QString &name)
{
    QString dName = name.trimmed().isEmpty() ? "UNKNOWN" : name.trimmed().toUpper();
    ui->plane_callsign_label->setText(QString("CALLSIGN: %1").arg(dName));
    if (dName == "UNKNOWN") {
        ui->plane_callsign_label->setStyleSheet(
            "background-color: #141b24; color: #ff9100; border: 1px solid #36485c; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 4px;");
    } else {
        ui->plane_callsign_label->setStyleSheet(
            "background-color: #10241b; color: #00ffaa; border: 1px solid #00e676; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 4px;");
    }
}

void stats_widget::setPhysicalData(const plane_packet_physical *part1)
{
    if (!part1) return;

    ui->accel_x->setText(QString::asprintf("X: %+.2f", part1->accelx));
    ui->accel_y->setText(QString::asprintf("Y: %+.2f", part1->accely));
    ui->accel_z->setText(QString::asprintf("Z: %+.2f", part1->accelz));

    ui->speed_x->setText(QString::asprintf("X: %.2f", part1->speedx));
    ui->speed_y->setText(QString::asprintf("Y: %.2f", part1->speedy));
    ui->speed_z->setText(QString::asprintf("Z: %.2f", part1->speedz));

    ui->gyro_x->setText(QString::asprintf("X: %+.1f°", part1->gyrox));
    ui->gyro_y->setText(QString::asprintf("Y: %+.1f°", part1->gyroy));
    ui->gyro_z->setText(QString::asprintf("Z: %+.1f°", part1->gyroz));

    ui->temp_val->setText(QString::asprintf("%.1f °C", part1->temperature));
    ui->alt_val->setText(QString::asprintf("%.1f m", part1->altitude));
    ui->press_val->setText(QString::asprintf("%.2f bar", part1->pressure));
}

void stats_widget::setElectricalData(const plane_packet_electrical *part2)
{
    if (!part2) return;

    ui->vbat_val->setText(QString::asprintf("%.3f V", part2->vbat));
    ui->ibat_val->setText(QString::asprintf("%.3f A", part2->batcurrent));
    ui->pbat_val->setText(QString::asprintf("%.2f W", part2->vbat * part2->batcurrent));

    ui->vsolar_val->setText(QString::asprintf("%.3f V", part2->vsolar));
    ui->isolar_val->setText(QString::asprintf("%.3f A", part2->solarcurrent));
    ui->psolar_val->setText(QString::asprintf("%.2f W", part2->vsolar * part2->solarcurrent));
}

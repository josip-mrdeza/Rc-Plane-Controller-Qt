#include "stats_widget.h"
#include "ui_stats_widget.h"

stats_widget::stats_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::stats_widget)
{
    ui->setupUi(this);

    // Initialize all fields to N/A
    ui->accel_x->setText("X: N/A");
    ui->accel_y->setText("Y: N/A");
    ui->accel_z->setText("Z: N/A");

    ui->speed_x->setText("X: N/A");
    ui->speed_y->setText("Y: N/A");
    ui->speed_z->setText("Z: N/A");

    ui->gyro_x->setText("X: N/A");
    ui->gyro_y->setText("Y: N/A");
    ui->gyro_z->setText("Z: N/A");

    ui->temp_val->setText("N/A");
    ui->alt_val->setText("N/A");
    ui->press_val->setText("N/A");

    ui->vbat_val->setText("N/A");
    ui->ibat_val->setText("N/A");
    ui->pbat_val->setText("N/A");

    ui->vsolar_val->setText("N/A");
    ui->isolar_val->setText("N/A");
    ui->psolar_val->setText("N/A");

    setTelemetryStale(true, 0.0f);
}

stats_widget::~stats_widget()
{
    delete ui;
}

void stats_widget::setPlaneName(const QString &name)
{
    QString dName = name.trimmed().isEmpty() ? "UNKNOWN" : name.trimmed().toUpper();
    m_currentPlaneName = dName;
    setTelemetryStale(m_isStale, 0.0f);
}

void stats_widget::setTelemetryStale(bool isStale, float staleSeconds)
{
    m_isStale = isStale;
    if (isStale) {
        QString text = (staleSeconds > 0.0f)
            ? QString("CALLSIGN: %1  [STALE %2s]").arg(m_currentPlaneName).arg(staleSeconds, 0, 'f', 1)
            : QString("CALLSIGN: %1  [NO DATA]").arg(m_currentPlaneName);
        ui->plane_callsign_label->setText(text);
        ui->plane_callsign_label->setStyleSheet(
            "background-color: #241414; color: #ff5252; border: 1px solid #d32f2f; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 2px 4px;");
    } else {
        ui->plane_callsign_label->setText(QString("CALLSIGN: %1  [LIVE]").arg(m_currentPlaneName));
        ui->plane_callsign_label->setStyleSheet(
            "background-color: #10241b; color: #00ffaa; border: 1px solid #00e676; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 2px 4px;");
    }

    applyFieldStyles();
}

void stats_widget::applyFieldStyles()
{
    QString style = m_isStale
        ? "background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 12px; font-weight: bold; padding: 2px 1px;"
        : "background-color: #090c10; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 12px; font-weight: bold; padding: 2px 1px;";

    ui->accel_x->setStyleSheet(style);
    ui->accel_y->setStyleSheet(style);
    ui->accel_z->setStyleSheet(style);

    ui->speed_x->setStyleSheet(style);
    ui->speed_y->setStyleSheet(style);
    ui->speed_z->setStyleSheet(style);

    ui->gyro_x->setStyleSheet(style);
    ui->gyro_y->setStyleSheet(style);
    ui->gyro_z->setStyleSheet(style);

    ui->temp_val->setStyleSheet(style);
    ui->alt_val->setStyleSheet(style);
    ui->press_val->setStyleSheet(style);

    ui->vbat_val->setStyleSheet(style);
    ui->ibat_val->setStyleSheet(style);
    ui->pbat_val->setStyleSheet(style);

    ui->vsolar_val->setStyleSheet(style);
    ui->isolar_val->setStyleSheet(style);
    ui->psolar_val->setStyleSheet(style);
}

void stats_widget::setPhysicalData(const plane_packet_physical *part1)
{
    if (!part1) return;
    m_hasPhysicalData = true;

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
    m_hasElectricalData = true;

    ui->vbat_val->setText(QString::asprintf("%.3f V", part2->vbat));
    ui->ibat_val->setText(QString::asprintf("%.3f A", part2->batcurrent));
    ui->pbat_val->setText(QString::asprintf("%.2f W", part2->vbat * part2->batcurrent));

    ui->vsolar_val->setText(QString::asprintf("%.3f V", part2->vsolar));
    ui->isolar_val->setText(QString::asprintf("%.3f A", part2->solarcurrent));
    ui->psolar_val->setText(QString::asprintf("%.2f W", part2->vsolar * part2->solarcurrent));
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "plane_packet.h"
#include <QMainWindow>
#include <QDebug>
#include <QDateTime>
#include "helpers.h"
#include <qlabel.h>
#include <qstyle.h>
#include <qtablewidget.h>
#include <QQuickItem>
#include "uart_mcu_comms.h"
#include "QtConcurrent"

QT_BEGIN_NAMESPACE
namespace Ui {
const int max_iterations = 25;
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    uart_mcu_comms* mcu_comms;
    uart_mcu_comms* controller_comms;

    int update_packet_timer_id;
    int update_rotation_timer_id;
    Ui::MainWindow *ui;
    QString initialStyleSheet_updateLabel;
    QDateTime last_update;
    QDateTime rot_last_update;

    void set_physical_packet(plane_packet_physical *part1, float dt);
    void set_electrical_packet(plane_packet_electrical *part2, float dt);
    void update_packet_data_ui(bool result, QString last_update_text, QString stale_text, QString average_lag_text, float dt);
    void update_plane_coordinates(double lat, double lon, double heading = 0.0, double altitude = 0.0, double speed = 0.0);
    void update_controller_coordinates(double lat, double lon, double altitude = 0.0);
    void update_controller_ui();

public slots:
    void onPlaneNameReceived(const QString &name);
    void onPlaneGpsReceived(double lat, double lon, double alt);
    void onControllerGpsReceived(double lat, double lon, double alt);
    void onControllerMetricsReceived(float rssi, float snr);
    void onRadioMetricsReceived(float rssi, float snr);
    void onTelemetryPacketReceived();
    void onControllerConnectClicked();
    void onControllerCenterClicked();
    void refreshSerialPorts();

protected:
    void timerEvent(QTimerEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

signals:
    QString print();

private:
    float x=0,y=0,z=0;
    int iteration = 0;
    float staleTimes[Ui::max_iterations];
    bool hasPacketChanged;

    // Plane navigation and identity state
    QString plane_name = "UNKNOWN";
    double plane_lat = 45.8150;
    double plane_lon = 15.9819;
    double plane_alt = 150.0;
    double plane_heading = 45.0;
    double plane_speed = 0.0;

    // Controller navigation and radio link state
    double controller_lat = 45.8150;
    double controller_lon = 15.9819;
    double controller_alt = 135.0;
    bool controller_has_gps = false;
    float controller_rssi = -65.0f;
    float controller_snr = 10.0f;
};
#endif // MAINWINDOW_H

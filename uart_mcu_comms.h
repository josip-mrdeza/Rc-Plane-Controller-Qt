#ifndef UART_MCU_COMMS_H
#define UART_MCU_COMMS_H

#include "plane_packet.h"
#include <QObject>
#include <QThreadPool>
#include <QtSerialPort/QSerialPort>
#include <QQueue>

class uart_mcu_comms : public QObject
{
    Q_OBJECT

public:
    explicit uart_mcu_comms(QObject *parent = nullptr);
    ~uart_mcu_comms();

    bool connect_mcu(const QString &portId, int baudRate = 115200);
    void disconnect_mcu();
    bool isConnected() const;

    plane_packet* packet;
    controller_packet* ctrl_packet;
    QThreadPool* mcu_thread_pool;
    QSerialPort* port;
    QQueue<QString> queue;
    float timeSinceDataReceived = 0;

    void parseTelemetryLine(const QString &line);

signals:
    void planeNameReceived(const QString &name);
    void planeGpsReceived(double lat, double lon, double alt);
    void controllerGpsReceived(double lat, double lon, double alt);
    void controllerMetricsReceived(float rssi, float snr);
    void radioMetricsReceived(float rssi, float snr);
    void telemetryPacketReceived();
    void rawLineReceived(const QString &line);
    void connectionStatusChanged(bool connected, const QString &portName);

public slots:
    void onDataReceived();
};

#endif // UART_MCU_COMMS_H

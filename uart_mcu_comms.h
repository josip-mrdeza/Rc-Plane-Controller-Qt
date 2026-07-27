#ifndef UART_MCU_COMMS_H
#define UART_MCU_COMMS_H
#include "plane_packet.h"
#include <QFuture>
#include <QtSerialPort/qserialportglobal.h>
#include <QtSerialPort/qserialport.h>
#include <QtSerialPort/QSerialPort>
#include <QQueue>
class uart_mcu_comms : public QObject
{
    Q_OBJECT
public:
    uart_mcu_comms();
    void connect_mcu(const char* portId, int baudRate);
    plane_packet* packet;
    QThreadPool* mcu_thread_pool;
    QSerialPort* port;
    QQueue<QString> queue;
    float timeSinceDataReceived = 0;
public slots:
    void onDataReceived();
};

#endif // UART_MCU_COMMS_H

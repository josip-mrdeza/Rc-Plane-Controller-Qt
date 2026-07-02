#include "uart_mcu_comms.h"

uart_mcu_comms::uart_mcu_comms() {
    packet = new plane_packet();
    mcu_thread_pool = new QThreadPool();
    mcu_thread_pool->setMaxThreadCount(2);
}

void uart_mcu_comms::onDataReceived()
{
    QByteArray data = port->readAll();
    if(data.size() != sizeof(plane_packet))
    {
        qWarning("Uart data does not match plane packet size!");
        return;
    }
    memcpy(&packet, data.constData(), sizeof(plane_packet));
    timeSinceDataReceived = 0;
}
void uart_mcu_comms::connect_mcu(char* portId, int baudRate)
{
    port = new QSerialPort(QString(portId));
    port->setBaudRate(115200);
    connect(port, &QSerialPort::readyRead, this, &uart_mcu_comms::onDataReceived, Qt::ConnectionType::QueuedConnection);
}

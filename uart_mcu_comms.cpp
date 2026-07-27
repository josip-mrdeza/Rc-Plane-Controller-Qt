#include "uart_mcu_comms.h"

uart_mcu_comms::uart_mcu_comms() {
    packet = new plane_packet();
    mcu_thread_pool = new QThreadPool();
    mcu_thread_pool->setMaxThreadCount(2);
}

void uart_mcu_comms::onDataReceived()
{
    while(port->canReadLine())
    {
        QByteArray data = port->readLine();
        QList<QByteArray> splitArr = data.split(';');
        for(int i = 0; i < 9; i++)
        {
            auto arri = splitArr.at(i);
            bool conv_ok = 0;
            auto str = QString(arri).remove(0,2);
            float val = str.toFloat(&conv_ok);
            if(conv_ok)
            {
                auto packet_ptr = (float*) &packet->part1;
                *(packet_ptr+i) = val;
                //qDebug() << "Wrote " << val << " to index: " << i;
            }
            else
            {
                //qDebug() << "Failed to convert str " << str << " to float.";
            }
        }
        //qDebug() << "Packet received.";
        //memcpy(&packet, data.constData(), sizeof(plane_packet));
        timeSinceDataReceived = 0;
    }
}
void uart_mcu_comms::connect_mcu(const char* portId, int baudRate)
{
    port = new QSerialPort(QString(portId));
    port->setBaudRate(115200);
    connect(port, &QSerialPort::readyRead, this, &uart_mcu_comms::onDataReceived, Qt::ConnectionType::QueuedConnection);
    port->setPortName(portId);
    port->setBaudRate(baudRate);
    port->setDataBits(QSerialPort::DataBits::Data8);
    port->setParity(QSerialPort::Parity::NoParity);
    port->setStopBits(QSerialPort::StopBits::OneStop);
    port->setFlowControl(QSerialPort::NoFlowControl);

    if (!port->open(QIODevice::ReadWrite)) {
        qDebug() << "Failed to open port:" << port->errorString();
    }

    qDebug() << "Connected to" << portId;
}

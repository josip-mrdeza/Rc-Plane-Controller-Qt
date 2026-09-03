#include "uart_mcu_comms.h"
#include <QDebug>
#include <QStringList>

uart_mcu_comms::uart_mcu_comms(QObject *parent)
    : QObject(parent)
    , packet(new plane_packet())
    , ctrl_packet(new controller_packet())
    , mcu_thread_pool(new QThreadPool(this))
    , port(nullptr)
{
    mcu_thread_pool->setMaxThreadCount(2);
}

uart_mcu_comms::~uart_mcu_comms()
{
    disconnect_mcu();
    delete packet;
    delete ctrl_packet;
}

bool uart_mcu_comms::isConnected() const
{
    return (port != nullptr && port->isOpen());
}

bool uart_mcu_comms::connect_mcu(const QString &portId, int baudRate)
{
    disconnect_mcu();

    port = new QSerialPort(portId, this);
    port->setBaudRate(baudRate);
    port->setDataBits(QSerialPort::Data8);
    port->setParity(QSerialPort::NoParity);
    port->setStopBits(QSerialPort::OneStop);
    port->setFlowControl(QSerialPort::NoFlowControl);

    connect(port, &QSerialPort::readyRead, this, &uart_mcu_comms::onDataReceived, Qt::QueuedConnection);

    if (!port->open(QIODevice::ReadWrite)) {
        qDebug() << "Failed to open port:" << portId << port->errorString();
        emit connectionStatusChanged(false, portId);
        return false;
    }

    qDebug() << "Connected to UART:" << portId;
    emit connectionStatusChanged(true, portId);
    return true;
}

void uart_mcu_comms::disconnect_mcu()
{
    if (port) {
        if (port->isOpen()) {
            port->close();
        }
        port->deleteLater();
        port = nullptr;
    }
}

void uart_mcu_comms::onDataReceived()
{
    if (!port) return;

    while (port->canReadLine()) {
        QByteArray data = port->readLine();
        QString line = QString::fromUtf8(data).trimmed();
        if (line.isEmpty()) continue;

        parseTelemetryLine(line);
        timeSinceDataReceived = 0;
    }
}

void uart_mcu_comms::parseTelemetryLine(const QString &line)
{
    emit rawLineReceived(line);

    // Check for NMEA sentences ($GPGGA, $GPRMC, etc.)
    if (line.startsWith("$GP") || line.startsWith("$GN")) {
        QStringList nmea = line.split(',');
        if (nmea.size() >= 6 && (nmea[0].endsWith("GGA") || nmea[0].endsWith("RMC"))) {
            QString rawLat = nmea[2];
            QString latDir = nmea[3];
            QString rawLon = nmea[4];
            QString lonDir = nmea[5];

            if (!rawLat.isEmpty() && !rawLon.isEmpty()) {
                double latDeg = rawLat.left(2).toDouble() + rawLat.mid(2).toDouble() / 60.0;
                if (latDir == "S") latDeg = -latDeg;
                double lonDeg = rawLon.left(3).toDouble() + rawLon.mid(3).toDouble() / 60.0;
                if (lonDir == "W") lonDeg = -lonDeg;

                double alt = 0.0;
                if (nmea.size() >= 10 && nmea[0].endsWith("GGA")) {
                    alt = nmea[9].toDouble();
                }

                // If on controller port or line contains controller tag
                if (line.contains("CTRL") || line.contains("GCS")) {
                    ctrl_packet->lat = latDeg;
                    ctrl_packet->lon = lonDeg;
                    ctrl_packet->alt = alt;
                    ctrl_packet->has_gps = true;
                    emit controllerGpsReceived(latDeg, lonDeg, alt);
                } else {
                    packet->lat = latDeg;
                    packet->lon = lonDeg;
                    packet->alt = alt;
                    packet->has_gps = true;
                    emit planeGpsReceived(latDeg, lonDeg, alt);
                }
            }
        }
        return;
    }

    // Standard semicolon-delimited telemetry stream
    QStringList tokens = line.split(';', Qt::SkipEmptyParts);

    for (int i = 0; i < tokens.size(); ++i) {
        QString token = tokens.at(i).trimmed();
        if (token.length() < 2) continue;

        // 1. Plane Name Identification (e.g. idSkyRanger, nmAlpha, name:Falcon, pl:Drone1)
        if (token.startsWith("id", Qt::CaseInsensitive)) {
            QString name = token.mid(2).trimmed();
            if (!name.isEmpty()) {
                packet->plane_name = name;
                packet->has_name = true;
                emit planeNameReceived(name);
                continue;
            }
        } else if (token.startsWith("nm", Qt::CaseInsensitive)) {
            QString name = token.mid(2).trimmed();
            if (!name.isEmpty()) {
                packet->plane_name = name;
                packet->has_name = true;
                emit planeNameReceived(name);
                continue;
            }
        } else if (token.startsWith("name:", Qt::CaseInsensitive)) {
            QString name = token.mid(5).trimmed();
            if (!name.isEmpty()) {
                packet->plane_name = name;
                packet->has_name = true;
                emit planeNameReceived(name);
                continue;
            }
        }

        // 2. Controller Location (e.g. clt45.8150, clo15.9819, cal135.0, c_lat:..., c_lon:...)
        if (token.startsWith("clt", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(3).toDouble(&ok);
            if (ok && val != -1.0) {
                ctrl_packet->lat = val;
                ctrl_packet->has_gps = true;
                emit controllerGpsReceived(ctrl_packet->lat, ctrl_packet->lon, ctrl_packet->alt);
            }
            continue;
        }
        if (token.startsWith("clo", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(3).toDouble(&ok);
            if (ok && val != -1.0) {
                ctrl_packet->lon = val;
                ctrl_packet->has_gps = true;
                emit controllerGpsReceived(ctrl_packet->lat, ctrl_packet->lon, ctrl_packet->alt);
            }
            continue;
        }
        if (token.startsWith("cal", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(3).toDouble(&ok);
            if (ok && val != -1.0) {
                ctrl_packet->alt = val;
            }
            continue;
        }

        // 3. Plane Coordinates (e.g. lt45.8150, lo15.9819, al150.0)
        if (token.startsWith("lt", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(2).toDouble(&ok);
            if (ok && val != -1.0) {
                packet->lat = val;
                packet->has_gps = true;
                emit planeGpsReceived(packet->lat, packet->lon, packet->alt);
            }
            continue;
        }
        if (token.startsWith("lo", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(2).toDouble(&ok);
            if (ok && val != -1.0) {
                packet->lon = val;
                packet->has_gps = true;
                emit planeGpsReceived(packet->lat, packet->lon, packet->alt);
            }
            continue;
        }
        if (token.startsWith("al", Qt::CaseInsensitive)) {
            bool ok = false;
            double val = token.mid(2).toDouble(&ok);
            if (ok && val != -1.0) {
                packet->alt = val;
            }
            continue;
        }

        // 4. Radio Metrics (e.g. rs-68, sn10.2, rssi:-68, snr:10.2)
        if (token.startsWith("rs", Qt::CaseInsensitive) || token.startsWith("rssi:", Qt::CaseInsensitive)) {
            int offset = token.startsWith("rssi:", Qt::CaseInsensitive) ? 5 : 2;
            bool ok = false;
            float val = token.mid(offset).toFloat(&ok);
            if (ok) {
                packet->rssi = val;
                packet->has_radio_metrics = true;
                ctrl_packet->rssi = val;
                ctrl_packet->has_radio_metrics = true;
                emit controllerMetricsReceived(ctrl_packet->rssi, ctrl_packet->snr);
                emit radioMetricsReceived(packet->rssi, packet->snr);
            }
            continue;
        }
        if (token.startsWith("sn", Qt::CaseInsensitive) || token.startsWith("snr:", Qt::CaseInsensitive)) {
            int offset = token.startsWith("snr:", Qt::CaseInsensitive) ? 4 : 2;
            bool ok = false;
            float val = token.mid(offset).toFloat(&ok);
            if (ok) {
                packet->snr = val;
                packet->has_radio_metrics = true;
                ctrl_packet->snr = val;
                ctrl_packet->has_radio_metrics = true;
                emit controllerMetricsReceived(ctrl_packet->rssi, ctrl_packet->snr);
                emit radioMetricsReceived(packet->rssi, packet->snr);
            }
            continue;
        }

        // 5. Kinematic & Environmental Telemetry
        QString prefix = token.left(2).toLower();
        bool numOk = false;
        float numVal = token.mid(2).toFloat(&numOk);
        if (!numOk) continue;

        if (prefix == "ax") packet->part1.accelx = numVal;
        else if (prefix == "ay") packet->part1.accely = numVal;
        else if (prefix == "az") packet->part1.accelz = numVal;
        else if (prefix == "vx") {
            packet->part1.speedx = numVal;
            packet->speed = std::sqrt(packet->part1.speedx * packet->part1.speedx +
                                      packet->part1.speedy * packet->part1.speedy +
                                      packet->part1.speedz * packet->part1.speedz);
        }
        else if (prefix == "vy") {
            packet->part1.speedy = numVal;
            packet->speed = std::sqrt(packet->part1.speedx * packet->part1.speedx +
                                      packet->part1.speedy * packet->part1.speedy +
                                      packet->part1.speedz * packet->part1.speedz);
        }
        else if (prefix == "vz") {
            packet->part1.speedz = numVal;
            packet->speed = std::sqrt(packet->part1.speedx * packet->part1.speedx +
                                      packet->part1.speedy * packet->part1.speedy +
                                      packet->part1.speedz * packet->part1.speedz);
        }
        else if (prefix == "gx") packet->part1.gyrox = numVal;
        else if (prefix == "gy") packet->part1.gyroy = numVal;
        else if (prefix == "gz" || prefix == "rz" || prefix == "hd") {
            packet->part1.gyroz = numVal;
            packet->heading = std::fmod(static_cast<double>(numVal) + 360.0, 360.0);
        }
        else if (prefix == "tm") packet->part1.temperature = numVal;
        else if (prefix == "pr") packet->part1.pressure = numVal;
        else if (prefix == "vb") packet->part2.vbat = numVal;
        else if (prefix == "ib") {
            packet->part2.batcurrent = numVal;
            // Convention (+ for charging, - for discharging)
            packet->part2.net_current = (numVal > 0.0f && token.contains('+')) ? numVal : -qAbs(numVal);
        }
        else if (prefix == "vs") packet->part2.vsolar = numVal;
        else if (prefix == "is") {
            packet->part2.solarcurrent = numVal;
            // Solar harvest contributes to charging current
            if (numVal > 0.0f) {
                packet->part2.net_current = numVal - qAbs(packet->part2.batcurrent);
            }
        }
        else if (prefix.startsWith('c') && prefix.at(1).isDigit()) {
            int cellNum = prefix.at(1).digitValue();
            if (cellNum >= 1 && cellNum <= 12) {
                QString valStr = token.mid(2);
                if (valStr.startsWith(':') || valStr.startsWith('=')) valStr = valStr.mid(1);
                bool cOk = false;
                float cVolt = valStr.trimmed().toFloat(&cOk);
                if (cOk && cVolt > 0.5f && cVolt < 6.0f) {
                    if (packet->part2.cell_voltages.size() < cellNum) {
                        packet->part2.cell_voltages.resize(cellNum);
                    }
                    packet->part2.cell_voltages[cellNum - 1] = cVolt;
                    packet->part2.has_cell_voltages = true;
                }
            }
        }
    }

    emit telemetryPacketReceived();
}

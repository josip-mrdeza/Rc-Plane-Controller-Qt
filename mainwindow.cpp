#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTimer>
#include <QtMath>
#include <cmath>
#include <QSerialPortInfo>
#include <QShortcut>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    mcu_comms = new uart_mcu_comms(this);
    controller_comms = new uart_mcu_comms(this);

    update_packet_timer_id = startTimer(15);
    update_rotation_timer_id = startTimer(30);

    initialStyleSheet_updateLabel = ui->extra_status_fr->lastUpdateValueLabel->styleSheet();
    for(int i = 0; i < Ui::max_iterations; i++)
    {
        staleTimes[i] = 0;
    }

    // Connect Plane MCU UART
    mcu_comms->connect_mcu("COM15", 115200);

    // Connect Plane MCU telemetry signals
    connect(mcu_comms, &uart_mcu_comms::planeNameReceived, this, &MainWindow::onPlaneNameReceived);
    connect(mcu_comms, &uart_mcu_comms::planeGpsReceived, this, &MainWindow::onPlaneGpsReceived);
    connect(mcu_comms, &uart_mcu_comms::controllerGpsReceived, this, &MainWindow::onControllerGpsReceived);
    connect(mcu_comms, &uart_mcu_comms::controllerMetricsReceived, this, &MainWindow::onControllerMetricsReceived);
    connect(mcu_comms, &uart_mcu_comms::radioMetricsReceived, this, &MainWindow::onRadioMetricsReceived);
    connect(mcu_comms, &uart_mcu_comms::telemetryPacketReceived, this, &MainWindow::onTelemetryPacketReceived);

    // Connect Controller UART signals
    connect(controller_comms, &uart_mcu_comms::controllerGpsReceived, this, &MainWindow::onControllerGpsReceived);
    connect(controller_comms, &uart_mcu_comms::controllerMetricsReceived, this, &MainWindow::onControllerMetricsReceived);
    connect(controller_comms, &uart_mcu_comms::radioMetricsReceived, this, &MainWindow::onRadioMetricsReceived);
    connect(controller_comms, &uart_mcu_comms::planeGpsReceived, this, &MainWindow::onPlaneGpsReceived);
    connect(controller_comms, &uart_mcu_comms::planeNameReceived, this, &MainWindow::onPlaneNameReceived);
    connect(controller_comms, &uart_mcu_comms::telemetryPacketReceived, this, &MainWindow::onTelemetryPacketReceived);

    // Connect Controller UI controls
    connect(ui->ctrl_refresh_btn, &QPushButton::clicked, this, &MainWindow::refreshSerialPorts);
    connect(ui->ctrl_connect_btn, &QPushButton::clicked, this, &MainWindow::onControllerConnectClicked);
    connect(ui->ctrl_center_map_btn, &QPushButton::clicked, this, &MainWindow::onControllerCenterClicked);

    // Connect menubar actions
    connect(ui->menuSearchRc, &QMenu::aboutToShow, this, [this]() {
        refreshSerialPorts();
        ui->console_text->setText("[UART] Serial ports refreshed");
    });
    connect(ui->menuCloseConnection, &QMenu::aboutToShow, this, [this]() {
        mcu_comms->disconnect_mcu();
        controller_comms->disconnect_mcu();
        update_controller_ui();
        ui->console_text->setText("[UART] All serial connections closed");
    });

    connect(ui->menuPidTuning, &QMenu::aboutToShow, this, [this]() {
        ui->tab_widget_right->setCurrentWidget(ui->pid_tab);
        ui->console_text->setText("[UI] Switched to PID & Actuator Configuration View");
    });

    // Connect PID configuration panel signals
    connect(ui->pid_config_fr, &pid_config_widget::statusMessageLogged, this, [this](const QString &msg) {
        ui->console_text->setText(msg);
    });

    connect(ui->pid_config_fr, &pid_config_widget::uploadPidRequested, this,
        [this](const QString &actuatorId, double kp, double ki, double kd, double ff) {
            QString cmd = QString("CMD:PID;ACT=%1;KP=%.3f;KI=%.3f;KD=%.3f;FF=%.3f\r\n")
                              .arg(actuatorId).arg(kp).arg(ki).arg(kd).arg(ff);
            if (mcu_comms->isConnected()) {
                if (mcu_comms->port) {
                    mcu_comms->port->write(cmd.toUtf8());
                }
                ui->console_text->setText(QString("[UART: TX] Uploaded PID for %1").arg(actuatorId));
            } else {
                ui->console_text->setText(QString("[UART: OFFLINE] Saved PID profile for %1 (MCU not connected)").arg(actuatorId));
            }
        });

    connect(ui->pid_config_fr, &pid_config_widget::fetchPidRequested, this,
        [this](const QString &actuatorId) {
            QString cmd = QString("CMD:GET_PID;ACT=%1\r\n").arg(actuatorId);
            if (mcu_comms->isConnected()) {
                if (mcu_comms->port) {
                    mcu_comms->port->write(cmd.toUtf8());
                }
                ui->console_text->setText(QString("[UART: TX] Requesting PID for %1").arg(actuatorId));
            } else {
                ui->console_text->setText(QString("[UART: OFFLINE] Cannot fetch PID (MCU not connected)"));
            }
        });

    connect(ui->menuBattery, &QMenu::aboutToShow, this, [this]() {
        ui->tab_widget_right->setCurrentWidget(ui->battery_tab);
        ui->console_text->setText("[UI] Switched to Battery & Power Analytics View");
    });

    // Application-wide Ctrl+Z shortcut event filter for waypoint undo
    qApp->installEventFilter(this);

    connect(ui->map_fr, &map_widget::waypointActionUndone, this, [this](int count) {
        ui->console_text->setText(QString("[NAV: UNDO] Reverted last waypoint action (%1 active waypoints)").arg(count));
    });

    // Initialize extra status widgets to N/A with full tactical border boxes
    QString valStaleAmberStyle = "background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;";
    QString valStaleRedStyle = "background-color: #241414; color: #ff5252; border: 1px solid #d32f2f; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;";

    ui->extra_status_fr->lastUpdateValueLabel->setText("N/A (DISCONNECTED)");
    ui->extra_status_fr->lastUpdateValueLabel->setStyleSheet(valStaleRedStyle);
    ui->extra_status_fr->staleTimeValueLabel->setText("N/A [NO LINK]");
    ui->extra_status_fr->staleTimeValueLabel->setStyleSheet(valStaleRedStyle);
    ui->extra_status_fr->averageLagValueLabel->setText("N/A");
    ui->extra_status_fr->averageLagValueLabel->setStyleSheet(valStaleAmberStyle);
    ui->extra_status_fr->distanceTravelledValueLabel->setText("N/A");
    ui->extra_status_fr->distanceTravelledValueLabel->setStyleSheet(valStaleAmberStyle);
    ui->extra_status_fr->BatteryCapDrainedValueLabel->setText("N/A");
    ui->extra_status_fr->BatteryCapDrainedValueLabel->setStyleSheet(valStaleAmberStyle);
    ui->extra_status_fr->SolarEnergyDrainedValueLabel->setText("N/A");
    ui->extra_status_fr->SolarEnergyDrainedValueLabel->setStyleSheet(valStaleAmberStyle);

    // Initialize plane & controller markers on map (hasGps = false until UART data arrives)
    ui->map_fr->setPlaneName(plane_name); // Starts as "UNKNOWN"
    ui->status_fr->setPlaneName(plane_name);
    ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed, false);
    ui->map_fr->setControllerPosition(controller_lat, controller_lon, controller_alt, false);
    ui->map_fr->setTelemetryStale(true, 0.0f);
    ui->map_fr->setUartConnected(mcu_comms->isConnected());
    ui->status_fr->setTelemetryStale(true, 0.0f);
    ui->map_fr->setMapCenter(plane_lat, plane_lon, 14);

    // Initialize controller tab
    refreshSerialPorts();
    update_controller_ui();
}

MainWindow::~MainWindow()
{
    killTimer(update_packet_timer_id);
    killTimer(update_rotation_timer_id);
    delete ui;
}

void MainWindow::refreshSerialPorts()
{
    ui->ctrl_port_combo->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const auto &info : ports) {
        ui->ctrl_port_combo->addItem(info.portName());
    }
    if (ui->ctrl_port_combo->count() == 0) {
        ui->ctrl_port_combo->addItem("COM16");
        ui->ctrl_port_combo->addItem("COM15");
        ui->ctrl_port_combo->addItem("COM3");
    }
}

void MainWindow::onControllerConnectClicked()
{
    if (controller_comms->isConnected()) {
        controller_comms->disconnect_mcu();
        ui->ctrl_connect_btn->setText("CONNECT");
        ui->ctrl_connect_btn->setStyleSheet(
            "background-color: #11283a; color: #00e5ff; border: 1px solid #00b0ff; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;");
        ui->ctrl_status_lbl->setText("STATUS: DISCONNECTED");
        ui->console_text->setText("[UART: CONTROLLER] Disconnected");
    } else {
        QString port = ui->ctrl_port_combo->currentText();
        if (port.isEmpty()) port = "COM16";

        if (controller_comms->connect_mcu(port, 115200)) {
            ui->ctrl_connect_btn->setText("DISCONNECT");
            ui->ctrl_connect_btn->setStyleSheet(
                "background-color: #381a1a; color: #ff5252; border: 1px solid #ff5252; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;");
            ui->ctrl_status_lbl->setText(QString("STATUS: ONLINE (%1)").arg(port));
            ui->console_text->setText(QString("[UART: CONTROLLER] Connected to %1 @ 115200").arg(port));
        } else {
            ui->ctrl_status_lbl->setText("STATUS: PORT OPEN FAILED");
            ui->console_text->setText(QString("[UART: CONTROLLER] Failed to open %1").arg(port));
        }
    }
}

void MainWindow::onControllerCenterClicked()
{
    ui->map_fr->centerOnController();
    ui->console_text->setText("[NAV: MAP] Centered on Operator (Controller) coordinates");
}

void MainWindow::onPlaneNameReceived(const QString &name)
{
    QString trimmed = name.trimmed();
    if (trimmed.isEmpty()) return;

    plane_name = trimmed.toUpper();
    ui->map_fr->setPlaneName(plane_name);
    ui->status_fr->setPlaneName(plane_name);
    ui->console_text->setText(QString("[TELEM: PLANE IDENT] Identified Aircraft: %1").arg(plane_name));
}

void MainWindow::onPlaneGpsReceived(double lat, double lon, double alt)
{
    plane_lat = lat;
    plane_lon = lon;
    plane_alt = alt;
    ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed, true);
    update_controller_ui();
}

void MainWindow::onControllerGpsReceived(double lat, double lon, double alt)
{
    controller_lat = lat;
    controller_lon = lon;
    controller_alt = alt;
    controller_has_gps = true;

    ui->map_fr->setControllerPosition(controller_lat, controller_lon, controller_alt, true);
    update_controller_ui();
    ui->console_text->setText(
        QString::asprintf("[TELEM: CONTROLLER GPS] Updated location to Lat: %.6f, Lon: %.6f", lat, lon));
}

void MainWindow::onControllerMetricsReceived(float rssi, float snr)
{
    controller_rssi = rssi;
    controller_snr = snr;
    ui->map_fr->setRadioMetrics(rssi, snr);
    update_controller_ui();
}

void MainWindow::onRadioMetricsReceived(float rssi, float snr)
{
    controller_rssi = rssi;
    controller_snr = snr;
    ui->map_fr->setRadioMetrics(rssi, snr);
    update_controller_ui();
}

void MainWindow::onTelemetryPacketReceived()
{
    bool hasGps = (mcu_comms->packet->has_gps && mcu_comms->packet->lat != 0.0);
    if (hasGps) {
        plane_lat = mcu_comms->packet->lat;
        plane_lon = mcu_comms->packet->lon;
        plane_alt = mcu_comms->packet->alt;
    }
    if (mcu_comms->packet->speed > 0.0) {
        plane_speed = mcu_comms->packet->speed;
    }
    plane_heading = mcu_comms->packet->heading;

    ui->map_fr->setPlanePosition(plane_lat, plane_lon, plane_heading, plane_alt, plane_speed, hasGps);
    ui->map_fr->setTelemetryStale(false, 0.0f);
    ui->status_fr->setTelemetryStale(false, 0.0f);
    update_controller_ui();
}

void MainWindow::update_controller_ui()
{
    bool planeUartOpen = (mcu_comms && mcu_comms->isConnected());
    bool ctrlUartOpen = (controller_comms && controller_comms->isConnected());
    float staleSec = mcu_comms ? (mcu_comms->timeSinceDataReceived / 1000.0f) : 999.0f;
    bool isStale = (mcu_comms == nullptr || mcu_comms->timeSinceDataReceived > 1500.0f);

    ui->map_fr->setUartConnected(planeUartOpen || ctrlUartOpen);

    // 1. Dynamic UART Connection & Listening State
    if (ctrlUartOpen) {
        if (!isStale) {
            ui->ctrl_status_lbl->setText(QString("STATUS: ONLINE // %1 (RECEIVING)").arg(controller_comms->port->portName()));
            ui->ctrl_status_lbl->setStyleSheet("background-color: #0b1c14; color: #00ffaa; border: 1px solid #00e676; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;");
        } else {
            ui->ctrl_status_lbl->setText(QString("STATUS: %1 OPEN // AWAITING TELEMETRY (%2s)").arg(controller_comms->port->portName()).arg(staleSec, 0, 'f', 1));
            ui->ctrl_status_lbl->setStyleSheet("background-color: #241a0b; color: #ffb300; border: 1px solid #b28704; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;");
        }
    } else if (planeUartOpen) {
        if (!isStale) {
            ui->ctrl_status_lbl->setText(QString("STATUS: MAIN UART ACTIVE // %1 (RECEIVING)").arg(mcu_comms->port->portName()));
            ui->ctrl_status_lbl->setStyleSheet("background-color: #0b1c14; color: #00ffaa; border: 1px solid #00e676; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;");
        } else {
            ui->ctrl_status_lbl->setText(QString("STATUS: %1 CONNECTED // AWAITING TELEMETRY (%2s)").arg(mcu_comms->port->portName()).arg(staleSec, 0, 'f', 1));
            ui->ctrl_status_lbl->setStyleSheet("background-color: #241a0b; color: #ffb300; border: 1px solid #b28704; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;");
        }
    } else {
        ui->ctrl_status_lbl->setText("STATUS: DISCONNECTED // NO UART PORT OPEN");
        ui->ctrl_status_lbl->setStyleSheet("background-color: #241414; color: #ff5252; border: 1px solid #d32f2f; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;");
    }

    // 2. Controller GPS Location
    if (controller_has_gps) {
        if (isStale) {
            ui->ctrl_lat_val->setText(QString("%1° %2 [STALE]").arg(qAbs(controller_lat), 9, 'f', 6).arg(controller_lat >= 0 ? "N" : "S"));
            ui->ctrl_lon_val->setText(QString("%1° %2 [STALE]").arg(qAbs(controller_lon), 9, 'f', 6).arg(controller_lon >= 0 ? "E" : "W"));
            ui->ctrl_alt_val->setText(QString::asprintf("%.1f m MSL [STALE]", controller_alt));
            ui->ctrl_lat_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_lon_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_alt_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        } else {
            ui->ctrl_lat_val->setText(QString("%1° %2").arg(qAbs(controller_lat), 9, 'f', 6).arg(controller_lat >= 0 ? "N" : "S"));
            ui->ctrl_lon_val->setText(QString("%1° %2").arg(qAbs(controller_lon), 9, 'f', 6).arg(controller_lon >= 0 ? "E" : "W"));
            ui->ctrl_alt_val->setText(QString::asprintf("%.1f m MSL", controller_alt));
            ui->ctrl_lat_val->setStyleSheet("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_lon_val->setStyleSheet("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_alt_val->setStyleSheet("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        }
    } else {
        ui->ctrl_lat_val->setText("N/A (AWAITING UART GPS)");
        ui->ctrl_lon_val->setText("N/A (AWAITING UART GPS)");
        ui->ctrl_alt_val->setText("N/A (AWAITING UART GPS)");
        ui->ctrl_lat_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        ui->ctrl_lon_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        ui->ctrl_alt_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
    }

    // 3. Line of Sight (Range & Azimuth)
    bool planeHasGps = (mcu_comms && mcu_comms->packet->has_gps);
    if (planeHasGps && controller_has_gps) {
        double dLat = qDegreesToRadians(plane_lat - controller_lat);
        double dLon = qDegreesToRadians(plane_lon - controller_lon);
        double lat1R = qDegreesToRadians(controller_lat);
        double lat2R = qDegreesToRadians(plane_lat);

        double a = qSin(dLat / 2.0) * qSin(dLat / 2.0) +
                   qCos(lat1R) * qCos(lat2R) * qSin(dLon / 2.0) * qSin(dLon / 2.0);
        double c = 2.0 * qAtan2(qSqrt(a), qSqrt(1.0 - a));
        double distMeters = 6371000.0 * c;

        double y = qSin(dLon) * qCos(lat2R);
        double x = qCos(lat1R) * qSin(lat2R) - qSin(lat1R) * qCos(lat2R) * qCos(dLon);
        double bearingDeg = std::fmod(qRadiansToDegrees(qAtan2(y, x)) + 360.0, 360.0);

        QString distStr = (distMeters >= 1000.0)
            ? QString::asprintf("%.2f km", distMeters / 1000.0)
            : QString::asprintf("%.1f m", distMeters);

        const char* cardinal = "N";
        if (bearingDeg >= 22.5 && bearingDeg < 67.5) cardinal = "NE";
        else if (bearingDeg >= 67.5 && bearingDeg < 112.5) cardinal = "E";
        else if (bearingDeg >= 112.5 && bearingDeg < 157.5) cardinal = "SE";
        else if (bearingDeg >= 157.5 && bearingDeg < 202.5) cardinal = "S";
        else if (bearingDeg >= 202.5 && bearingDeg < 247.5) cardinal = "SW";
        else if (bearingDeg >= 247.5 && bearingDeg < 292.5) cardinal = "W";
        else if (bearingDeg >= 292.5 && bearingDeg < 337.5) cardinal = "NW";

        if (isStale) {
            ui->ctrl_plane_dist_val->setText(distStr + " [STALE]");
            ui->ctrl_azimuth_val->setText(QString::asprintf("%03d° (%s) [STALE]", static_cast<int>(bearingDeg), cardinal));
            ui->ctrl_plane_dist_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_azimuth_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        } else {
            ui->ctrl_plane_dist_val->setText(distStr);
            ui->ctrl_azimuth_val->setText(QString::asprintf("%03d° (%s)", static_cast<int>(bearingDeg), cardinal));
            ui->ctrl_plane_dist_val->setStyleSheet("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
            ui->ctrl_azimuth_val->setStyleSheet("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        }
    } else {
        ui->ctrl_plane_dist_val->setText("N/A (NO GPS FIX)");
        ui->ctrl_azimuth_val->setText("N/A");
        ui->ctrl_plane_dist_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        ui->ctrl_azimuth_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
    }

    // 4. Radio Link Metrics
    bool hasRadio = (mcu_comms && mcu_comms->packet->has_radio_metrics) ||
                    (controller_comms && controller_comms->ctrl_packet->has_radio_metrics);
    if (hasRadio) {
        if (isStale) {
            ui->ctrl_rssi_val->setText(QString::asprintf("%.1f dBm (SNR %.1fdB) [STALE]", controller_rssi, controller_snr));
            ui->ctrl_rssi_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        } else {
            ui->ctrl_rssi_val->setText(QString::asprintf("%.1f dBm (SNR %.1fdB)", controller_rssi, controller_snr));
            ui->ctrl_rssi_val->setStyleSheet("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
        }
    } else {
        ui->ctrl_rssi_val->setText("N/A (NO RF PACKET)");
        ui->ctrl_rssi_val->setStyleSheet("background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;");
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
    update_controller_ui();
}

void MainWindow::update_controller_coordinates(double lat, double lon, double altitude)
{
    controller_lat = lat;
    controller_lon = lon;
    controller_alt = altitude;
    controller_has_gps = true;
    ui->map_fr->setControllerPosition(lat, lon, altitude);
    update_controller_ui();
}

void MainWindow::update_packet_data_ui(bool result, QString last_update_text, QString stale_text, QString average_lag_text, float dt)
{
    QString valLiveStyle = "background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;";
    QString valStaleAmberStyle = "background-color: #14100a; color: #ffb300; border: 1px solid #6b4414; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;";
    QString valStaleRedStyle = "background-color: #241414; color: #ff5252; border: 1px solid #d32f2f; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;";

    if(result)
    {
        set_physical_packet(&mcu_comms->packet->part1, dt);
        set_electrical_packet(&mcu_comms->packet->part2, dt);
        ui->extra_status_fr->lastUpdateValueLabel->setText(last_update_text);
        ui->extra_status_fr->lastUpdateValueLabel->setStyleSheet(valLiveStyle);
        hasPacketChanged = true;
        ui->extra_status_fr->staleTimeValueLabel->setStyleSheet(valLiveStyle);
        ui->extra_status_fr->averageLagValueLabel->setStyleSheet(valLiveStyle);
        ui->extra_status_fr->distanceTravelledValueLabel->setStyleSheet(valLiveStyle);
        ui->extra_status_fr->BatteryCapDrainedValueLabel->setStyleSheet(valLiveStyle);
        ui->extra_status_fr->SolarEnergyDrainedValueLabel->setStyleSheet(valLiveStyle);
    }
    else
    {
        ui->extra_status_fr->lastUpdateValueLabel->setText(last_update_text);
        ui->extra_status_fr->lastUpdateValueLabel->setStyleSheet(valStaleRedStyle);
        ui->extra_status_fr->staleTimeValueLabel->setStyleSheet(valStaleRedStyle);
        ui->extra_status_fr->averageLagValueLabel->setStyleSheet(valStaleAmberStyle);
        ui->extra_status_fr->distanceTravelledValueLabel->setStyleSheet(valStaleAmberStyle);
        ui->extra_status_fr->BatteryCapDrainedValueLabel->setStyleSheet(valStaleAmberStyle);
        ui->extra_status_fr->SolarEnergyDrainedValueLabel->setStyleSheet(valStaleAmberStyle);
    }

    ui->extra_status_fr->staleTimeValueLabel->setText(stale_text);
    ui->extra_status_fr->averageLagValueLabel->setText(average_lag_text);
}

void MainWindow::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == update_packet_timer_id)
    {
        bool result = mcu_comms->timeSinceDataReceived == 0;
        hasPacketChanged = false;
        std::chrono::milliseconds diff = QDateTime::currentDateTime() - last_update;
        last_update = QDateTime::currentDateTime();
        float ms = diff.count();
        mcu_comms->timeSinceDataReceived += ms;
        if(iteration >= Ui::max_iterations) { iteration = 0; }
        staleTimes[iteration++] = mcu_comms->timeSinceDataReceived;
        auto temp = last_update;
        float max = *std::max_element(std::begin(staleTimes), std::end(staleTimes));

        float staleSec = mcu_comms->timeSinceDataReceived / 1000.0f;
        bool isStale = (mcu_comms->timeSinceDataReceived > 1500.0f);

        ui->map_fr->setTelemetryStale(isStale, staleSec);
        ui->status_fr->setTelemetryStale(isStale, staleSec);

        QString staleStr = isStale
            ? QString::asprintf("%.2f s [STALE]", staleSec)
            : QString::asprintf("%.2f s", staleSec);

        update_packet_data_ui(result, (temp.addMSecs(-mcu_comms->timeSinceDataReceived)).toString("HH:mm:ss"),
                              staleStr, QString::asprintf("%.2f ms", max), ms);
    }
    else if(event->timerId() == update_rotation_timer_id
               && (mcu_comms->timeSinceDataReceived) < 2000)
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
        auto str = QString::asprintf("x:%.2f, y:%.2f, z:%.2f", y, z, x);
        ui->console_text->setText(str);
        ui->plane_rot_frame->setRotation(newRotation);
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

    // Stream electrical telemetry to battery & power graph view (charging green, discharging red)
    float chg = qMax(0.0f, part2->solarcurrent);
    float dis = qMax(0.0f, part2->batcurrent);
    ui->battery_graph_fr->addTelemetrySample(part2->vbat, chg, dis, part2->cell_voltages);
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        if ((keyEvent->modifiers() & Qt::ControlModifier) &&
            (keyEvent->key() == Qt::Key_Z || keyEvent->matches(QKeySequence::Undo))) {
            bool undone = ui->map_fr->undoWaypointAction();
            if (!undone) {
                ui->console_text->setText("[NAV: UNDO] No more waypoint actions to undo");
            }
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

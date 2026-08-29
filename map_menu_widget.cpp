#include "map_menu_widget.h"
#include "helpers.h"
#include "ui_mainwindow.h"
#include "ui_map_menu_widget.h"
#include "mainwindow.h"
#include <QDebug>

map_menu_widget::map_menu_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::map_menu_widget)
{
    ui->setupUi(this);
    this->close();

    connect(ui->btn_connect, &QPushButton::clicked, this, &map_menu_widget::onConnectClicked);
    connect(ui->btn_waypoint, &QPushButton::clicked, this, &map_menu_widget::onWaypointActionClicked);
    connect(ui->btn_pilot, &QPushButton::clicked, this, &map_menu_widget::onPilotClicked);
    connect(ui->btn_center, &QPushButton::clicked, this, &map_menu_widget::onCenterClicked);
    connect(ui->btn_clear, &QPushButton::clicked, this, &map_menu_widget::onClearClicked);
}

map_menu_widget::~map_menu_widget()
{
    delete ui;
}

void map_menu_widget::configureForLocation(double lat, double lon, int lastWp)
{
    targetLat = lat;
    targetLon = lon;
    targetWpIndex = -1;
    lastWpIndex = lastWp;

    ui->headerCoordLabel->setText(QString("LOC: %1%2, %3%4")
        .arg(qAbs(lat), 0, 'f', 4)
        .arg(lat >= 0 ? "°N" : "°S")
        .arg(qAbs(lon), 0, 'f', 4)
        .arg(lon >= 0 ? "°E" : "°W"));

    if (lastWp >= 0) {
        ui->btn_connect->setText(QString("🔗 CONNECT FROM WP%1").arg(lastWp + 1));
        ui->btn_connect->setVisible(true);
    } else {
        ui->btn_connect->setText("🔗 CONNECT FIRST WP");
        ui->btn_connect->setVisible(true);
    }

    ui->btn_waypoint->setText("+ ADD TO WAYPOINTS");
    ui->btn_waypoint->setStyleSheet("color: #00e676; border-left: 3px solid #00e676;");
    ui->btn_waypoint->setVisible(true);

    ui->btn_pilot->setText("► PILOT TOWARDS POINT");
    ui->btn_pilot->setVisible(true);

    ui->btn_center->setVisible(true);
    ui->btn_clear->setVisible(lastWp >= 0);
}

void map_menu_widget::configureForWaypoint(int wpIndex, const QString &wpLabel, int lastWp)
{
    targetWpIndex = wpIndex;
    lastWpIndex = lastWp;

    ui->headerCoordLabel->setText(QString("// WAYPOINT: %1 //").arg(wpLabel));

    if (lastWp >= 0 && lastWp != wpIndex) {
        ui->btn_connect->setText(QString("🔗 CONNECT WP%1 -> %2").arg(lastWp + 1).arg(wpLabel));
        ui->btn_connect->setVisible(true);
    } else {
        ui->btn_connect->setVisible(false);
    }

    // Action button becomes REMOVE WAYPOINT
    ui->btn_waypoint->setText(QString("✕ REMOVE %1").arg(wpLabel));
    ui->btn_waypoint->setStyleSheet("color: #ff5252; border-left: 3px solid #ff5252; background-color: #241414;");
    ui->btn_waypoint->setVisible(true);

    ui->btn_pilot->setText(QString("► PILOT TO %1").arg(wpLabel));
    ui->btn_pilot->setVisible(true);

    ui->btn_center->setVisible(true);
    ui->btn_clear->setVisible(true);
}

void map_menu_widget::onConnectClicked()
{
    close();
    if (targetWpIndex >= 0) {
        emit connectLastWpToRequested(targetWpIndex);
        MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
        if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
            mainWindowPtr->ui->console_text->setText(
                QString::asprintf("[NAV: WAYPOINT LINK] Connected last waypoint to WP%d", targetWpIndex + 1));
        }
    } else {
        emit connectFromLastWpRequested(targetLat, targetLon);
        MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
        if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
            mainWindowPtr->ui->console_text->setText(
                QString::asprintf("[NAV: WAYPOINT LINK] Added and connected waypoint at Lat: %.6f, Lon: %.6f", targetLat, targetLon));
        }
    }
}

void map_menu_widget::onWaypointActionClicked()
{
    close();
    if (targetWpIndex >= 0) {
        emit removeWaypointRequested(targetWpIndex);
        MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
        if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
            mainWindowPtr->ui->console_text->setText(
                QString::asprintf("[NAV: WAYPOINT REMOVED] Removed waypoint WP%d", targetWpIndex + 1));
        }
    } else {
        emit addWaypointRequested(targetLat, targetLon);
        MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
        if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
            mainWindowPtr->ui->console_text->setText(
                QString::asprintf("[NAV: WAYPOINT ADD] Added waypoint at Lat: %.6f, Lon: %.6f", targetLat, targetLon));
        }
    }
}

void map_menu_widget::onPilotClicked()
{
    close();
    emit pilotToRequested(targetLat, targetLon);
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText(
            QString::asprintf("[NAV: PILOT VECTOR] Heading locked towards Lat: %.6f, Lon: %.6f", targetLat, targetLon));
    }
}

void map_menu_widget::onCenterClicked()
{
    close();
    emit centerOnPlaneRequested();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText("[NAV: MAP CENTER] Re-centered display on plane position");
    }
}

void map_menu_widget::onClearClicked()
{
    close();
    emit clearWaypointsRequested();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText("[NAV: WAYPOINT CLEAR] Cleared all waypoints and flight route");
    }
}

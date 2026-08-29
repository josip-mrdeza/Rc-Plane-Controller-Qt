#include "map_menu_widget.h"
#include "helpers.h"
#include "ui_mainwindow.h"
#include "ui_map_menu_widget.h"
#include "mainwindow.h"

map_menu_widget::map_menu_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::map_menu_widget)
{
    ui->setupUi(this);
    this->close();

    connect(ui->pilot, &QPushButton::clicked, this, &map_menu_widget::pilot_clicked);
    connect(ui->waypoint, &QPushButton::clicked, this, &map_menu_widget::waypoint_clicked);
    connect(ui->placeholder1, &QPushButton::clicked, this, &map_menu_widget::placeholder1_clicked);
    connect(ui->placeholder2, &QPushButton::clicked, this, &map_menu_widget::placeholder2_clicked);
}

map_menu_widget::~map_menu_widget()
{
    delete ui;
}

void map_menu_widget::setTargetCoordinates(double lat, double lon)
{
    targetLat = lat;
    targetLon = lon;
    ui->headerCoordLabel->setText(QString("LOC: %1%2, %3%4")
        .arg(qAbs(lat), 0, 'f', 4)
        .arg(lat >= 0 ? "°N" : "°S")
        .arg(qAbs(lon), 0, 'f', 4)
        .arg(lon >= 0 ? "°E" : "°W"));
}

void map_menu_widget::pilot_clicked()
{
    qDebug() << "Engage pilot towards: " << targetLat << targetLon;
    emit pilotToRequested(targetLat, targetLon);
    close();

    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText(
            QString::asprintf("[NAV: PILOT VECTOR] Heading locked towards Lat: %.6f, Lon: %.6f",
                              targetLat, targetLon));
    }
}

void map_menu_widget::waypoint_clicked()
{
    qDebug() << "Add waypoint at: " << targetLat << targetLon;
    emit addWaypointRequested(targetLat, targetLon);
    close();

    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText(
            QString::asprintf("[NAV: WAYPOINT ADD] Added waypoint at Lat: %.6f, Lon: %.6f",
                              targetLat, targetLon));
    }
}

void map_menu_widget::placeholder1_clicked()
{
    qDebug() << "Center on plane requested";
    emit centerOnPlaneRequested();
    close();

    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText("[NAV: MAP CENTER] Re-centered display on plane position");
    }
}

void map_menu_widget::placeholder2_clicked()
{
    qDebug() << "Clear waypoints requested";
    emit clearWaypointsRequested();
    close();

    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    if (mainWindowPtr && mainWindowPtr->ui && mainWindowPtr->ui->console_text) {
        mainWindowPtr->ui->console_text->setText("[NAV: WAYPOINT CLEAR] Cleared all waypoints and flight path");
    }
}

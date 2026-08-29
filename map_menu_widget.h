#ifndef MAP_MENU_WIDGET_H
#define MAP_MENU_WIDGET_H

#include <QFrame>
#include <QPointF>

namespace Ui {
class map_menu_widget;
}

class map_menu_widget : public QFrame
{
    Q_OBJECT

public:
    explicit map_menu_widget(QWidget *parent = nullptr);
    ~map_menu_widget();

    QPointF lastClickOnMap;
    double targetLat = 0.0;
    double targetLon = 0.0;

    int targetWpIndex = -1; // -1 if clicked on empty map, >= 0 if clicked on existing waypoint
    int lastWpIndex = -1;

    void configureForLocation(double lat, double lon, int lastWp);
    void configureForWaypoint(int wpIndex, const QString &wpLabel, int lastWp);

signals:
    void pilotToRequested(double lat, double lon);
    void addWaypointRequested(double lat, double lon);
    void connectFromLastWpRequested(double lat, double lon);
    void removeWaypointRequested(int wpIndex);
    void connectLastWpToRequested(int targetWpIndex);
    void centerOnPlaneRequested();
    void clearWaypointsRequested();

private slots:
    void onConnectClicked();
    void onWaypointActionClicked();
    void onPilotClicked();
    void onCenterClicked();
    void onClearClicked();

private:
    Ui::map_menu_widget *ui;
};

#endif // MAP_MENU_WIDGET_H

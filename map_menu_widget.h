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

    void setTargetCoordinates(double lat, double lon);

signals:
    void pilotToRequested(double lat, double lon);
    void addWaypointRequested(double lat, double lon);
    void centerOnPlaneRequested();
    void clearWaypointsRequested();

private:
    Ui::map_menu_widget *ui;

private slots:
    void pilot_clicked();
    void waypoint_clicked();
    void placeholder1_clicked();
    void placeholder2_clicked();
};

#endif // MAP_MENU_WIDGET_H

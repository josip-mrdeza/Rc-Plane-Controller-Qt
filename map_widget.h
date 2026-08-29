#ifndef MAP_WIDGET_H
#define MAP_WIDGET_H

#include <QFrame>
#include <QPointF>
#include <QVector>
#include <QTimer>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QResizeEvent>
#include <QPaintEvent>
#include <QKeyEvent>
#include <QShortcut>
#include "tile_fetcher.h"

namespace Ui {
class map_widget;
}

struct TacticalWaypoint {
    double lat;
    double lon;
    QString label;
};

class map_widget : public QFrame
{
    Q_OBJECT

public:
    explicit map_widget(QWidget *parent = nullptr);
    ~map_widget();

    void setPlaneName(const QString &name);
    void setPlanePosition(double lat, double lon, double heading = 0.0, double altitude = 0.0, double speed = 0.0, bool hasGps = true);
    void setControllerPosition(double lat, double lon, double altitude = 0.0, bool hasGps = true);
    void setRadioMetrics(float rssi, float snr);
    void setTelemetryStale(bool isStale, float staleSeconds = 0.0f);
    void setUartConnected(bool connected);

    void setMapCenter(double lat, double lon, int zoom = -1);
    void setZoom(int zoom);

    QString planeName() const { return m_planeName; }
    double planeLatitude() const { return m_planeLat; }
    double planeLongitude() const { return m_planeLon; }
    double planeAltitude() const { return m_planeAltitude; }
    double planeHeading() const { return m_planeHeading; }

    double controllerLatitude() const { return m_controllerLat; }
    double controllerLongitude() const { return m_controllerLon; }
    double controllerAltitude() const { return m_controllerAlt; }

public slots:
    void zoomIn();
    void zoomOut();
    void centerOnPlane();
    void centerOnController();
    void addWaypoint(double lat, double lon);
    void connectFromLastWaypoint(double lat, double lon);
    void removeWaypoint(int index);
    void connectLastWaypointTo(int targetIndex);
    void setPilotTarget(double lat, double lon);
    void clearWaypoints();
    void cycleMapLayer();
    bool undoWaypointAction();

signals:
    void planeCoordinatesUpdated(double lat, double lon);
    void controllerCoordinatesUpdated(double lat, double lon);
    void waypointActionUndone(int remainingCount);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onTileReady(int z, int x, int y);
    void onPulseTimer();

private:
    Ui::map_widget *ui;
    TileFetcher *m_tileFetcher;

    // View state
    double m_centerLat = 45.8150;
    double m_centerLon = 15.9819;
    int m_zoom = 14;

    // Plane state
    QString m_planeName = "UNKNOWN";
    double m_planeLat = 45.8150;
    double m_planeLon = 15.9819;
    double m_planeHeading = 45.0; // degrees
    double m_planeAltitude = 150.0; // meters
    double m_planeSpeed = 0.0; // m/s
    bool m_hasPlanePos = true;
    bool m_planeHasGps = false;
    bool m_autoTrackPlane = false;

    // Controller state
    double m_controllerLat = 45.8150;
    double m_controllerLon = 15.9819;
    double m_controllerAlt = 135.0;
    bool m_hasControllerPos = true;
    bool m_ctrlHasGps = false;

    // Telemetry and Radio link state
    float m_rssi = 0.0f;
    float m_snr = 0.0f;
    bool m_hasRadioMetrics = false;
    bool m_isTelemetryStale = true;
    float m_staleSeconds = 0.0f;
    bool m_uartConnected = false;

    // Flight path and waypoints
    QVector<QPointF> m_flightHistory; // (lat, lon)
    QVector<TacticalWaypoint> m_waypoints;
    QVector<QPair<int, int>> m_waypointLinks; // (fromIndex, toIndex)
    bool m_hasPilotTarget = false;
    double m_pilotTargetLat = 0.0;
    double m_pilotTargetLon = 0.0;

    struct WaypointSnapshot {
        QVector<TacticalWaypoint> waypoints;
        QVector<QPair<int, int>> links;
    };
    QVector<WaypointSnapshot> m_waypointHistory;
    void saveWaypointState();

    int findWaypointNearScreen(const QPointF &screenPos, double maxDistPx = 20.0) const;

    // Interaction state
    bool m_isDragging = false;
    QPoint m_lastMousePos;
    double m_cursorLat = 0.0;
    double m_cursorLon = 0.0;
    bool m_cursorValid = false;

    // Animation timer for radar pulse
    QTimer *m_pulseTimer;
    int m_pulseStep = 0;

    // Coordinate conversion
    QPointF latLonToScreen(double lat, double lon) const;
    void screenToLatLon(const QPointF &screenPos, double &outLat, double &outLon) const;

    // Mathematical calculations
    static double calculateDistanceMeters(double lat1, double lon1, double lat2, double lon2);
    static double calculateBearingDeg(double lat1, double lon1, double lat2, double lon2);

    // Rendering helpers
    void drawTacticalGrid(QPainter &painter);
    void drawMapTiles(QPainter &painter);
    void drawFlightPath(QPainter &painter);
    void drawWaypoints(QPainter &painter);
    void drawPilotTarget(QPainter &painter);
    void drawLineOfSight(QPainter &painter);
    void drawControllerMarker(QPainter &painter);
    void drawPlaneMarker(QPainter &painter);
    void drawHudOverlay(QPainter &painter);
    void drawCompassRose(QPainter &painter, const QPointF &center);
};

#endif // MAP_WIDGET_H

#include "map_widget.h"
#include "ui_map_widget.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <cmath>
#include <QDebug>

map_widget::map_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::map_widget)
    , m_tileFetcher(new TileFetcher(this))
    , m_pulseTimer(new QTimer(this))
{
    ui->setupUi(this);

    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    // Ensure map_menu starts hidden
    ui->map_menu->hide();

    // Hook HUD buttons
    connect(ui->zoomInBtn, &QPushButton::clicked, this, &map_widget::zoomIn);
    connect(ui->zoomOutBtn, &QPushButton::clicked, this, &map_widget::zoomOut);
    connect(ui->centerPlaneBtn, &QPushButton::clicked, this, &map_widget::centerOnPlane);
    connect(ui->layerToggleBtn, &QPushButton::clicked, this, &map_widget::cycleMapLayer);
    connect(ui->undoWpBtn, &QPushButton::clicked, this, &map_widget::undoWaypointAction);
    connect(ui->clearWpBtn, &QPushButton::clicked, this, &map_widget::clearWaypoints);

    // Hook up map_menu signals
    connect(ui->map_menu, &map_menu_widget::pilotToRequested, this, &map_widget::setPilotTarget);
    connect(ui->map_menu, &map_menu_widget::addWaypointRequested, this, &map_widget::addWaypoint);
    connect(ui->map_menu, &map_menu_widget::connectFromLastWpRequested, this, &map_widget::connectFromLastWaypoint);
    connect(ui->map_menu, &map_menu_widget::removeWaypointRequested, this, &map_widget::removeWaypoint);
    connect(ui->map_menu, &map_menu_widget::connectLastWpToRequested, this, &map_widget::connectLastWaypointTo);
    connect(ui->map_menu, &map_menu_widget::centerOnPlaneRequested, this, &map_widget::centerOnPlane);
    connect(ui->map_menu, &map_menu_widget::clearWaypointsRequested, this, &map_widget::clearWaypoints);

    // Hook up tile fetcher
    connect(m_tileFetcher, &TileFetcher::tileReady, this, &map_widget::onTileReady);

    // Radar pulse animation
    connect(m_pulseTimer, &QTimer::timeout, this, &map_widget::onPulseTimer);
    m_pulseTimer->start(60); // ~16 FPS for subtle pulse effect

    // Add initial plane position to flight path
    m_flightHistory.append(QPointF(m_planeLat, m_planeLon));
}

map_widget::~map_widget()
{
    delete ui;
}

void map_widget::setPlaneName(const QString &name)
{
    QString trimmed = name.trimmed();
    m_planeName = trimmed.isEmpty() ? "UNKNOWN" : trimmed.toUpper();
    update();
}

void map_widget::setPlanePosition(double lat, double lon, double heading, double altitude, double speed, bool hasGps)
{
    m_planeLat = lat;
    m_planeLon = lon;
    m_planeHeading = heading;
    m_planeAltitude = altitude;
    m_planeSpeed = speed;
    m_hasPlanePos = true;
    m_planeHasGps = hasGps;

    // Record flight history trail if moved more than threshold
    if (m_flightHistory.isEmpty()) {
        m_flightHistory.append(QPointF(lat, lon));
    } else {
        const QPointF &last = m_flightHistory.last();
        double dlat = lat - last.x();
        double dlon = lon - last.y();
        if ((dlat * dlat + dlon * dlon) > 0.00000025) { // ~5-10 meters
            m_flightHistory.append(QPointF(lat, lon));
            if (m_flightHistory.size() > 400) {
                m_flightHistory.removeFirst();
            }
        }
    }

    if (m_autoTrackPlane) {
        m_centerLat = lat;
        m_centerLon = lon;
    }

    emit planeCoordinatesUpdated(lat, lon);
    update();
}

void map_widget::setControllerPosition(double lat, double lon, double altitude, bool hasGps)
{
    m_controllerLat = lat;
    m_controllerLon = lon;
    m_controllerAlt = altitude;
    m_hasControllerPos = true;
    m_ctrlHasGps = hasGps;
    emit controllerCoordinatesUpdated(lat, lon);
    update();
}

void map_widget::setRadioMetrics(float rssi, float snr)
{
    m_rssi = rssi;
    m_snr = snr;
    m_hasRadioMetrics = true;
    update();
}

void map_widget::setTelemetryStale(bool isStale, float staleSeconds)
{
    m_isTelemetryStale = isStale;
    m_staleSeconds = staleSeconds;
    update();
}

void map_widget::setUartConnected(bool connected)
{
    m_uartConnected = connected;
    update();
}

void map_widget::setMapCenter(double lat, double lon, int zoom)
{
    m_centerLat = lat;
    m_centerLon = lon;
    if (zoom >= 3 && zoom <= 18) {
        m_zoom = zoom;
    }
    update();
}

void map_widget::setZoom(int zoom)
{
    m_zoom = qBound(3, zoom, 18);
    update();
}

void map_widget::zoomIn()
{
    if (m_zoom < 18) {
        m_zoom++;
        update();
    }
}

void map_widget::zoomOut()
{
    if (m_zoom > 3) {
        m_zoom--;
        update();
    }
}

void map_widget::centerOnPlane()
{
    m_centerLat = m_planeLat;
    m_centerLon = m_planeLon;
    m_autoTrackPlane = true;
    ui->centerPlaneBtn->setText("⌖ TRACKING");
    update();
}

void map_widget::centerOnController()
{
    m_centerLat = m_controllerLat;
    m_centerLon = m_controllerLon;
    m_autoTrackPlane = false;
    ui->centerPlaneBtn->setText("⌖ TRACK PLANE");
    update();
}

int map_widget::findWaypointNearScreen(const QPointF &screenPos, double maxDistPx) const
{
    int closestIdx = -1;
    double minDistSq = maxDistPx * maxDistPx;

    for (int i = 0; i < m_waypoints.size(); ++i) {
        QPointF wpScreen = latLonToScreen(m_waypoints[i].lat, m_waypoints[i].lon);
        double dx = wpScreen.x() - screenPos.x();
        double dy = wpScreen.y() - screenPos.y();
        double distSq = dx * dx + dy * dy;
        if (distSq < minDistSq) {
            minDistSq = distSq;
            closestIdx = i;
        }
    }
    return closestIdx;
}

void map_widget::saveWaypointState()
{
    WaypointSnapshot snap;
    snap.waypoints = m_waypoints;
    snap.links = m_waypointLinks;
    m_waypointHistory.append(snap);
    if (m_waypointHistory.size() > 50) {
        m_waypointHistory.removeFirst();
    }
}

bool map_widget::undoWaypointAction()
{
    if (m_waypointHistory.isEmpty()) {
        emit waypointActionUndone(m_waypoints.size());
        return false;
    }
    WaypointSnapshot snap = m_waypointHistory.takeLast();
    m_waypoints = snap.waypoints;
    m_waypointLinks = snap.links;
    update();
    emit waypointActionUndone(m_waypoints.size());
    return true;
}

void map_widget::keyPressEvent(QKeyEvent *event)
{
    if (event->matches(QKeySequence::Undo)) {
        undoWaypointAction();
        event->accept();
        return;
    }
    QFrame::keyPressEvent(event);
}

void map_widget::addWaypoint(double lat, double lon)
{
    saveWaypointState();
    TacticalWaypoint wp;
    wp.lat = lat;
    wp.lon = lon;
    wp.label = QString("WP%1").arg(m_waypoints.size() + 1);
    m_waypoints.append(wp);
    update();
}

void map_widget::connectFromLastWaypoint(double lat, double lon)
{
    saveWaypointState();
    int prevIdx = m_waypoints.size() - 1;
    TacticalWaypoint wp;
    wp.lat = lat;
    wp.lon = lon;
    wp.label = QString("WP%1").arg(m_waypoints.size() + 1);
    m_waypoints.append(wp);
    if (prevIdx >= 0) {
        m_waypointLinks.append(qMakePair(prevIdx, m_waypoints.size() - 1));
    }
    update();
}

void map_widget::connectLastWaypointTo(int targetIndex)
{
    if (m_waypoints.isEmpty() || targetIndex < 0 || targetIndex >= m_waypoints.size()) return;
    int lastIdx = m_waypoints.size() - 1;
    if (lastIdx == targetIndex) return;

    //TODO Redo loop to avoid Qt detaching container issue. #1
    for (const auto &link : m_waypointLinks) {
        if (link.first == lastIdx && link.second == targetIndex) return;
    }
    saveWaypointState();
    m_waypointLinks.append(qMakePair(lastIdx, targetIndex));
    update();
}

void map_widget::removeWaypoint(int index)
{
    if (index < 0 || index >= m_waypoints.size()) return;

    saveWaypointState();
    m_waypoints.removeAt(index);

    // Renumber remaining waypoints
    for (int i = 0; i < m_waypoints.size(); ++i) {
        m_waypoints[i].label = QString("WP%1").arg(i + 1);
    }

    // Update waypoint links
    QVector<QPair<int, int>> updatedLinks;
    //TODO Redo loop to avoid Qt detaching container issue. #2
    for (const auto &link : m_waypointLinks) {
        if (link.first == index || link.second == index) {
            continue; // Drop link touching deleted waypoint
        }
        int f = link.first > index ? link.first - 1 : link.first;
        int t = link.second > index ? link.second - 1 : link.second;
        updatedLinks.append(qMakePair(f, t));
    }
    m_waypointLinks = updatedLinks;
    update();
}

void map_widget::setPilotTarget(double lat, double lon)
{
    m_hasPilotTarget = true;
    m_pilotTargetLat = lat;
    m_pilotTargetLon = lon;
    update();
}

void map_widget::clearWaypoints()
{
    if (!m_waypoints.isEmpty() || !m_waypointLinks.isEmpty()) {
        saveWaypointState();
    }
    m_waypoints.clear();
    m_waypointLinks.clear();
    m_hasPilotTarget = false;
    update();
}

void map_widget::cycleMapLayer()
{
    MapTileLayer nextLayer;
    QString label;
    switch (m_tileFetcher->currentLayer()) {
    case MapTileLayer::TacticalDark:
        nextLayer = MapTileLayer::Satellite;
        label = "MAP: SATELLITE";
        break;
    case MapTileLayer::Satellite:
        nextLayer = MapTileLayer::OpenStreetMap;
        label = "MAP: STREET";
        break;
    case MapTileLayer::OpenStreetMap:
    default:
        nextLayer = MapTileLayer::TacticalDark;
        label = "MAP: DARK";
        break;
    }
    m_tileFetcher->setLayer(nextLayer);
    ui->layerToggleBtn->setText(label);
    update();
}

void map_widget::onTileReady(int z, int x, int y)
{
    if (z == m_zoom) {
        update();
    }
}

void map_widget::onPulseTimer()
{
    m_pulseStep = (m_pulseStep + 1) % 30;
    update();
}

QPointF map_widget::latLonToScreen(double lat, double lon) const
{
    QPointF worldPos = TileFetcher::latLonToWorldPixels(lat, lon, m_zoom);
    QPointF centerWorldPos = TileFetcher::latLonToWorldPixels(m_centerLat, m_centerLon, m_zoom);
    return worldPos - centerWorldPos + QPointF(width() / 2.0, height() / 2.0);
}

void map_widget::screenToLatLon(const QPointF &screenPos, double &outLat, double &outLon) const
{
    QPointF centerWorldPos = TileFetcher::latLonToWorldPixels(m_centerLat, m_centerLon, m_zoom);
    QPointF worldPos = screenPos - QPointF(width() / 2.0, height() / 2.0) + centerWorldPos;
    TileFetcher::worldPixelsToLatLon(worldPos.x(), worldPos.y(), m_zoom, outLat, outLon);
}

double map_widget::calculateDistanceMeters(double lat1, double lon1, double lat2, double lon2)
{
    double dLat = qDegreesToRadians(lat2 - lat1);
    double dLon = qDegreesToRadians(lon2 - lon1);
    double lat1R = qDegreesToRadians(lat1);
    double lat2R = qDegreesToRadians(lat2);

    double a = qSin(dLat / 2.0) * qSin(dLat / 2.0) +
               qCos(lat1R) * qCos(lat2R) * qSin(dLon / 2.0) * qSin(dLon / 2.0);
    double c = 2.0 * qAtan2(qSqrt(a), qSqrt(1.0 - a));
    return 6371000.0 * c;
}

double map_widget::calculateBearingDeg(double lat1, double lon1, double lat2, double lon2)
{
    double dLon = qDegreesToRadians(lon2 - lon1);
    double lat1R = qDegreesToRadians(lat1);
    double lat2R = qDegreesToRadians(lat2);

    double y = qSin(dLon) * qCos(lat2R);
    double x = qCos(lat1R) * qSin(lat2R) - qSin(lat1R) * qCos(lat2R) * qCos(dLon);
    double b = qRadiansToDegrees(qAtan2(y, x));
    return std::fmod(b + 360.0, 360.0);
}

void map_widget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // 1. Draw Map Tiles
    drawMapTiles(painter);

    // 2. Draw Tactical Grid & Range Rings
    drawTacticalGrid(painter);

    // 3. Draw Flight Path Trail
    drawFlightPath(painter);

    // 4. Draw Waypoints and Route
    drawWaypoints(painter);

    // 5. Draw Pilot Destination Vector
    drawPilotTarget(painter);

    // 6. Draw Line of Sight link between Controller and Plane
    drawLineOfSight(painter);

    // 7. Draw Controller (Ground Station / Operator) Marker
    drawControllerMarker(painter);

    // 8. Draw Plane Marker (Red Dot & Heading)
    drawPlaneMarker(painter);

    // 9. Draw HUD Elements (Telemetries, Scale Bar, Compass)
    drawHudOverlay(painter);
}

void map_widget::drawMapTiles(QPainter &painter)
{
    QPointF centerWorld = TileFetcher::latLonToWorldPixels(m_centerLat, m_centerLon, m_zoom);

    double halfW = width() / 2.0;
    double halfH = height() / 2.0;

    int minTileX = static_cast<int>(qFloor((centerWorld.x() - halfW) / 256.0));
    int maxTileX = static_cast<int>(qFloor((centerWorld.x() + halfW) / 256.0));
    int minTileY = static_cast<int>(qFloor((centerWorld.y() - halfH) / 256.0));
    int maxTileY = static_cast<int>(qFloor((centerWorld.y() + halfH) / 256.0));

    int maxIdx = TileFetcher::maxTileIndex(m_zoom);

    for (int ty = minTileY; ty <= maxTileY; ++ty) {
        for (int tx = minTileX; tx <= maxTileX; ++tx) {
            if (tx < 0 || tx >= maxIdx || ty < 0 || ty >= maxIdx) {
                continue;
            }

            double tileWorldX = tx * 256.0;
            double tileWorldY = ty * 256.0;

            double sx = tileWorldX - centerWorld.x() + halfW;
            double sy = tileWorldY - centerWorld.y() + halfH;
            QRectF tileRect(sx, sy, 256.0, 256.0);

            QPixmap pixmap;
            bool loaded = m_tileFetcher->getTile(m_zoom, tx, ty, pixmap);
            if (loaded && !pixmap.isNull()) {
                painter.drawPixmap(tileRect.toRect(), pixmap);
            } else {
                // Tactical offline placeholder tile
                painter.fillRect(tileRect, QColor(14, 18, 23));
                painter.setPen(QPen(QColor(25, 33, 44), 1, Qt::DotLine));
                painter.drawRect(tileRect);
            }
        }
    }
}

void map_widget::drawTacticalGrid(QPainter &painter)
{
    painter.save();

    // Subtle tactical radar range rings centered on the plane
    if (m_hasPlanePos) {
        QPointF planeScreen = latLonToScreen(m_planeLat, m_planeLon);

        double latRad = qDegreesToRadians(m_planeLat);
        double metersPerPixel = (156543.03392 * qCos(latRad)) / (1 << m_zoom);

        const double distancesMeters[] = {500.0, 1000.0, 2000.0, 5000.0};
        painter.setPen(QPen(QColor(0, 230, 118, 35), 1, Qt::DashLine));
        QFont smallFont("Consolas", 8);
        painter.setFont(smallFont);

        for (double d : distancesMeters) {
            double radiusPx = d / metersPerPixel;
            if (radiusPx > 30.0 && radiusPx < qMax(width(), height()) * 1.5) {
                painter.drawEllipse(planeScreen, radiusPx, radiusPx);
                painter.setPen(QColor(0, 230, 118, 70));
                painter.drawText(QPointF(planeScreen.x() + 4, planeScreen.y() - radiusPx - 2),
                                 d >= 1000.0 ? QString("%1 km").arg(d / 1000.0, 0, 'f', 1) : QString("%1 m").arg(d));
                painter.setPen(QPen(QColor(0, 230, 118, 35), 1, Qt::DashLine));
            }
        }
    }

    // Center screen crosshair
    QPointF center(width() / 2.0, height() / 2.0);
    painter.setPen(QPen(QColor(0, 230, 118, 45), 1));
    painter.drawLine(center.x() - 15, center.y(), center.x() - 4, center.y());
    painter.drawLine(center.x() + 4, center.y(), center.x() + 15, center.y());
    painter.drawLine(center.x(), center.y() - 15, center.x(), center.y() - 4);
    painter.drawLine(center.x(), center.y() + 4, center.x(), center.y() + 15);

    painter.restore();
}

void map_widget::drawFlightPath(QPainter &painter)
{
    if (m_flightHistory.size() < 2) return;

    painter.save();
    QPainterPath path;
    bool first = true;
    //TODO Redo loop to avoid Qt detaching container issue. #3
    for (const QPointF &pt : m_flightHistory) {
        QPointF screenPt = latLonToScreen(pt.x(), pt.y());
        if (first) {
            path.moveTo(screenPt);
            first = false;
        } else {
            path.lineTo(screenPt);
        }
    }

    painter.setPen(QPen(QColor(255, 60, 60, 90), 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPath(path);
    painter.setPen(QPen(QColor(255, 80, 80, 200), 2, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPath(path);
    painter.restore();
}

void map_widget::drawWaypoints(QPainter &painter)
{
    if (m_waypoints.isEmpty()) return;

    painter.save();

    // 1. Draw dashed line from plane to the initial waypoint
    if (m_hasPlanePos && !m_waypoints.isEmpty()) {
        QPointF planePt = latLonToScreen(m_planeLat, m_planeLon);
        QPointF wp0Pt = latLonToScreen(m_waypoints[0].lat, m_waypoints[0].lon);
        painter.setPen(QPen(QColor(0, 230, 118, 130), 2, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(planePt, wp0Pt);
    }

    QFont wpFont("Consolas", 8, QFont::Bold);
    painter.setFont(wpFont);

    // 2. Draw explicit waypoint connections (if any) or sequential route
    if (!m_waypointLinks.isEmpty()) {
        for (const auto &link : m_waypointLinks) {
            if (link.first < 0 || link.first >= m_waypoints.size() ||
                link.second < 0 || link.second >= m_waypoints.size()) continue;

            QPointF p1 = latLonToScreen(m_waypoints[link.first].lat, m_waypoints[link.first].lon);
            QPointF p2 = latLonToScreen(m_waypoints[link.second].lat, m_waypoints[link.second].lon);

            painter.setPen(QPen(QColor(0, 229, 255, 200), 2, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
            painter.drawLine(p1, p2);

            // Distance tag on the connection line
            double legDist = calculateDistanceMeters(m_waypoints[link.first].lat, m_waypoints[link.first].lon,
                                                    m_waypoints[link.second].lat, m_waypoints[link.second].lon);
            QString legStr = (legDist >= 1000.0) ? QString("%1 km").arg(legDist / 1000.0, 0, 'f', 1) : QString("%1 m").arg(qRound(legDist));

            QPointF midPt((p1.x() + p2.x()) / 2.0, (p1.y() + p2.y()) / 2.0);
            QRectF tagRect(midPt.x() - 25, midPt.y() - 8, 50, 16);
            painter.setBrush(QColor(10, 14, 20, 230));
            painter.setPen(QPen(QColor(0, 229, 255, 180), 1));
            painter.drawRoundedRect(tagRect, 3, 3);
            painter.setPen(QColor(0, 229, 255));
            painter.drawText(tagRect, Qt::AlignCenter, legStr);
        }
    } else if (m_waypoints.size() > 1) {
        // Sequential route path
        QPainterPath routePath;
        for (int i = 0; i < m_waypoints.size(); ++i) {
            QPointF pt = latLonToScreen(m_waypoints[i].lat, m_waypoints[i].lon);
            if (i == 0) {
                routePath.moveTo(pt);
            } else {
                routePath.lineTo(pt);
            }
        }
        painter.setPen(QPen(QColor(0, 230, 118, 160), 2, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(routePath);
    }

    // 3. Draw Waypoint nodes and callsign tags
    for (const TacticalWaypoint &wp : m_waypoints) {
        QPointF screenPt = latLonToScreen(wp.lat, wp.lon);

        painter.setBrush(QColor(0, 230, 118, 220));
        painter.setPen(QPen(QColor(15, 25, 18), 1));
        painter.drawEllipse(screenPt, 6, 6);

        painter.setPen(QPen(QColor(0, 255, 150), 1.5));
        painter.drawEllipse(screenPt, 10, 10);

        QRectF labelRect(screenPt.x() + 12, screenPt.y() - 14, 44, 16);
        painter.setBrush(QColor(13, 17, 23, 230));
        painter.setPen(QPen(QColor(0, 230, 118), 1));
        painter.drawRoundedRect(labelRect, 3, 3);

        painter.setPen(QColor(0, 255, 150));
        painter.drawText(labelRect, Qt::AlignCenter, wp.label);
    }

    painter.restore();
}

void map_widget::drawPilotTarget(QPainter &painter)
{
    if (!m_hasPilotTarget) return;

    painter.save();
    QPointF targetPt = latLonToScreen(m_pilotTargetLat, m_pilotTargetLon);

    if (m_hasPlanePos) {
        QPointF planePt = latLonToScreen(m_planeLat, m_planeLon);
        painter.setPen(QPen(QColor(255, 152, 0, 200), 2, Qt::DashLine));
        painter.drawLine(planePt, targetPt);
    }

    painter.setPen(QPen(QColor(255, 152, 0), 2));
    painter.drawEllipse(targetPt, 12, 12);
    painter.drawEllipse(targetPt, 4, 4);

    painter.drawLine(targetPt.x() - 18, targetPt.y(), targetPt.x() - 12, targetPt.y());
    painter.drawLine(targetPt.x() + 12, targetPt.y(), targetPt.x() + 18, targetPt.y());
    painter.drawLine(targetPt.x(), targetPt.y() - 18, targetPt.x(), targetPt.y() - 12);
    painter.drawLine(targetPt.x(), targetPt.y() + 12, targetPt.x(), targetPt.y() + 18);

    QRectF labelRect(targetPt.x() + 16, targetPt.y() - 14, 60, 16);
    painter.setBrush(QColor(25, 18, 10, 220));
    painter.setPen(QPen(QColor(255, 152, 0), 1));
    painter.drawRoundedRect(labelRect, 2, 2);

    QFont tFont("Consolas", 8, QFont::Bold);
    painter.setFont(tFont);
    painter.drawText(labelRect, Qt::AlignCenter, "TARGET");

    painter.restore();
}

void map_widget::drawLineOfSight(QPainter &painter)
{
    if (!m_hasPlanePos || !m_hasControllerPos) return;

    painter.save();
    QPointF planePt = latLonToScreen(m_planeLat, m_planeLon);
    QPointF ctrlPt = latLonToScreen(m_controllerLat, m_controllerLon);

    // Tactical Line of Sight (LOS) vector
    QPen losPen(QColor(0, 229, 255, 140), 1.5, Qt::DashLine);
    painter.setPen(losPen);
    painter.drawLine(ctrlPt, planePt);

    // Distance and bearing calculation
    double distM = calculateDistanceMeters(m_controllerLat, m_controllerLon, m_planeLat, m_planeLon);
    double azDeg = calculateBearingDeg(m_controllerLat, m_controllerLon, m_planeLat, m_planeLon);

    QString distStr = (distM >= 1000.0) ? QString("%1 km").arg(distM / 1000.0, 0, 'f', 2) : QString("%1 m").arg(qRound(distM));
    QString infoStr = QString("LOS %1 | AZ %2°").arg(distStr).arg(static_cast<int>(azDeg), 3, 10, QChar('0'));

    QPointF midPt = (planePt + ctrlPt) / 2.0;
    QRectF badgeRect(midPt.x() - 55, midPt.y() - 9, 110, 18);

    painter.setBrush(QColor(10, 16, 24, 210));
    painter.setPen(QPen(QColor(0, 229, 255, 160), 1));
    painter.drawRoundedRect(badgeRect, 2, 2);

    QFont badgeFont("Consolas", 8, QFont::Bold);
    painter.setFont(badgeFont);
    painter.setPen(QColor(0, 229, 255));
    painter.drawText(badgeRect, Qt::AlignCenter, infoStr);

    painter.restore();
}

void map_widget::drawControllerMarker(QPainter &painter)
{
    if (!m_hasControllerPos) return;

    painter.save();
    QPointF screenPt = latLonToScreen(m_controllerLat, m_controllerLon);

    // 1. Pulsing Cyan Beacon
    double pulseFraction = static_cast<double>((m_pulseStep + 15) % 30) / 30.0;
    double pulseRadius = 8.0 + pulseFraction * 20.0;
    int pulseAlpha = static_cast<int>(200.0 * (1.0 - pulseFraction));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(0, 229, 255, pulseAlpha), 2));
    painter.drawEllipse(screenPt, pulseRadius, pulseRadius);

    // 2. Controller Tactical Diamond
    QPolygonF diamond;
    diamond << QPointF(screenPt.x(), screenPt.y() - 8)
            << QPointF(screenPt.x() + 8, screenPt.y())
            << QPointF(screenPt.x(), screenPt.y() + 8)
            << QPointF(screenPt.x() - 8, screenPt.y());

    painter.setBrush(QColor(10, 28, 40));
    painter.setPen(QPen(QColor(0, 229, 255), 2));
    painter.drawPolygon(diamond);

    // Inner bright core
    painter.setBrush(QColor(0, 255, 255));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(screenPt, 3, 3);

    // 3. Controller Label Tag
    QRectF tagRect(screenPt.x() + 12, screenPt.y() - 10, 95, 18);
    painter.setBrush(QColor(10, 18, 26, 220));
    painter.setPen(QPen(QColor(0, 229, 255), 1));
    painter.drawRoundedRect(tagRect, 2, 2);

    QFont tagFont("Consolas", 8, QFont::Bold);
    painter.setFont(tagFont);
    painter.setPen(QColor(0, 229, 255));
    painter.drawText(tagRect, Qt::AlignCenter, "OPERATOR // GCS");

    painter.restore();
}

void map_widget::drawPlaneMarker(QPainter &painter)
{
    if (!m_hasPlanePos) return;

    painter.save();
    QPointF screenPt = latLonToScreen(m_planeLat, m_planeLon);

    // 1. Pulsing Radar Ring
    double pulseFraction = static_cast<double>(m_pulseStep) / 30.0;
    double pulseRadius = 8.0 + pulseFraction * 24.0;
    int pulseAlpha = static_cast<int>(220.0 * (1.0 - pulseFraction));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(255, 40, 40, pulseAlpha), 2));
    painter.drawEllipse(screenPt, pulseRadius, pulseRadius);

    // 2. Heading Vector
    double hdgRad = qDegreesToRadians(m_planeHeading);
    double dirX = qSin(hdgRad);
    double dirY = -qCos(hdgRad);
    QPointF forwardEnd = screenPt + QPointF(dirX * 24.0, dirY * 24.0);

    painter.setPen(QPen(QColor(255, 50, 50, 220), 2));
    painter.drawLine(screenPt, forwardEnd);

    // 3. Red Dot (High-visibility tactical marker)
    painter.setBrush(QColor(255, 30, 30));
    painter.setPen(QPen(QColor(255, 255, 255), 2));
    painter.drawEllipse(screenPt, 6, 6);

    // Inner bright core
    painter.setBrush(Qt::white);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(screenPt, 2, 2);

    // 4. Callsign Tag (Using dynamic plane name)
    QString displayName = m_planeName.isEmpty() ? "UNKNOWN" : m_planeName;
    QFont tagFont("Consolas", 8, QFont::Bold);
    QFontMetrics fm(tagFont);
    int tagWidth = qMax(70, fm.horizontalAdvance(displayName) + 16);

    QRectF tagRect(screenPt.x() + 12, screenPt.y() - 20, tagWidth, 18);
    painter.setBrush(QColor(15, 18, 22, 220));
    painter.setPen(QPen(QColor(255, 60, 60), 1));
    painter.drawRoundedRect(tagRect, 2, 2);

    painter.setFont(tagFont);
    painter.setPen(QColor(255, 200, 200));
    painter.drawText(tagRect, Qt::AlignCenter, displayName);

    painter.restore();
}

void map_widget::drawHudOverlay(QPainter &painter)
{
    painter.save();
    QFont hudFont("Consolas", 9);
    painter.setFont(hudFont);

    // 1. Top-Left Telemetry Card (Snug, dynamically proportioned to eliminate excess bottom space)
    QRectF infoRect(12, 55, 320, 138);
    painter.setBrush(QColor(13, 17, 23, 235));
    painter.setPen(QPen(m_isTelemetryStale ? QColor(100, 35, 35) : QColor(36, 52, 70), 1));
    painter.drawRoundedRect(infoRect, 4, 4);

    // Status beacon & Callsign
    QColor beaconColor = m_isTelemetryStale
        ? (m_pulseStep % 10 < 5 ? QColor(255, 60, 60) : QColor(140, 20, 20))
        : QColor(0, 230, 118);
    painter.setBrush(beaconColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QPointF(26, 72), 4, 4);

    painter.setPen(m_isTelemetryStale ? QColor(255, 120, 120) : QColor(0, 230, 118));
    painter.drawText(QPointF(38, 76), QString("UAV : %1").arg(m_planeName));

    // STALE or LIVE badge in top-right of the card
    if (m_isTelemetryStale) {
        QRectF staleBadge(infoRect.right() - 105, infoRect.top() + 5, 98, 19);
        painter.setBrush(QColor(140, 25, 25, 230));
        painter.setPen(QPen(QColor(255, 68, 68), 1));
        painter.drawRoundedRect(staleBadge, 3, 3);
        painter.setPen(QColor(255, 220, 220));
        painter.drawText(staleBadge, Qt::AlignCenter, QString("▲ STALE %1s").arg(m_staleSeconds, 0, 'f', 1));
    } else {
        QRectF liveBadge(infoRect.right() - 65, infoRect.top() + 5, 58, 19);
        painter.setBrush(QColor(15, 45, 25, 230));
        painter.setPen(QPen(QColor(0, 230, 118), 1));
        painter.drawRoundedRect(liveBadge, 3, 3);
        painter.setPen(QColor(0, 255, 170));
        painter.drawText(liveBadge, Qt::AlignCenter, "● LIVE");
    }

    // Row 1: PLANE COORDINATES
    if (m_planeHasGps) {
        painter.setPen(m_isTelemetryStale ? QColor(255, 179, 0) : QColor(160, 185, 210));
        QString planePosStr = QString("PLANE : %1°%2, %3°%4%5")
            .arg(qAbs(m_planeLat), 7, 'f', 4)
            .arg(m_planeLat >= 0 ? "N" : "S")
            .arg(qAbs(m_planeLon), 7, 'f', 4)
            .arg(m_planeLon >= 0 ? "E" : "W")
            .arg(m_isTelemetryStale ? " [STALE]" : "");
        painter.drawText(QPointF(22, 94), planePosStr);
    } else {
        painter.setPen(QColor(255, 179, 0));
        painter.drawText(QPointF(22, 94), "PLANE : N/A (AWAITING UART GPS)");
    }

    // Row 2: ALTITUDE, HEADING, SPEED
    if (m_planeHasGps || !m_isTelemetryStale) {
        painter.setPen(m_isTelemetryStale ? QColor(255, 179, 0) : QColor(160, 185, 210));
        painter.drawText(QPointF(22, 111), QString("ALT   : %1 m | HDG: %2° | %3 m/s")
                         .arg(m_planeAltitude, 4, 'f', 0)
                         .arg(static_cast<int>(m_planeHeading) % 360, 3, 10, QChar('0'))
                         .arg(m_planeSpeed, 3, 'f', 0));
    } else {
        painter.setPen(QColor(255, 179, 0));
        painter.drawText(QPointF(22, 111), "ALT   : N/A | HDG: N/A | SPD: N/A");
    }

    // Row 3: CONTROLLER COORDINATES
    if (m_ctrlHasGps) {
        painter.setPen(m_isTelemetryStale ? QColor(255, 179, 0) : QColor(0, 229, 255));
        QString ctrlPosStr = QString("CTRL  : %1°%2, %3°%4%5")
            .arg(qAbs(m_controllerLat), 7, 'f', 4)
            .arg(m_controllerLat >= 0 ? "N" : "S")
            .arg(qAbs(m_controllerLon), 7, 'f', 4)
            .arg(m_controllerLon >= 0 ? "E" : "W")
            .arg(m_isTelemetryStale ? " [STALE]" : "");
        painter.drawText(QPointF(22, 128), ctrlPosStr);
    } else {
        painter.setPen(QColor(255, 179, 0));
        painter.drawText(QPointF(22, 128), "CTRL  : N/A (AWAITING UART GPS)");
    }

    // Row 4: LINE OF SIGHT LINK
    if (m_planeHasGps && m_ctrlHasGps) {
        double distM = calculateDistanceMeters(m_controllerLat, m_controllerLon, m_planeLat, m_planeLon);
        double azDeg = calculateBearingDeg(m_controllerLat, m_controllerLon, m_planeLat, m_planeLon);
        QString distStr = (distM >= 1000.0) ? QString("%1 km").arg(distM / 1000.0, 0, 'f', 2) : QString("%1 m").arg(qRound(distM));
        painter.setPen(m_isTelemetryStale ? QColor(255, 179, 0) : QColor(130, 185, 225));
        painter.drawText(QPointF(22, 145), QString("LINK  : RANGE %1 | AZ %2°%3")
                         .arg(distStr)
                         .arg(static_cast<int>(azDeg), 3, 10, QChar('0'))
                         .arg(m_isTelemetryStale ? " [STALE]" : ""));
    } else {
        painter.setPen(QColor(255, 179, 0));
        painter.drawText(QPointF(22, 145), "LINK  : N/A (AWAITING GPS FIX)");
    }

    // Row 5: RADIO METRICS (RSSI / SNR)
    if (m_hasRadioMetrics) {
        if (m_isTelemetryStale) {
            painter.setPen(QColor(255, 179, 0));
            painter.drawText(QPointF(22, 162),
                QString("RADIO : RSSI %1 dBm | SNR %2 dB [STALE]")
                    .arg(m_rssi, 0, 'f', 1)
                    .arg(m_snr, 0, 'f', 1));
        } else {
            painter.setPen(QColor(0, 229, 255));
            painter.drawText(QPointF(22, 162),
                QString("RADIO : RSSI %1 dBm | SNR %2 dB")
                    .arg(m_rssi, 0, 'f', 1)
                    .arg(m_snr, 0, 'f', 1));
        }
    } else {
        painter.setPen(QColor(255, 179, 0));
        painter.drawText(QPointF(22, 162), "RADIO : N/A (NO RF PACKET) [STALE]");
    }

    // Row 6: STATUS LINE
    if (!m_uartConnected) {
        painter.setPen(QColor(255, 82, 82));
        painter.drawText(QPointF(22, 179), "STATUS: UART DISCONNECTED (NO PORT OPEN)");
    } else if (m_isTelemetryStale) {
        painter.setPen(QColor(255, 82, 82));
        painter.drawText(QPointF(22, 179),
            QString("STATUS: LINK STALE (NO UART DATA: %1s)").arg(m_staleSeconds, 0, 'f', 1));
    } else {
        painter.setPen(QColor(0, 230, 118));
        painter.drawText(QPointF(22, 179), "STATUS: TELEMETRY STREAM ACTIVE");
    }

    // 2. Bottom-Left Cursor Coordinates
    QRectF cursorRect(10, height() - 32, 270, 24);
    painter.setBrush(QColor(14, 18, 24, 220));
    painter.setPen(QPen(QColor(36, 52, 70), 1));
    painter.drawRoundedRect(cursorRect, 3, 3);

    painter.setPen(QColor(0, 255, 170));
    if (m_cursorValid) {
        painter.drawText(cursorRect, Qt::AlignCenter,
                         QString("CURSOR: %1°%2, %3°%4")
                         .arg(qAbs(m_cursorLat), 0, 'f', 5)
                         .arg(m_cursorLat >= 0 ? "N" : "S")
                         .arg(qAbs(m_cursorLon), 0, 'f', 5)
                         .arg(m_cursorLon >= 0 ? "E" : "W"));
    } else {
        painter.drawText(cursorRect, Qt::AlignCenter, "CURSOR: ---");
    }

    // 3. Bottom-Right Scale Bar & Zoom Level
    double latRad = qDegreesToRadians(m_centerLat);
    double metersPerPixel = (156543.03392 * qCos(latRad)) / (1 << m_zoom);
    double barWidthPx = 100.0;
    double distMeters = barWidthPx * metersPerPixel;
    QString scaleText = (distMeters >= 1000.0)
        ? QString("%1 km").arg(distMeters / 1000.0, 0, 'f', 1)
        : QString("%1 m").arg(qRound(distMeters));

    QRectF scaleRect(width() - 180, height() - 32, 170, 24);
    painter.setBrush(QColor(14, 18, 24, 220));
    painter.setPen(QPen(QColor(36, 52, 70), 1));
    painter.drawRoundedRect(scaleRect, 3, 3);

    painter.setPen(QColor(180, 205, 230));
    painter.drawText(QRectF(width() - 175, height() - 32, 80, 24), Qt::AlignCenter,
                     QString("ZOOM %1").arg(m_zoom));

    // Scale tick line
    double bx = width() - 85;
    double by = height() - 18;
    painter.setPen(QPen(QColor(0, 230, 118), 2));
    painter.drawLine(bx, by, bx + 70, by);
    painter.drawLine(bx, by - 3, bx, by + 3);
    painter.drawLine(bx + 70, by - 3, bx + 70, by + 3);

    painter.setPen(QColor(0, 255, 170));
    painter.drawText(QRectF(bx, by - 14, 70, 12), Qt::AlignCenter, scaleText);

    // 4. Compass Rose
    drawCompassRose(painter, QPointF(width() - 40, 70));

    painter.restore();
}

void map_widget::drawCompassRose(QPainter &painter, const QPointF &center)
{
    painter.save();
    painter.setBrush(QColor(14, 18, 24, 200));
    painter.setPen(QPen(QColor(36, 52, 70), 1));
    painter.drawEllipse(center, 22, 22);

    // North Pointer (Red)
    QPolygonF northArrow;
    northArrow << QPointF(center.x(), center.y() - 18)
               << QPointF(center.x() - 5, center.y() - 2)
               << QPointF(center.x() + 5, center.y() - 2);
    painter.setBrush(QColor(255, 60, 60));
    painter.setPen(Qt::NoPen);
    painter.drawPolygon(northArrow);

    // South Pointer (Gray)
    QPolygonF southArrow;
    southArrow << QPointF(center.x(), center.y() + 18)
               << QPointF(center.x() - 5, center.y() + 2)
               << QPointF(center.x() + 5, center.y() + 2);
    painter.setBrush(QColor(120, 140, 160));
    painter.drawPolygon(southArrow);

    QFont cFont("Consolas", 8, QFont::Bold);
    painter.setFont(cFont);
    painter.setPen(QColor(255, 255, 255));
    painter.drawText(QRectF(center.x() - 10, center.y() - 32, 20, 12), Qt::AlignCenter, "N");

    painter.restore();
}

void map_widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton) {
        double lat = 0.0, lon = 0.0;
        screenToLatLon(event->position(), lat, lon);

        int clickedWp = findWaypointNearScreen(event->position(), 22.0);
        int lastWp = m_waypoints.isEmpty() ? -1 : (m_waypoints.size() - 1);

        if (clickedWp >= 0) {
            ui->map_menu->configureForWaypoint(clickedWp, m_waypoints[clickedWp].label, lastWp);
        } else {
            ui->map_menu->configureForLocation(lat, lon, lastWp);
        }

        ui->map_menu->lastClickOnMap = event->position();

        int menuW = ui->map_menu->width();
        int menuH = ui->map_menu->height();
        int px = qBound(10, static_cast<int>(event->position().x()), width() - menuW - 10);
        int py = qBound(10, static_cast<int>(event->position().y()), height() - menuH - 10);

        ui->map_menu->move(px, py);
        ui->map_menu->show();
        ui->map_menu->raise();
    } else if (event->button() == Qt::LeftButton) {
        if (ui->map_menu->isVisible()) {
            ui->map_menu->close();
        }
        m_isDragging = true;
        m_lastMousePos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
    QFrame::mousePressEvent(event);
}

void map_widget::mouseMoveEvent(QMouseEvent *event)
{
    m_cursorValid = true;
    screenToLatLon(event->position(), m_cursorLat, m_cursorLon);

    if (m_isDragging) {
        QPoint delta = event->pos() - m_lastMousePos;
        m_lastMousePos = event->pos();

        QPointF centerWorld = TileFetcher::latLonToWorldPixels(m_centerLat, m_centerLon, m_zoom);
        centerWorld -= delta;
        TileFetcher::worldPixelsToLatLon(centerWorld.x(), centerWorld.y(), m_zoom, m_centerLat, m_centerLon);

        if (m_autoTrackPlane) {
            m_autoTrackPlane = false;
            ui->centerPlaneBtn->setText("⌖ TRACK PLANE");
        }
    }

    update();
    QFrame::mouseMoveEvent(event);
}

void map_widget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isDragging = false;
        unsetCursor();
    }
    QFrame::mouseReleaseEvent(event);
}

void map_widget::wheelEvent(QWheelEvent *event)
{
    int numDegrees = event->angleDelta().y() / 8;
    int numSteps = numDegrees / 15;
    if (numSteps == 0) return;

    int newZoom = qBound(3, m_zoom + numSteps, 18);
    if (newZoom != m_zoom) {
        double anchorLat, anchorLon;
        screenToLatLon(event->position(), anchorLat, anchorLon);

        m_zoom = newZoom;

        QPointF anchorNewWorld = TileFetcher::latLonToWorldPixels(anchorLat, anchorLon, m_zoom);
        QPointF mouseOffset = event->position() - QPointF(width() / 2.0, height() / 2.0);
        QPointF newCenterWorld = anchorNewWorld - mouseOffset;

        TileFetcher::worldPixelsToLatLon(newCenterWorld.x(), newCenterWorld.y(), m_zoom, m_centerLat, m_centerLon);
        update();
    }
    event->accept();
}

void map_widget::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    update();
}

#include "tile_fetcher.h"
#include <QStandardPaths>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <cmath>

TileFetcher::TileFetcher(QObject *parent)
    : QObject(parent)
    , m_netManager(new QNetworkAccessManager(this))
{
    m_memCache.setMaxCost(500); // Store up to 500 tiles in RAM

    // Set cache root directory in application local data
    QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (baseDir.isEmpty()) {
        baseDir = QDir::currentPath();
    }
    m_cacheRootDir = baseDir + "/map_cache";
    QDir().mkpath(m_cacheRootDir);

    connect(m_netManager, &QNetworkAccessManager::finished, this, &TileFetcher::onReplyFinished);
}

TileFetcher::~TileFetcher()
{
}

void TileFetcher::setLayer(MapTileLayer layer)
{
    if (m_layer != layer) {
        m_layer = layer;
        m_memCache.clear();
        m_pendingRequests.clear();
    }
}

QString TileFetcher::tileKey(int z, int x, int y) const
{
    return QString("%1_%2_%3_%4").arg(static_cast<int>(m_layer)).arg(z).arg(x).arg(y);
}

QString TileFetcher::tileDiskPath(int z, int x, int y) const
{
    QString ext = (m_layer == MapTileLayer::Satellite) ? ".jpg" : ".png";
    return QString("%1/%2/%3/%4/%5%6")
        .arg(m_cacheRootDir)
        .arg(static_cast<int>(m_layer))
        .arg(z)
        .arg(x)
        .arg(y)
        .arg(ext);
}

QUrl TileFetcher::tileUrl(int z, int x, int y) const
{
    switch (m_layer) {
    case MapTileLayer::TacticalDark: {
        static const QString subdomains[] = {"a", "b", "c", "d"};
        const QString &sub = subdomains[(x + y) % 4];
        return QUrl(QString("https://%1.basemaps.cartocdn.com/rastertiles/dark_all/%2/%3/%4.png")
                        .arg(sub).arg(z).arg(x).arg(y));
    }
    case MapTileLayer::Satellite:
        // ESRI uses z/y/x order
        return QUrl(QString("https://server.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/%1/%2/%3.jpg")
                        .arg(z).arg(y).arg(x));
    case MapTileLayer::OpenStreetMap:
    default:
        return QUrl(QString("https://tile.openstreetmap.org/%1/%2/%3.png").arg(z).arg(x).arg(y));
    }
}

bool TileFetcher::getTile(int z, int x, int y, QPixmap &outPixmap)
{
    // Validate bounds
    int maxIdx = maxTileIndex(z);
    if (x < 0 || x >= maxIdx || y < 0 || y >= maxIdx) {
        return false;
    }

    QString key = tileKey(z, x, y);

    // 1. Check in-memory cache
    if (m_memCache.contains(key)) {
        outPixmap = *m_memCache.object(key);
        return true;
    }

    // 2. Check disk cache
    QString path = tileDiskPath(z, x, y);
    if (QFileInfo::exists(path)) {
        QPixmap diskPixmap;
        if (diskPixmap.load(path)) {
            m_memCache.insert(key, new QPixmap(diskPixmap));
            outPixmap = diskPixmap;
            return true;
        }
    }

    // 3. Not available locally; request from network if not already pending
    if (!m_pendingRequests.contains(key)) {
        m_pendingRequests.insert(key);

        QUrl url = tileUrl(z, x, y);
        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::UserAgentHeader, "PlaneController/1.0 (tactical-gcs; qt6-client)");
        request.setAttribute(QNetworkRequest::Attribute(QNetworkRequest::User + 1), z);
        request.setAttribute(QNetworkRequest::Attribute(QNetworkRequest::User + 2), x);
        request.setAttribute(QNetworkRequest::Attribute(QNetworkRequest::User + 3), y);
        request.setAttribute(QNetworkRequest::Attribute(QNetworkRequest::User + 4), key);

        m_netManager->get(request);
    }

    return false;
}

void TileFetcher::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();

    int z = reply->request().attribute(QNetworkRequest::Attribute(QNetworkRequest::User + 1)).toInt();
    int x = reply->request().attribute(QNetworkRequest::Attribute(QNetworkRequest::User + 2)).toInt();
    int y = reply->request().attribute(QNetworkRequest::Attribute(QNetworkRequest::User + 3)).toInt();
    QString key = reply->request().attribute(QNetworkRequest::Attribute(QNetworkRequest::User + 4)).toString();

    m_pendingRequests.remove(key);

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QPixmap pixmap;
        if (pixmap.loadFromData(data)) {
            m_memCache.insert(key, new QPixmap(pixmap));

            // Persist to disk cache
            QString filePath = tileDiskPath(z, x, y);
            QDir().mkpath(QFileInfo(filePath).dir().absolutePath());
            pixmap.save(filePath);

            emit tileReady(z, x, y);
        }
    }
}

QPointF TileFetcher::latLonToWorldPixels(double lat, double lon, int zoom)
{
    lat = qBound(-85.05112878, lat, 85.05112878);
    lon = qBound(-180.0, lon, 180.0);

    double n = static_cast<double>(1 << zoom);
    double pxX = (lon + 180.0) / 360.0 * n * 256.0;

    double latRad = qDegreesToRadians(lat);
    double pxY = (1.0 - qLn(qTan(latRad) + 1.0 / qCos(latRad)) / M_PI) / 2.0 * n * 256.0;

    return QPointF(pxX, pxY);
}

void TileFetcher::worldPixelsToLatLon(double x, double y, int zoom, double &outLat, double &outLon)
{
    double n = static_cast<double>(1 << zoom);
    double tileX = x / 256.0;
    double tileY = y / 256.0;

    outLon = (tileX / n) * 360.0 - 180.0;
    double latRad = qAtan(std::sinh(M_PI * (1.0 - 2.0 * tileY / n)));
    outLat = qRadiansToDegrees(latRad);

    outLat = qBound(-85.05112878, outLat, 85.05112878);
    outLon = qBound(-180.0, outLon, 180.0);
}

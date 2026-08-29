#ifndef TILE_FETCHER_H
#define TILE_FETCHER_H

#include <QObject>
#include <QPixmap>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QCache>
#include <QSet>
#include <QDir>
#include <QPointF>
#include <QtMath>

enum class MapTileLayer {
    TacticalDark = 0,
    Satellite = 1,
    OpenStreetMap = 2
};

class TileFetcher : public QObject
{
    Q_OBJECT

public:
    explicit TileFetcher(QObject *parent = nullptr);
    ~TileFetcher();

    void setLayer(MapTileLayer layer);
    MapTileLayer currentLayer() const { return m_layer; }

    // Retrieve a tile; returns true and fills pixmap if cached/loaded, false if fetching queued
    bool getTile(int z, int x, int y, QPixmap &outPixmap);

    // Math utilities
    static QPointF latLonToWorldPixels(double lat, double lon, int zoom);
    static void worldPixelsToLatLon(double x, double y, int zoom, double &outLat, double &outLon);
    static int maxTileIndex(int zoom) { return (1 << zoom); }

signals:
    void tileReady(int z, int x, int y);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QString tileKey(int z, int x, int y) const;
    QString tileDiskPath(int z, int x, int y) const;
    QUrl tileUrl(int z, int x, int y) const;

    MapTileLayer m_layer = MapTileLayer::TacticalDark;
    QNetworkAccessManager *m_netManager;
    QCache<QString, QPixmap> m_memCache;
    QSet<QString> m_pendingRequests;
    QString m_cacheRootDir;
};

#endif // TILE_FETCHER_H

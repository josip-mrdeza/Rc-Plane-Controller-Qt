#ifndef BATTERY_GRAPH_WIDGET_H
#define BATTERY_GRAPH_WIDGET_H

#include <QFrame>
#include <QVector>
#include <QDateTime>
#include <QMouseEvent>
#include <QPaintEvent>

namespace Ui {
class battery_graph_widget;
}

struct BatterySample {
    qint64 timestampMs;     // Epoch milliseconds
    double relTimeSec;       // Elapsed seconds
    float vbat;              // Pack voltage (V)
    float chargeCurrent;     // Charging current (A) [Green line]
    float dischargeCurrent;  // Discharging current (A) [Red line]
    QVector<float> cells;    // Individual cell voltages (V)
};

class battery_graph_widget : public QFrame
{
    Q_OBJECT

public:
    explicit battery_graph_widget(QWidget *parent = nullptr);
    ~battery_graph_widget();

public slots:
    void addTelemetrySample(float vbat, float chargeCurrent, float dischargeCurrent, const QVector<float> &cells = {});
    void addTelemetrySample(float vbat, float current, const QVector<float> &cells = {});
    void clearHistory();
    void setTimeWindowSeconds(double seconds);

private slots:
    void onTimeWindowChanged(int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    Ui::battery_graph_widget *ui;

    // Coordinate mapping & rendering helpers
    QRectF fullGraphArea() const;
    QRectF voltageGraphArea() const;
    QRectF currentGraphArea() const;

    void drawVoltageGraph(QPainter &painter, const QRectF &area, double tMin, double tMax,
                          double vMin, double vMax, double cellMin, double cellMax);
    void drawCurrentGraph(QPainter &painter, const QRectF &area, double tMin, double tMax,
                          double maxCurrent);
    void drawCrosshairAndTooltip(QPainter &painter, const QRectF &voltArea, const QRectF &currArea,
                                 double tMin, double tMax, double vMin, double vMax,
                                 double cellMin, double cellMax, double maxCurrent);
    void updateHudAndGauges();

    // Data buffer
    QVector<BatterySample> m_samples;
    qint64 m_startEpochMs = 0;
    double m_timeWindowSec = 60.0; // Default 60 seconds
    bool m_estimateCellsIfMissing = true;

    // Channel toggles
    bool m_showVbat = true;
    bool m_showCharge = true;
    bool m_showDischarge = true;
    bool m_showCells = true;

    // Latest live values
    float m_latestVbat = 0.0f;
    float m_latestCharge = 0.0f;
    float m_latestDischarge = 0.0f;
    QVector<float> m_latestCells;
    bool m_hasLatestData = false;

    // Mouse hover
    QPointF m_mousePos;
    bool m_mouseHover = false;
};

#endif // BATTERY_GRAPH_WIDGET_H

#ifndef PID_GRAPH_WIDGET_H
#define PID_GRAPH_WIDGET_H

#include <QWidget>
#include <QPointF>
#include <QVector>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QContextMenuEvent>

enum class PidCurveType {
    Proportional,
    Integral,
    Derivative
};

struct PidPoint {
    double x; // 0.0 to 1.0 (normalized error/input)
    double y; // 0.0 to 2.5 (gain weight/output multiplier)
};

class pid_graph_widget : public QWidget
{
    Q_OBJECT

public:
    explicit pid_graph_widget(QWidget *parent = nullptr);

    // Set base PID gains for step response simulation
    void setBaseGains(double kp, double ki, double kd);

    // Curve data
    const QVector<PidPoint>& points(PidCurveType type) const;
    void setPoints(PidCurveType type, const QVector<PidPoint>& pts);
    void resetDefaultPoints();

    // Visibility toggles
    void setCurveVisible(PidCurveType type, bool visible);
    bool isCurveVisible(PidCurveType type) const;
    void setSimResponseVisible(bool visible);
    bool isSimResponseVisible() const;

    // Active editing curve
    void setActiveCurve(PidCurveType type);
    PidCurveType activeCurve() const { return m_activeCurve; }

    // Selected point access
    int selectedPointIndex() const { return m_selectedPointIdx; }
    void setSelectedPointY(double y);
    void setSelectedPointX(double x);

signals:
    void pointSelected(PidCurveType type, int index, double x, double y);
    void pointsChanged(PidCurveType type);
    void gainsRecalculated(double kp, double ki, double kd);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QRectF graphArea() const;
    QPointF dataToScreen(double x, double y) const;
    void screenToData(const QPointF &screenPt, double &outX, double &outY) const;
    int findPointNear(PidCurveType type, const QPointF &screenPt, double maxDistPx = 12.0) const;

    void drawGrid(QPainter &painter, const QRectF &area);
    void drawCurve(QPainter &painter, PidCurveType type, const QRectF &area);
    void drawPoints(QPainter &painter, PidCurveType type, const QRectF &area);
    void drawSimStepResponse(QPainter &painter, const QRectF &area);
    void drawHudOverlay(QPainter &painter, const QRectF &area);

    void recalculateStepResponse();

    QVector<PidPoint> m_pPoints;
    QVector<PidPoint> m_iPoints;
    QVector<PidPoint> m_dPoints;

    bool m_showP = true;
    bool m_showI = true;
    bool m_showD = true;
    bool m_showSimResponse = true;

    PidCurveType m_activeCurve = PidCurveType::Proportional;

    int m_selectedPointIdx = -1;
    PidCurveType m_selectedPointCurve = PidCurveType::Proportional;
    bool m_isDraggingPoint = false;
    QPointF m_mousePos;
    bool m_mouseHover = false;

    // Simulation gains
    double m_kp = 1.2;
    double m_ki = 0.4;
    double m_kd = 0.08;

    // Step response simulation curve
    QVector<QPointF> m_simCurve;
    double m_simRiseTime = 0.0;
    double m_simOvershoot = 0.0;
    double m_simSettlingTime = 0.0;
};

#endif // PID_GRAPH_WIDGET_H

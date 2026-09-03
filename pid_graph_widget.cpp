#include "pid_graph_widget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMenu>
#include <QtMath>
#include <algorithm>

pid_graph_widget::pid_graph_widget(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    resetDefaultPoints();
    recalculateStepResponse();
}

void pid_graph_widget::resetDefaultPoints()
{
    m_pPoints.clear();
    m_pPoints.append({0.00, 0.50});
    m_pPoints.append({0.25, 0.90});
    m_pPoints.append({0.50, 1.30});
    m_pPoints.append({0.75, 1.70});
    m_pPoints.append({1.00, 2.10});

    m_iPoints.clear();
    m_iPoints.append({0.00, 0.20});
    m_iPoints.append({0.30, 0.50});
    m_iPoints.append({0.60, 0.90});
    m_iPoints.append({1.00, 1.30});

    m_dPoints.clear();
    m_dPoints.append({0.00, 0.05});
    m_dPoints.append({0.25, 0.12});
    m_dPoints.append({0.50, 0.22});
    m_dPoints.append({0.80, 0.35});
    m_dPoints.append({1.00, 0.50});

    m_selectedPointIdx = -1;
    recalculateStepResponse();
    update();
}

void pid_graph_widget::setBaseGains(double kp, double ki, double kd)
{
    m_kp = kp;
    m_ki = ki;
    m_kd = kd;
    recalculateStepResponse();
    update();
}

const QVector<PidPoint>& pid_graph_widget::points(PidCurveType type) const
{
    switch (type) {
    case PidCurveType::Proportional: return m_pPoints;
    case PidCurveType::Integral: return m_iPoints;
    case PidCurveType::Derivative: return m_dPoints;
    }
    return m_pPoints;
}

void pid_graph_widget::setPoints(PidCurveType type, const QVector<PidPoint>& pts)
{
    switch (type) {
    case PidCurveType::Proportional: m_pPoints = pts; break;
    case PidCurveType::Integral: m_iPoints = pts; break;
    case PidCurveType::Derivative: m_dPoints = pts; break;
    }
    recalculateStepResponse();
    update();
    emit pointsChanged(type);
}

void pid_graph_widget::setCurveVisible(PidCurveType type, bool visible)
{
    switch (type) {
    case PidCurveType::Proportional: m_showP = visible; break;
    case PidCurveType::Integral: m_showI = visible; break;
    case PidCurveType::Derivative: m_showD = visible; break;
    }
    update();
}

bool pid_graph_widget::isCurveVisible(PidCurveType type) const
{
    switch (type) {
    case PidCurveType::Proportional: return m_showP;
    case PidCurveType::Integral: return m_showI;
    case PidCurveType::Derivative: return m_showD;
    }
    return true;
}

void pid_graph_widget::setSimResponseVisible(bool visible)
{
    m_showSimResponse = visible;
    update();
}

bool pid_graph_widget::isSimResponseVisible() const
{
    return m_showSimResponse;
}

void pid_graph_widget::setActiveCurve(PidCurveType type)
{
    m_activeCurve = type;
    m_selectedPointIdx = -1;
    update();
}

void pid_graph_widget::setSelectedPointY(double y)
{
    if (m_selectedPointIdx < 0) return;
    QVector<PidPoint> *targetPts = nullptr;
    switch (m_selectedPointCurve) {
    case PidCurveType::Proportional: targetPts = &m_pPoints; break;
    case PidCurveType::Integral: targetPts = &m_iPoints; break;
    case PidCurveType::Derivative: targetPts = &m_dPoints; break;
    }
    if (!targetPts || m_selectedPointIdx >= targetPts->size()) return;

    (*targetPts)[m_selectedPointIdx].y = qBound(0.0, y, 2.5);
    recalculateStepResponse();
    update();
    emit pointsChanged(m_selectedPointCurve);
}

void pid_graph_widget::setSelectedPointX(double x)
{
    if (m_selectedPointIdx < 0) return;
    QVector<PidPoint> *targetPts = nullptr;
    switch (m_selectedPointCurve) {
    case PidCurveType::Proportional: targetPts = &m_pPoints; break;
    case PidCurveType::Integral: targetPts = &m_iPoints; break;
    case PidCurveType::Derivative: targetPts = &m_dPoints; break;
    }
    if (!targetPts || m_selectedPointIdx >= targetPts->size()) return;

    // Anchor boundary points
    if (m_selectedPointIdx == 0) x = 0.0;
    else if (m_selectedPointIdx == targetPts->size() - 1) x = 1.0;
    else {
        double minX = (*targetPts)[m_selectedPointIdx - 1].x + 0.02;
        double maxX = (*targetPts)[m_selectedPointIdx + 1].x - 0.02;
        x = qBound(minX, x, maxX);
    }

    (*targetPts)[m_selectedPointIdx].x = x;
    recalculateStepResponse();
    update();
    emit pointsChanged(m_selectedPointCurve);
}

QRectF pid_graph_widget::graphArea() const
{
    return QRectF(52, 28, width() - 76, height() - 65);
}

QPointF pid_graph_widget::dataToScreen(double x, double y) const
{
    QRectF ga = graphArea();
    double sx = ga.left() + (x / 1.0) * ga.width();
    double sy = ga.bottom() - (y / 2.5) * ga.height();
    return QPointF(sx, sy);
}

void pid_graph_widget::screenToData(const QPointF &screenPt, double &outX, double &outY) const
{
    QRectF ga = graphArea();
    outX = qBound(0.0, (screenPt.x() - ga.left()) / ga.width() * 1.0, 1.0);
    outY = qBound(0.0, (ga.bottom() - screenPt.y()) / ga.height() * 2.5, 2.5);
}

int pid_graph_widget::findPointNear(PidCurveType type, const QPointF &screenPt, double maxDistPx) const
{
    const QVector<PidPoint>& pts = points(type);
    int bestIdx = -1;
    double minDistSq = maxDistPx * maxDistPx;

    for (int i = 0; i < pts.size(); ++i) {
        QPointF spt = dataToScreen(pts[i].x, pts[i].y);
        double dx = spt.x() - screenPt.x();
        double dy = spt.y() - screenPt.y();
        double dsq = dx * dx + dy * dy;
        if (dsq < minDistSq) {
            minDistSq = dsq;
            bestIdx = i;
        }
    }
    return bestIdx;
}

void pid_graph_widget::recalculateStepResponse()
{
    m_simCurve.clear();

    // Average gain weights from curves
    double pWeight = 1.0, iWeight = 1.0, dWeight = 1.0;
    if (!m_pPoints.isEmpty()) {
        double sum = 0; for (const auto &p : m_pPoints) sum += p.y;
        pWeight = sum / m_pPoints.size();
    }
    if (!m_iPoints.isEmpty()) {
        double sum = 0; for (const auto &p : m_iPoints) sum += p.y;
        iWeight = sum / m_iPoints.size();
    }
    if (!m_dPoints.isEmpty()) {
        double sum = 0; for (const auto &p : m_dPoints) sum += p.y;
        dWeight = sum / m_dPoints.size();
    }

    double effKp = m_kp * pWeight;
    double effKi = m_ki * iWeight;
    double effKd = m_kd * dWeight;

    // Simulate 2nd-order dynamic plant response to unit step (setpoint = 1.0)
    double dt = 0.015;
    double tTotal = 2.5;
    int steps = static_cast<int>(tTotal / dt);

    double setpoint = 1.0;
    double y = 0.0;
    double y_dot = 0.0;
    double integral = 0.0;
    double prev_error = 0.0;

    double maxVal = 0.0;
    double t90 = -1.0;
    double tSettle = -1.0;

    for (int i = 0; i <= steps; ++i) {
        double t = i * dt;
        double error = setpoint - y;
        integral += error * dt;
        integral = qBound(-2.0, integral, 2.0); // Anti-windup
        double derivative = (error - prev_error) / dt;
        prev_error = error;

        double u = effKp * error + effKi * integral + effKd * derivative;
        u = qBound(-2.5, u, 2.5);

        // Plant acceleration: simple damped rotational system (e.g. VTOL tilt/roll dynamics)
        double damping = 1.8;
        double inertia = 0.35;
        double y_ddot = (u - damping * y_dot) / inertia;

        y_dot += y_ddot * dt;
        y += y_dot * dt;

        m_simCurve.append(QPointF(t / tTotal, y));

        if (y > maxVal) maxVal = y;
        if (t90 < 0 && y >= 0.9 * setpoint) t90 = t;
        if (qAbs(y - setpoint) > 0.05 * setpoint) tSettle = t;
    }

    m_simRiseTime = (t90 > 0) ? t90 : 0.0;
    m_simOvershoot = qMax(0.0, ((maxVal - setpoint) / setpoint) * 100.0);
    m_simSettlingTime = (tSettle > 0) ? tSettle : 0.0;
}

void pid_graph_widget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Background fill
    painter.fillRect(rect(), QColor(10, 14, 20));

    QRectF ga = graphArea();

    // 1. Draw Grid and Axes
    drawGrid(painter, ga);

    // 2. Draw Simulated Closed-Loop Step Response
    if (m_showSimResponse) {
        drawSimStepResponse(painter, ga);
    }

    // 3. Draw Curves (inactive first, active last for crisp focus)
    if (m_showP && m_activeCurve != PidCurveType::Proportional) drawCurve(painter, PidCurveType::Proportional, ga);
    if (m_showI && m_activeCurve != PidCurveType::Integral) drawCurve(painter, PidCurveType::Integral, ga);
    if (m_showD && m_activeCurve != PidCurveType::Derivative) drawCurve(painter, PidCurveType::Derivative, ga);

    // Draw active curve on top
    if (m_activeCurve == PidCurveType::Proportional && m_showP) drawCurve(painter, PidCurveType::Proportional, ga);
    if (m_activeCurve == PidCurveType::Integral && m_showI) drawCurve(painter, PidCurveType::Integral, ga);
    if (m_activeCurve == PidCurveType::Derivative && m_showD) drawCurve(painter, PidCurveType::Derivative, ga);

    // 4. Draw Draggable Control Points
    if (m_showP) drawPoints(painter, PidCurveType::Proportional, ga);
    if (m_showI) drawPoints(painter, PidCurveType::Integral, ga);
    if (m_showD) drawPoints(painter, PidCurveType::Derivative, ga);

    // 5. Draw HUD and Overlay Metrics
    drawHudOverlay(painter, ga);
}

void pid_graph_widget::drawGrid(QPainter &painter, const QRectF &area)
{
    painter.save();

    // Graph viewport border
    painter.setPen(QPen(QColor(32, 46, 62), 1));
    painter.setBrush(QColor(13, 18, 26));
    painter.drawRect(area);

    QFont font("Consolas", 8);
    painter.setFont(font);

    // Horizontal grid lines (Gain / Output: 0.0 to 2.5)
    for (int i = 0; i <= 5; ++i) {
        double val = i * 0.5;
        double sy = area.bottom() - (val / 2.5) * area.height();

        painter.setPen(QPen(QColor(22, 33, 46), 1, Qt::DotLine));
        painter.drawLine(area.left(), sy, area.right(), sy);

        // Tick text on Y-axis
        painter.setPen(QColor(100, 125, 150));
        painter.drawText(QRectF(area.left() - 48, sy - 7, 42, 14), Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(val, 'f', 1));
    }

    // Reference line at y = 1.0 (Unit gain / Setpoint)
    double unitSy = area.bottom() - (1.0 / 2.5) * area.height();
    painter.setPen(QPen(QColor(0, 230, 118, 70), 1, Qt::DashLine));
    painter.drawLine(area.left(), unitSy, area.right(), unitSy);

    // Vertical grid lines (Normalized Input / Error: 0.0 to 1.0)
    for (int i = 0; i <= 5; ++i) {
        double val = i * 0.2;
        double sx = area.left() + (val / 1.0) * area.width();

        painter.setPen(QPen(QColor(22, 33, 46), 1, Qt::DotLine));
        painter.drawLine(sx, area.top(), sx, area.bottom());

        // Tick text on X-axis
        painter.setPen(QColor(100, 125, 150));
        painter.drawText(QRectF(sx - 20, area.bottom() + 4, 40, 14), Qt::AlignCenter,
                         QString::number(val, 'f', 1));
    }

    // Axis titles
    painter.setPen(QColor(140, 170, 200));
    painter.drawText(QRectF(area.left(), area.bottom() + 20, area.width(), 16), Qt::AlignCenter,
                     "ACTUATOR ERROR / NORMALIZED INPUT [0.0 → 1.0]");

    painter.save();
    painter.translate(area.left() - 36, area.top() + area.height() / 2.0);
    painter.rotate(-90);
    painter.drawText(QRectF(-60, -10, 120, 20), Qt::AlignCenter, "GAIN MULTIPLIER");
    painter.restore();

    painter.restore();
}

void pid_graph_widget::drawCurve(QPainter &painter, PidCurveType type, const QRectF &area)
{
    const QVector<PidPoint>& pts = points(type);
    if (pts.size() < 2) return;

    painter.save();

    QColor color;
    bool isActive = (type == m_activeCurve);
    int alpha = isActive ? 240 : 120;
    int fillAlpha = isActive ? 25 : 10;
    double width = isActive ? 2.5 : 1.5;

    switch (type) {
    case PidCurveType::Proportional: color = QColor(0, 229, 255); break; // Cyan
    case PidCurveType::Integral: color = QColor(255, 179, 0); break;   // Amber
    case PidCurveType::Derivative: color = QColor(255, 64, 129); break; // Magenta
    }

    QPainterPath curvePath;
    QPainterPath fillPath;

    QPointF p0 = dataToScreen(pts[0].x, pts[0].y);
    curvePath.moveTo(p0);
    fillPath.moveTo(dataToScreen(pts[0].x, 0.0));
    fillPath.lineTo(p0);

    // Smooth Catmull-Rom or cubic spline evaluation
    int steps = 120;
    for (int s = 1; s <= steps; ++s) {
        double t = s / static_cast<double>(steps);

        // Find segment
        int seg = 0;
        while (seg < pts.size() - 2 && pts[seg + 1].x < t) {
            seg++;
        }

        // Linear interpolation fallback with smoothing
        double x1 = pts[seg].x, y1 = pts[seg].y;
        double x2 = pts[seg + 1].x, y2 = pts[seg + 1].y;
        double ratio = (x2 > x1) ? qBound(0.0, (t - x1) / (x2 - x1), 1.0) : 0.0;

        // Smoothstep curve ratio
        double smoothRatio = ratio * ratio * (3.0 - 2.0 * ratio);
        double interpY = y1 + smoothRatio * (y2 - y1);

        QPointF pt = dataToScreen(t, interpY);
        curvePath.lineTo(pt);
        fillPath.lineTo(pt);
    }

    fillPath.lineTo(dataToScreen(pts.last().x, 0.0));
    fillPath.closeSubpath();

    // Area glow under active curve
    color.setAlpha(fillAlpha);
    painter.setBrush(color);
    painter.setPen(Qt::NoPen);
    painter.drawPath(fillPath);

    // Curve line
    color.setAlpha(alpha);
    painter.setPen(QPen(color, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPath(curvePath);

    painter.restore();
}

void pid_graph_widget::drawPoints(QPainter &painter, PidCurveType type, const QRectF &area)
{
    Q_UNUSED(area);
    const QVector<PidPoint>& pts = points(type);
    painter.save();

    QColor color;
    switch (type) {
    case PidCurveType::Proportional: color = QColor(0, 229, 255); break;
    case PidCurveType::Integral: color = QColor(255, 179, 0); break;
    case PidCurveType::Derivative: color = QColor(255, 64, 129); break;
    }

    bool isCurrentCurve = (type == m_activeCurve);

    for (int i = 0; i < pts.size(); ++i) {
        QPointF spt = dataToScreen(pts[i].x, pts[i].y);
        bool isSelected = (isCurrentCurve && m_selectedPointIdx == i);

        double radius = isSelected ? 6.5 : (isCurrentCurve ? 5.0 : 3.5);

        // Glow ring for selected point
        if (isSelected) {
            painter.setPen(QPen(QColor(255, 255, 255, 220), 1.5));
            painter.setBrush(QColor(color.red(), color.green(), color.blue(), 180));
            painter.drawEllipse(spt, radius + 3, radius + 3);
        }

        painter.setPen(QPen(QColor(10, 14, 20), 1.5));
        painter.setBrush(color);

        if (type == PidCurveType::Proportional) {
            painter.drawEllipse(spt, radius, radius);
        } else if (type == PidCurveType::Integral) {
            painter.drawRect(QRectF(spt.x() - radius, spt.y() - radius, radius * 2, radius * 2));
        } else {
            // Diamond for derivative
            QPolygonF diamond;
            diamond << QPointF(spt.x(), spt.y() - radius - 1)
                    << QPointF(spt.x() + radius + 1, spt.y())
                    << QPointF(spt.x(), spt.y() + radius + 1)
                    << QPointF(spt.x() - radius - 1, spt.y());
            painter.drawPolygon(diamond);
        }
    }

    painter.restore();
}

void pid_graph_widget::drawSimStepResponse(QPainter &painter, const QRectF &area)
{
    if (m_simCurve.isEmpty()) return;

    painter.save();
    QPainterPath simPath;
    bool first = true;

    for (const QPointF &pt : m_simCurve) {
        QPointF spt = dataToScreen(pt.x(), pt.y());
        if (first) {
            simPath.moveTo(spt);
            first = false;
        } else {
            simPath.lineTo(spt);
        }
    }

    // Green dashed simulated step response
    painter.setPen(QPen(QColor(0, 230, 118, 200), 2, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPath(simPath);

    painter.restore();
}

void pid_graph_widget::drawHudOverlay(QPainter &painter, const QRectF &area)
{
    painter.save();
    QFont hudFont("Consolas", 8, QFont::Bold);
    painter.setFont(hudFont);

    // Crosshairs and hover readout
    if (m_mouseHover && area.contains(m_mousePos)) {
        painter.setPen(QPen(QColor(70, 95, 125, 120), 1, Qt::DashLine));
        painter.drawLine(area.left(), m_mousePos.y(), area.right(), m_mousePos.y());
        painter.drawLine(m_mousePos.x(), area.top(), m_mousePos.x(), area.bottom());

        double hx = 0.0, hy = 0.0;
        screenToData(m_mousePos, hx, hy);

        QString hoverText = QString("X: %1 | Y: %2").arg(hx, 0, 'f', 2).arg(hy, 0, 'f', 2);
        QRectF tagRect(m_mousePos.x() + 10, m_mousePos.y() - 22, 110, 18);
        if (tagRect.right() > area.right()) tagRect.moveLeft(m_mousePos.x() - 120);
        if (tagRect.top() < area.top()) tagRect.moveTop(m_mousePos.y() + 10);

        painter.setBrush(QColor(14, 20, 28, 230));
        painter.setPen(QPen(QColor(0, 229, 255, 160), 1));
        painter.drawRoundedRect(tagRect, 2, 2);
        painter.setPen(QColor(0, 255, 170));
        painter.drawText(tagRect, Qt::AlignCenter, hoverText);
    }

    // Step response telemetry badge in top-right
    if (m_showSimResponse) {
        QRectF badgeRect(area.right() - 220, area.top() + 8, 212, 48);
        painter.setBrush(QColor(10, 16, 24, 230));
        painter.setPen(QPen(QColor(0, 230, 118, 120), 1));
        painter.drawRoundedRect(badgeRect, 3, 3);

        painter.setPen(QColor(0, 230, 118));
        painter.drawText(QRectF(badgeRect.left() + 8, badgeRect.top() + 4, badgeRect.width() - 16, 14),
                         Qt::AlignLeft, "// STEP RESPONSE METRICS //");

        painter.setPen(QColor(180, 210, 240));
        QString metrics = QString("Tr: %1s | Mp: %2% | Ts: %3s")
            .arg(m_simRiseTime, 0, 'f', 2)
            .arg(m_simOvershoot, 0, 'f', 1)
            .arg(m_simSettlingTime, 0, 'f', 2);
        painter.drawText(QRectF(badgeRect.left() + 8, badgeRect.top() + 22, badgeRect.width() - 16, 18),
                         Qt::AlignLeft, metrics);
    }

    painter.restore();
}

void pid_graph_widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        int idx = findPointNear(m_activeCurve, event->position(), 14.0);
        if (idx >= 0) {
            m_selectedPointIdx = idx;
            m_selectedPointCurve = m_activeCurve;
            m_isDraggingPoint = true;

            const PidPoint &pt = points(m_activeCurve)[idx];
            emit pointSelected(m_activeCurve, idx, pt.x, pt.y);
            update();
            return;
        } else {
            // Check other visible curves
            for (auto cType : {PidCurveType::Proportional, PidCurveType::Integral, PidCurveType::Derivative}) {
                if (cType == m_activeCurve) continue;
                if (!isCurveVisible(cType)) continue;
                idx = findPointNear(cType, event->position(), 12.0);
                if (idx >= 0) {
                    m_activeCurve = cType;
                    m_selectedPointIdx = idx;
                    m_selectedPointCurve = cType;
                    m_isDraggingPoint = true;
                    const PidPoint &pt = points(cType)[idx];
                    emit pointSelected(cType, idx, pt.x, pt.y);
                    update();
                    return;
                }
            }
        }
        m_selectedPointIdx = -1;
        update();
    }
    QWidget::mousePressEvent(event);
}

void pid_graph_widget::mouseMoveEvent(QMouseEvent *event)
{
    m_mousePos = event->position();
    m_mouseHover = true;

    if (m_isDraggingPoint && m_selectedPointIdx >= 0) {
        double nx = 0.0, ny = 0.0;
        screenToData(event->position(), nx, ny);

        QVector<PidPoint> *targetPts = nullptr;
        switch (m_selectedPointCurve) {
        case PidCurveType::Proportional: targetPts = &m_pPoints; break;
        case PidCurveType::Integral: targetPts = &m_iPoints; break;
        case PidCurveType::Derivative: targetPts = &m_dPoints; break;
        }

        if (targetPts && m_selectedPointIdx < targetPts->size()) {
            // Boundary points X cannot change (remain 0.0 and 1.0)
            if (m_selectedPointIdx == 0) {
                nx = 0.0;
            } else if (m_selectedPointIdx == targetPts->size() - 1) {
                nx = 1.0;
            } else {
                double minX = (*targetPts)[m_selectedPointIdx - 1].x + 0.02;
                double maxX = (*targetPts)[m_selectedPointIdx + 1].x - 0.02;
                nx = qBound(minX, nx, maxX);
            }

            ny = qBound(0.0, ny, 2.5);

            (*targetPts)[m_selectedPointIdx].x = nx;
            (*targetPts)[m_selectedPointIdx].y = ny;

            recalculateStepResponse();
            emit pointSelected(m_selectedPointCurve, m_selectedPointIdx, nx, ny);
            emit pointsChanged(m_selectedPointCurve);
        }
    }
    update();
    QWidget::mouseMoveEvent(event);
}

void pid_graph_widget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isDraggingPoint = false;
    }
    QWidget::mouseReleaseEvent(event);
}

void pid_graph_widget::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QRectF ga = graphArea();
        if (ga.contains(event->position())) {
            double nx = 0.0, ny = 0.0;
            screenToData(event->position(), nx, ny);

            QVector<PidPoint> *targetPts = nullptr;
            switch (m_activeCurve) {
            case PidCurveType::Proportional: targetPts = &m_pPoints; break;
            case PidCurveType::Integral: targetPts = &m_iPoints; break;
            case PidCurveType::Derivative: targetPts = &m_dPoints; break;
            }

            if (targetPts) {
                // Insert in sorted order
                int insertIdx = 0;
                while (insertIdx < targetPts->size() && (*targetPts)[insertIdx].x < nx) {
                    insertIdx++;
                }

                targetPts->insert(insertIdx, {nx, ny});
                m_selectedPointIdx = insertIdx;
                m_selectedPointCurve = m_activeCurve;
                recalculateStepResponse();
                emit pointSelected(m_activeCurve, insertIdx, nx, ny);
                emit pointsChanged(m_activeCurve);
                update();
                return;
            }
        }
    }
    QWidget::mouseDoubleClickEvent(event);
}

void pid_graph_widget::contextMenuEvent(QContextMenuEvent *event)
{
    int idx = findPointNear(m_activeCurve, event->pos(), 14.0);
    QMenu menu(this);
    menu.setStyleSheet("QMenu { background-color: #121820; color: #d0e0f0; border: 1px solid #00e5ff; font-family: 'Consolas', monospace; font-size: 11px; } QMenu::item:selected { background-color: #1f2d3d; color: #00ffcc; }");

    QVector<PidPoint> *targetPts = nullptr;
    switch (m_activeCurve) {
    case PidCurveType::Proportional: targetPts = &m_pPoints; break;
    case PidCurveType::Integral: targetPts = &m_iPoints; break;
    case PidCurveType::Derivative: targetPts = &m_dPoints; break;
    }

    if (idx > 0 && idx < targetPts->size() - 1) { // Can't delete boundary points
        QAction *removeAct = menu.addAction(QString("✕ Remove Point #%1").arg(idx + 1));
        connect(removeAct, &QAction::triggered, this, [this, targetPts, idx]() {
            targetPts->removeAt(idx);
            m_selectedPointIdx = -1;
            recalculateStepResponse();
            emit pointsChanged(m_activeCurve);
            update();
        });
    }

    QAction *resetAct = menu.addAction("⤺ Reset All Curves to Default");
    connect(resetAct, &QAction::triggered, this, &pid_graph_widget::resetDefaultPoints);

    menu.exec(event->globalPos());
}

void pid_graph_widget::leaveEvent(QEvent *event)
{
    m_mouseHover = false;
    update();
    QWidget::leaveEvent(event);
}

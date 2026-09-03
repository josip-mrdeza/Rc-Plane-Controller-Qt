#include "battery_graph_widget.h"
#include "ui_battery_graph_widget.h"
#include <QPainter>
#include <QPainterPath>
#include <QProgressBar>
#include <QtMath>
#include <algorithm>

battery_graph_widget::battery_graph_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::battery_graph_widget)
{
    ui->setupUi(this);
    setMouseTracking(true);

    m_startEpochMs = QDateTime::currentMSecsSinceEpoch();

    // Toolbar connections
    connect(ui->comboTimeWindow, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &battery_graph_widget::onTimeWindowChanged);

    connect(ui->btnToggleVbat, &QPushButton::toggled, this, [this](bool checked) {
        m_showVbat = checked;
        update();
    });
    connect(ui->btnToggleCharge, &QPushButton::toggled, this, [this](bool checked) {
        m_showCharge = checked;
        update();
    });
    connect(ui->btnToggleDischarge, &QPushButton::toggled, this, [this](bool checked) {
        m_showDischarge = checked;
        update();
    });
    connect(ui->btnToggleCells, &QPushButton::toggled, this, [this](bool checked) {
        m_showCells = checked;
        update();
    });

    connect(ui->btnClear, &QPushButton::clicked, this, &battery_graph_widget::clearHistory);

    // Initial placeholder sample
    addTelemetrySample(15.80f, 1.56f, 3.45f, {3.95f, 3.96f, 3.94f, 3.95f});
}

battery_graph_widget::~battery_graph_widget()
{
    delete ui;
}

void battery_graph_widget::addTelemetrySample(float vbat, float chargeCurrent, float dischargeCurrent, const QVector<float> &cells)
{
    qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (m_samples.isEmpty() && m_startEpochMs == 0) {
        m_startEpochMs = nowMs;
    }

    double relSec = (nowMs - m_startEpochMs) / 1000.0;

    BatterySample sample;
    sample.timestampMs = nowMs;
    sample.relTimeSec = relSec;
    sample.vbat = vbat;
    sample.chargeCurrent = qMax(0.0f, chargeCurrent);
    sample.dischargeCurrent = qMax(0.0f, dischargeCurrent);

    // Handle cell voltages
    if (!cells.isEmpty()) {
        sample.cells = cells;
    } else if (m_estimateCellsIfMissing && vbat > 5.0f) {
        int cellCount = 4;
        if (vbat < 9.0f) cellCount = 2;
        else if (vbat < 13.0f) cellCount = 3;
        else if (vbat < 18.0f) cellCount = 4;
        else cellCount = 6;

        float avgCell = vbat / cellCount;
        sample.cells.resize(cellCount);
        for (int c = 0; c < cellCount; ++c) {
            float delta = ((c % 2 == 0) ? 0.005f : -0.004f) * (c + 1);
            sample.cells[c] = avgCell + delta;
        }
    }

    m_samples.append(sample);

    if (m_samples.size() > 10000) {
        m_samples.removeFirst();
    }

    m_latestVbat = sample.vbat;
    m_latestCharge = sample.chargeCurrent;
    m_latestDischarge = sample.dischargeCurrent;
    m_latestCells = sample.cells;
    m_hasLatestData = true;

    updateHudAndGauges();
    update();
}

void battery_graph_widget::addTelemetrySample(float vbat, float current, const QVector<float> &cells)
{
    float chg = (current > 0.0f) ? current : 0.0f;
    float dis = (current < 0.0f) ? -current : 0.0f;
    addTelemetrySample(vbat, chg, dis, cells);
}

void battery_graph_widget::clearHistory()
{
    m_samples.clear();
    m_startEpochMs = QDateTime::currentMSecsSinceEpoch();
    updateHudAndGauges();
    update();
}

void battery_graph_widget::setTimeWindowSeconds(double seconds)
{
    m_timeWindowSec = seconds;
    update();
}

void battery_graph_widget::onTimeWindowChanged(int index)
{
    switch (index) {
    case 0: m_timeWindowSec = 30.0; break;
    case 1: m_timeWindowSec = 60.0; break;
    case 2: m_timeWindowSec = 300.0; break;
    case 3: m_timeWindowSec = 900.0; break;
    case 4: m_timeWindowSec = 999999.0; break;
    default: m_timeWindowSec = 60.0; break;
    }
    update();
}

void battery_graph_widget::updateHudAndGauges()
{
    if (!m_hasLatestData) return;

    // 1. Pack Voltage Card
    ui->valVbat->setText(QString("%1 V").arg(m_latestVbat, 0, 'f', 2));
    int cellCount = m_latestCells.isEmpty() ? 4 : m_latestCells.size();
    float avgCell = m_latestVbat / (cellCount > 0 ? cellCount : 1);
    ui->subVbat->setText(QString("Config: %1S LiPo (%2V/cell)").arg(cellCount).arg(avgCell, 0, 'f', 2));

    // 2. Current Card (Charging Green, Discharging Red)
    ui->valCurrent->setText(QString("Chg %1A | Dis %2A")
                            .arg(m_latestCharge, 0, 'f', 2)
                            .arg(m_latestDischarge, 0, 'f', 2));
    float netFlow = m_latestCharge - m_latestDischarge;
    ui->subCurrent->setText(QString("Net Flow: %1%2 A")
                            .arg(netFlow >= 0 ? "+" : "-")
                            .arg(qAbs(netFlow), 0, 'f', 2));

    // 3. Power Card
    float powerWatts = m_latestVbat * m_latestDischarge;
    ui->valPower->setText(QString("%1 W").arg(powerWatts, 0, 'f', 1));
    ui->subPower->setText(QString("Load: %1 W | Solar: %2 W")
                          .arg(m_latestVbat * m_latestDischarge, 0, 'f', 1)
                          .arg(m_latestVbat * m_latestCharge, 0, 'f', 1));

    // 4. Cell Imbalance Card
    if (!m_latestCells.isEmpty()) {
        float minC = *std::min_element(m_latestCells.begin(), m_latestCells.end());
        float maxC = *std::max_element(m_latestCells.begin(), m_latestCells.end());
        int deltaMv = qRound((maxC - minC) * 1000.0f);
        ui->valDelta->setText(QString("%1 mV").arg(deltaMv));
        if (deltaMv <= 25) {
            ui->subDelta->setText("Balance: OPTIMAL (< 25mV)");
            ui->subDelta->setStyleSheet("color: #00ffaa; font-size: 9px;");
        } else if (deltaMv <= 60) {
            ui->subDelta->setText("Balance: ACCEPTABLE (< 60mV)");
            ui->subDelta->setStyleSheet("color: #ffeb3b; font-size: 9px;");
        } else {
            ui->subDelta->setText("Balance: WARNING (IMBALANCE)");
            ui->subDelta->setStyleSheet("color: #ff5252; font-size: 9px;");
        }
    }

    // 5. Estimated SoC (%)
    float soc = qBound(0.0f, (avgCell - 3.50f) / (4.20f - 3.50f) * 100.0f, 100.0f);
    ui->valSoc->setText(QString("%1 %").arg(qRound(soc)));

    // 6. Refresh Bottom Cell Gauges: Dynamic Grid Layout (max 4 per row, extra below, scrollable)
    QLayoutItem *child;
    while ((child = ui->cellGridLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    const QStringList cellColorNames = {
        "#00e676", "#ffeb3b", "#ff4081", "#b388ff", "#40c4ff", "#ff6e40", "#69f0ae", "#ffd740"
    };

    int numCells = m_latestCells.size();
    int numCols = (numCells <= 4) ? qMax(1, numCells) : 4;

    for (int c = 0; c < 12; ++c) {
        ui->cellGridLayout->setColumnStretch(c, (c < numCols) ? 1 : 0);
    }

    for (int i = 0; i < numCells; ++i) {
        float cv = m_latestCells[i];
        int row = (numCells <= 4) ? 0 : (i / 4);
        int col = (numCells <= 4) ? i : (i % 4);

        QFrame *cBox = new QFrame(ui->cellScrollWidget);
        cBox->setStyleSheet("background-color: #0d131a; border: 1px solid #1c2a38; border-radius: 4px; padding: 2px;");
        QVBoxLayout *cLayout = new QVBoxLayout(cBox);
        cLayout->setContentsMargins(6, 3, 6, 3);
        cLayout->setSpacing(2);

        QString cCol = cellColorNames[i % cellColorNames.size()];

        QLabel *cTitle = new QLabel(QString("CELL %1").arg(i + 1), cBox);
        cTitle->setStyleSheet(QString("color: %1; font-size: 9px; font-weight: bold;").arg(cCol));
        cLayout->addWidget(cTitle);

        QLabel *cVal = new QLabel(QString("%1 V").arg(cv, 0, 'f', 3), cBox);
        cVal->setStyleSheet("color: #ffffff; font-size: 12px; font-weight: bold;");
        cLayout->addWidget(cVal);

        QProgressBar *cProg = new QProgressBar(cBox);
        cProg->setFixedHeight(7);
        cProg->setTextVisible(false);
        int cPct = qBound(0, static_cast<int>((cv - 3.30f) / (4.20f - 3.30f) * 100.0f), 100);
        cProg->setValue(cPct);
        cProg->setStyleSheet(QString("QProgressBar { background: #101620; border: 1px solid #1c2736; border-radius: 2px; }"
                                     "QProgressBar::chunk { background: %1; border-radius: 2px; }").arg(cCol));
        cLayout->addWidget(cProg);

        ui->cellGridLayout->addWidget(cBox, row, col);
    }
}

QRectF battery_graph_widget::fullGraphArea() const
{
    QPoint placeholderPos = ui->graphPlaceholder->mapTo(this, QPoint(0, 0));
    QSize placeholderSize = ui->graphPlaceholder->size();
    return QRectF(placeholderPos.x() + 54, placeholderPos.y() + 6,
                  placeholderSize.width() - 110, placeholderSize.height() - 24);
}

QRectF battery_graph_widget::voltageGraphArea() const
{
    QRectF full = fullGraphArea();
    double gap = 24.0;
    double hVolt = (full.height() - gap) * 0.58;
    return QRectF(full.left(), full.top() + 12, full.width(), hVolt - 12);
}

QRectF battery_graph_widget::currentGraphArea() const
{
    QRectF full = fullGraphArea();
    double gap = 24.0;
    double hVolt = (full.height() - gap) * 0.58;
    double hCurr = (full.height() - gap) * 0.42;
    return QRectF(full.left(), full.top() + hVolt + gap + 10, full.width(), hCurr - 22);
}

void battery_graph_widget::paintEvent(QPaintEvent *event)
{
    QFrame::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QRectF voltArea = voltageGraphArea();
    QRectF currArea = currentGraphArea();
    if (voltArea.width() < 100 || voltArea.height() < 60 || currArea.height() < 40) return;

    if (m_samples.isEmpty()) {
        painter.fillRect(voltArea, QColor(10, 14, 20));
        painter.fillRect(currArea, QColor(10, 14, 20));
        painter.setPen(QColor(80, 105, 130));
        painter.setFont(QFont("Consolas", 11, QFont::Bold));
        painter.drawText(voltArea, Qt::AlignCenter, "WAITING FOR BATTERY TELEMETRY STREAM...");
        return;
    }

    double tMax = m_samples.last().relTimeSec;
    double tMin = (m_timeWindowSec >= 999990.0) ? m_samples.first().relTimeSec : qMax(0.0, tMax - m_timeWindowSec);

    double vMin = 999.0, vMax = -999.0;
    double cellMin = 999.0, cellMax = -999.0;
    double maxCurrent = 0.5;

    for (const auto &s : m_samples) {
        if (s.relTimeSec < tMin) continue;
        if (s.vbat < vMin) vMin = s.vbat;
        if (s.vbat > vMax) vMax = s.vbat;

        if (s.chargeCurrent > maxCurrent) maxCurrent = s.chargeCurrent;
        if (s.dischargeCurrent > maxCurrent) maxCurrent = s.dischargeCurrent;

        for (float cv : s.cells) {
            if (cv < cellMin) cellMin = cv;
            if (cv > cellMax) cellMax = cv;
        }
    }

    if (vMin > vMax) { vMin = 13.0; vMax = 17.0; }
    if (cellMin > cellMax) { cellMin = 3.20; cellMax = 4.25; }

    double vPadding = qMax(0.3, (vMax - vMin) * 0.12);
    vMin -= vPadding;
    vMax += vPadding;

    maxCurrent = qMax(1.0, maxCurrent * 1.15);

    double cellPadding = 0.05;
    cellMin -= cellPadding;
    cellMax += cellPadding;

    // 1. Draw Graph 1: Voltages (Pack V on Left Axis, Single Cell on Right Axis)
    drawVoltageGraph(painter, voltArea, tMin, tMax, vMin, vMax, cellMin, cellMax);

    // 2. Draw Graph 2: Current (Charging Green line, Discharging Red line from 0A)
    drawCurrentGraph(painter, currArea, tMin, tMax, maxCurrent);

    // 3. Draw Synchronized Crosshair and Tooltip
    if (m_mouseHover) {
        QRectF full = fullGraphArea();
        if (full.contains(m_mousePos)) {
            drawCrosshairAndTooltip(painter, voltArea, currArea, tMin, tMax, vMin, vMax, cellMin, cellMax, maxCurrent);
        }
    }
}

void battery_graph_widget::drawVoltageGraph(QPainter &painter, const QRectF &area, double tMin, double tMax,
                                            double vMin, double vMax, double cellMin, double cellMax)
{
    painter.save();

    painter.fillRect(area, QColor(10, 14, 20));

    painter.setPen(QPen(QColor(28, 40, 54), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(area);

    QFont font("Consolas", 8);
    painter.setFont(font);

    int yDivs = 5;
    for (int i = 0; i <= yDivs; ++i) {
        double ratio = i / static_cast<double>(yDivs);
        double sy = area.bottom() - ratio * area.height();

        painter.setPen(QPen(QColor(20, 29, 40), 1, Qt::DotLine));
        painter.drawLine(area.left(), sy, area.right(), sy);

        // Left Axis: Pack Voltage (Cyan)
        double vVal = vMin + ratio * (vMax - vMin);
        painter.setPen(QColor(0, 229, 255, 200));
        painter.drawText(QRectF(area.left() - 50, sy - 7, 44, 14), Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(vVal, 'f', 1) + "V");

        // Right Axis: Single Cell Scale (Yellow)
        double cVal = cellMin + ratio * (cellMax - cellMin);
        painter.setPen(QColor(255, 215, 64, 200));
        painter.drawText(QRectF(area.right() + 6, sy - 7, 48, 14), Qt::AlignLeft | Qt::AlignVCenter,
                         QString::number(cVal, 'f', 2) + "V");
    }

    // Header Labels (No icons)
    painter.setFont(QFont("Consolas", 8, QFont::Bold));
    painter.setPen(QColor(0, 229, 255));
    painter.drawText(QRectF(area.left(), area.top() - 14, 260, 14), Qt::AlignLeft, "PACK VOLTAGE (V) [CYAN]");

    painter.setPen(QColor(255, 215, 64));
    painter.drawText(QRectF(area.right() - 260, area.top() - 14, 260, 14), Qt::AlignRight, "CELL SCALE (V) [DOTTED]");

    const QVector<QColor> cellColors = {
        QColor(0, 230, 118), QColor(255, 235, 59), QColor(255, 64, 129), QColor(179, 136, 255),
        QColor(64, 196, 255), QColor(255, 110, 64), QColor(105, 240, 174), QColor(255, 215, 64)
    };

    // A. Draw Individual Cell Voltages (Dotted lines mapped to Right Axis)
    if (m_showCells) {
        int maxCells = 0;
        for (const auto &s : m_samples) {
            if (s.cells.size() > maxCells) maxCells = s.cells.size();
        }

        for (int c = 0; c < maxCells; ++c) {
            QPainterPath cellPath;
            bool first = true;

            for (const auto &s : m_samples) {
                if (s.relTimeSec < tMin || c >= s.cells.size()) continue;

                double xRatio = (s.relTimeSec - tMin) / (tMax - tMin);
                double yRatio = (s.cells[c] - cellMin) / (cellMax - cellMin);

                double sx = area.left() + xRatio * area.width();
                double sy = area.bottom() - yRatio * area.height();

                if (first) {
                    cellPath.moveTo(sx, sy);
                    first = false;
                } else {
                    cellPath.lineTo(sx, sy);
                }
            }

            QColor col = cellColors[c % cellColors.size()];
            QPen pen(col, 1.8, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setDashPattern({4, 4});
            painter.setPen(pen);
            painter.drawPath(cellPath);
        }
    }

    // B. Draw Total Battery Pack Voltage (Solid Cyan Line mapped to Left Axis)
    if (m_showVbat) {
        QPainterPath vbatPath;
        bool first = true;

        for (const auto &s : m_samples) {
            if (s.relTimeSec < tMin) continue;

            double xRatio = (s.relTimeSec - tMin) / (tMax - tMin);
            double yRatio = (s.vbat - vMin) / (vMax - vMin);

            double sx = area.left() + xRatio * area.width();
            double sy = area.bottom() - yRatio * area.height();

            if (first) {
                vbatPath.moveTo(sx, sy);
                first = false;
            } else {
                vbatPath.lineTo(sx, sy);
            }
        }

        painter.setPen(QPen(QColor(0, 229, 255, 60), 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(vbatPath);
        painter.setPen(QPen(QColor(0, 229, 255, 240), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(vbatPath);
    }

    painter.restore();
}

void battery_graph_widget::drawCurrentGraph(QPainter &painter, const QRectF &area, double tMin, double tMax,
                                            double maxCurrent)
{
    painter.save();

    painter.fillRect(area, QColor(10, 14, 20));

    painter.setPen(QPen(QColor(28, 40, 54), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(area);

    QFont font("Consolas", 8);
    painter.setFont(font);

    // Horizontal Current Grid Lines from 0A up to maxCurrent
    int yDivs = 4;
    for (int i = 0; i <= yDivs; ++i) {
        double ratio = i / static_cast<double>(yDivs);
        double sy = area.bottom() - ratio * area.height();

        painter.setPen(QPen(QColor(20, 29, 40), 1, Qt::DotLine));
        painter.drawLine(area.left(), sy, area.right(), sy);

        double iVal = ratio * maxCurrent;
        painter.setPen(QColor(180, 200, 220, 200));
        painter.drawText(QRectF(area.left() - 50, sy - 7, 44, 14), Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(iVal, 'f', 1) + "A");
    }

    // 0.0 A Baseline highlight
    painter.setPen(QPen(QColor(255, 255, 255, 80), 1.5, Qt::SolidLine));
    painter.drawLine(area.left(), area.bottom(), area.right(), area.bottom());

    // Vertical Time Grid Lines & Time Axis (Bottom)
    int xDivs = 6;
    for (int i = 0; i <= xDivs; ++i) {
        double ratio = i / static_cast<double>(xDivs);
        double sx = area.left() + ratio * area.width();

        painter.setPen(QPen(QColor(20, 29, 40), 1, Qt::DotLine));
        painter.drawLine(sx, area.top(), sx, area.bottom());

        double tVal = tMin + ratio * (tMax - tMin);
        double offsetSec = tVal - tMax;

        QString tStr = (offsetSec >= -0.05) ? "NOW" : QString("%1s").arg(qRound(offsetSec));
        painter.setPen(QColor(120, 150, 180));
        painter.drawText(QRectF(sx - 25, area.bottom() + 4, 50, 14), Qt::AlignCenter, tStr);
    }

    // Header Labels (No icons)
    painter.setFont(QFont("Consolas", 8, QFont::Bold));
    painter.setPen(QColor(0, 230, 118));
    painter.drawText(QRectF(area.left(), area.top() - 14, 200, 14), Qt::AlignLeft, "CHARGING CURRENT (A) [GREEN]");

    painter.setPen(QColor(255, 82, 82));
    painter.drawText(QRectF(area.right() - 240, area.top() - 14, 240, 14), Qt::AlignRight, "DISCHARGING CURRENT (A) [RED]");

    // Line 1: Charging Current (Green line)
    if (m_showCharge) {
        QPainterPath chgPath;
        bool first = true;

        for (const auto &s : m_samples) {
            if (s.relTimeSec < tMin) continue;

            double xRatio = (s.relTimeSec - tMin) / (tMax - tMin);
            double yRatio = s.chargeCurrent / maxCurrent;

            double sx = area.left() + xRatio * area.width();
            double sy = area.bottom() - yRatio * area.height();

            if (first) {
                chgPath.moveTo(sx, sy);
                first = false;
            } else {
                chgPath.lineTo(sx, sy);
            }
        }

        painter.setPen(QPen(QColor(0, 230, 118, 60), 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(chgPath);
        painter.setPen(QPen(QColor(0, 230, 118, 240), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(chgPath);
    }

    // Line 2: Discharging Current (Red line)
    if (m_showDischarge) {
        QPainterPath disPath;
        bool first = true;

        for (const auto &s : m_samples) {
            if (s.relTimeSec < tMin) continue;

            double xRatio = (s.relTimeSec - tMin) / (tMax - tMin);
            double yRatio = s.dischargeCurrent / maxCurrent;

            double sx = area.left() + xRatio * area.width();
            double sy = area.bottom() - yRatio * area.height();

            if (first) {
                disPath.moveTo(sx, sy);
                first = false;
            } else {
                disPath.lineTo(sx, sy);
            }
        }

        painter.setPen(QPen(QColor(255, 82, 82, 60), 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(disPath);
        painter.setPen(QPen(QColor(255, 82, 82, 240), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(disPath);
    }

    painter.restore();
}

void battery_graph_widget::drawCrosshairAndTooltip(QPainter &painter, const QRectF &voltArea, const QRectF &currArea,
                                                   double tMin, double tMax, double vMin, double vMax,
                                                   double cellMin, double cellMax, double maxCurrent)
{
    painter.save();

    double mx = m_mousePos.x();
    double my = m_mousePos.y();

    painter.setPen(QPen(QColor(70, 95, 125, 160), 1, Qt::DashLine));
    painter.drawLine(mx, voltArea.top(), mx, currArea.bottom());

    double targetSec = tMin + ((mx - voltArea.left()) / voltArea.width()) * (tMax - tMin);
    const BatterySample *closest = nullptr;
    double minDiff = 999999.0;

    for (const auto &s : m_samples) {
        double diff = qAbs(s.relTimeSec - targetSec);
        if (diff < minDiff) {
            minDiff = diff;
            closest = &s;
        }
    }

    if (closest) {
        double sx = voltArea.left() + ((closest->relTimeSec - tMin) / (tMax - tMin)) * voltArea.width();

        // Voltage markers
        double syV = voltArea.bottom() - ((closest->vbat - vMin) / (vMax - vMin)) * voltArea.height();
        painter.setBrush(QColor(0, 229, 255));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawEllipse(QPointF(sx, syV), 4, 4);

        const QVector<QColor> cellColors = {
            QColor(0, 230, 118), QColor(255, 235, 59), QColor(255, 64, 129), QColor(179, 136, 255),
            QColor(64, 196, 255), QColor(255, 110, 64), QColor(105, 240, 174), QColor(255, 215, 64)
        };

        for (int c = 0; c < closest->cells.size(); ++c) {
            double syC = voltArea.bottom() - ((closest->cells[c] - cellMin) / (cellMax - cellMin)) * voltArea.height();
            painter.setBrush(cellColors[c % cellColors.size()]);
            painter.setPen(QPen(Qt::white, 1));
            painter.drawRect(QRectF(sx - 2.5, syC - 2.5, 5, 5));
        }

        // Current markers (Green for Charge, Red for Discharge)
        double syChg = currArea.bottom() - (closest->chargeCurrent / maxCurrent) * currArea.height();
        painter.setBrush(QColor(0, 230, 118));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawEllipse(QPointF(sx, syChg), 4, 4);

        double syDis = currArea.bottom() - (closest->dischargeCurrent / maxCurrent) * currArea.height();
        painter.setBrush(QColor(255, 82, 82));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawEllipse(QPointF(sx, syDis), 4, 4);

        // Tooltip card
        int cardW = 240;
        int cardH = 96 + (closest->cells.size() > 0 ? 18 : 0);
        double tx = mx + 14;
        double ty = my - cardH / 2.0;

        if (tx + cardW > voltArea.right()) tx = mx - cardW - 14;
        if (ty < voltArea.top()) ty = voltArea.top() + 4;
        if (ty + cardH > currArea.bottom()) ty = currArea.bottom() - cardH - 4;

        QRectF cardRect(tx, ty, cardW, cardH);
        painter.setBrush(QColor(10, 15, 22, 240));
        painter.setPen(QPen(QColor(0, 229, 255, 180), 1.5));
        painter.drawRoundedRect(cardRect, 4, 4);

        QFont tf("Consolas", 8, QFont::Bold);
        painter.setFont(tf);

        double offSec = closest->relTimeSec - tMax;
        QString timeHeader = QString("T%1s | %2")
            .arg(offSec, 0, 'f', 1)
            .arg(QDateTime::fromMSecsSinceEpoch(closest->timestampMs).toString("HH:mm:ss.zzz").left(11));

        painter.setPen(QColor(180, 210, 240));
        painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 6, cardRect.width() - 16, 14),
                         Qt::AlignLeft, timeHeader);

        painter.setPen(QColor(0, 229, 255));
        painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 22, cardRect.width() - 16, 14),
                         Qt::AlignLeft, QString("PACK VOLTAGE : %1 V").arg(closest->vbat, 0, 'f', 2));

        painter.setPen(QColor(0, 230, 118));
        painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 38, cardRect.width() - 16, 14),
                         Qt::AlignLeft, QString("CHARGING     : %1 A (GREEN)").arg(closest->chargeCurrent, 0, 'f', 2));

        painter.setPen(QColor(255, 82, 82));
        painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 54, cardRect.width() - 16, 14),
                         Qt::AlignLeft, QString("DISCHARGING  : %1 A (RED)").arg(closest->dischargeCurrent, 0, 'f', 2));

        painter.setPen(QColor(255, 235, 59));
        painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 70, cardRect.width() - 16, 14),
                         Qt::AlignLeft, QString("POWER DRAW   : %1 W").arg(closest->vbat * closest->dischargeCurrent, 0, 'f', 1));

        if (!closest->cells.isEmpty()) {
            QString cellStr = "CELLS: ";
            for (int c = 0; c < closest->cells.size(); ++c) {
                cellStr += QString("C%1:%2V ").arg(c + 1).arg(closest->cells[c], 0, 'f', 2);
            }
            painter.setPen(QColor(255, 215, 64));
            painter.drawText(QRectF(cardRect.left() + 8, cardRect.top() + 86, cardRect.width() - 16, 14),
                             Qt::AlignLeft, cellStr);
        }
    }

    painter.restore();
}

void battery_graph_widget::mouseMoveEvent(QMouseEvent *event)
{
    m_mousePos = event->position();
    m_mouseHover = true;
    update();
    QFrame::mouseMoveEvent(event);
}

void battery_graph_widget::leaveEvent(QEvent *event)
{
    m_mouseHover = false;
    update();
    QFrame::leaveEvent(event);
}

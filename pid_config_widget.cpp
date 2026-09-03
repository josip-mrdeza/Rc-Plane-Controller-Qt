#include "pid_config_widget.h"
#include "ui_pid_config_widget.h"
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QMessageBox>

pid_config_widget::pid_config_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::pid_config_widget)
{
    ui->setupUi(this);

    initializeActuatorDatabase();

    // Hook up Actuator selection
    connect(ui->actuatorList, &QListWidget::currentRowChanged, this, &pid_config_widget::onActuatorSelected);

    // Hook up Slider <-> SpinBox synchronization
    connect(ui->spinKp, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
        if (!m_updatingUi) {
            ui->sliderKp->blockSignals(true);
            ui->sliderKp->setValue(static_cast<int>(val * 100.0));
            ui->sliderKp->blockSignals(false);
            onGainSpinboxChanged();
        }
    });
    connect(ui->sliderKp, &QSlider::valueChanged, this, [this](int val) {
        if (!m_updatingUi) {
            ui->spinKp->blockSignals(true);
            ui->spinKp->setValue(val / 100.0);
            ui->spinKp->blockSignals(false);
            onGainSpinboxChanged();
        }
    });

    connect(ui->spinKi, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
        if (!m_updatingUi) {
            ui->sliderKi->blockSignals(true);
            ui->sliderKi->setValue(static_cast<int>(val * 100.0));
            ui->sliderKi->blockSignals(false);
            onGainSpinboxChanged();
        }
    });
    connect(ui->sliderKi, &QSlider::valueChanged, this, [this](int val) {
        if (!m_updatingUi) {
            ui->spinKi->blockSignals(true);
            ui->spinKi->setValue(val / 100.0);
            ui->spinKi->blockSignals(false);
            onGainSpinboxChanged();
        }
    });

    connect(ui->spinKd, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
        if (!m_updatingUi) {
            ui->sliderKd->blockSignals(true);
            ui->sliderKd->setValue(static_cast<int>(val * 200.0));
            ui->sliderKd->blockSignals(false);
            onGainSpinboxChanged();
        }
    });
    connect(ui->sliderKd, &QSlider::valueChanged, this, [this](int val) {
        if (!m_updatingUi) {
            ui->spinKd->blockSignals(true);
            ui->spinKd->setValue(val / 200.0);
            ui->spinKd->blockSignals(false);
            onGainSpinboxChanged();
        }
    });

    connect(ui->spinFf, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &pid_config_widget::onGainSpinboxChanged);
    connect(ui->spinImax, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &pid_config_widget::onGainSpinboxChanged);
    connect(ui->spinFilter, QOverload<int>::of(&QSpinBox::valueChanged), this, &pid_config_widget::onGainSpinboxChanged);

    // Graph signals
    connect(ui->graphWidget, &pid_graph_widget::pointSelected, this, &pid_config_widget::onPointSelected);
    connect(ui->graphWidget, &pid_graph_widget::pointsChanged, this, &pid_config_widget::onGraphPointsChanged);

    // Point editor spinboxes
    connect(ui->spinPointX, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &pid_config_widget::onPointEditorChanged);
    connect(ui->spinPointY, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &pid_config_widget::onPointEditorChanged);

    // Curve filter buttons
    connect(ui->btnCurveP, &QPushButton::clicked, this, &pid_config_widget::onCurvePillClicked);
    connect(ui->btnCurveI, &QPushButton::clicked, this, &pid_config_widget::onCurvePillClicked);
    connect(ui->btnCurveD, &QPushButton::clicked, this, &pid_config_widget::onCurvePillClicked);
    connect(ui->btnToggleSim, &QPushButton::toggled, ui->graphWidget, &pid_graph_widget::setSimResponseVisible);
    connect(ui->btnResetCurves, &QPushButton::clicked, ui->graphWidget, &pid_graph_widget::resetDefaultPoints);

    // Presets and actions
    connect(ui->applyPresetBtn, &QPushButton::clicked, this, [this]() {
        onPresetApplied(ui->presetCombo->currentIndex());
    });
    connect(ui->uploadBtn, &QPushButton::clicked, this, &pid_config_widget::onUploadClicked);
    connect(ui->fetchBtn, &QPushButton::clicked, this, &pid_config_widget::onFetchClicked);
    connect(ui->resetBtn, &QPushButton::clicked, this, &pid_config_widget::onResetClicked);
    connect(ui->saveFileBtn, &QPushButton::clicked, this, &pid_config_widget::onSaveProfileClicked);
    connect(ui->loadFileBtn, &QPushButton::clicked, this, &pid_config_widget::onLoadProfileClicked);

    // Select initial actuator
    if (!m_actuatorIds.isEmpty()) {
        ui->actuatorList->setCurrentRow(0);
    }
}

pid_config_widget::~pid_config_widget()
{
    delete ui;
}

void pid_config_widget::initializeActuatorDatabase()
{
    m_actuators.clear();
    m_actuatorIds.clear();
    ui->actuatorList->clear();

    auto addActuator = [this](const QString &id, const QString &name, const QString &cat,
                              const QString &desc, const QString &role,
                              double kp, double ki, double kd, double ff, int minP = 1000, int maxP = 2000, int neutralP = 1500) {
        ActuatorPidConfig cfg;
        cfg.id = id;
        cfg.name = name;
        cfg.category = cat;
        cfg.description = desc;
        cfg.role = role;
        cfg.kp = kp;
        cfg.ki = ki;
        cfg.kd = kd;
        cfg.ff = ff;
        cfg.minPwm = minP;
        cfg.maxPwm = maxP;
        cfg.neutralPwm = neutralP;

        // Default curves
        cfg.pPoints = {{0.0, 0.50}, {0.25, 0.90}, {0.50, 1.30}, {0.75, 1.70}, {1.0, 2.10}};
        cfg.iPoints = {{0.0, 0.20}, {0.30, 0.50}, {0.60, 0.90}, {1.0, 1.30}};
        cfg.dPoints = {{0.0, 0.05}, {0.25, 0.12}, {0.50, 0.22}, {0.80, 0.35}, {1.0, 0.50}};

        m_actuators.insert(id, cfg);
        m_actuatorIds.append(id);

        QListWidgetItem *item = new QListWidgetItem(name, ui->actuatorList);
        item->setData(Qt::UserRole, id);
    };

    // 1. VTOL MOTORS (3 Engines)
    addActuator("M1_WING_LEFT", "🚀 Left Wing Motor (M1)", "Motors",
                "Brushless ESC for left tilt-rotor. Counter-rotating propeller providing forward thrust and vertical lift.",
                "Left Wing Thrust & Liftoff", 1.40, 0.45, 0.08, 0.10);
    addActuator("M2_WING_RIGHT", "🚀 Right Wing Motor (M2)", "Motors",
                "Brushless ESC for right tilt-rotor. Propeller providing forward thrust and vertical lift.",
                "Right Wing Thrust & Liftoff", 1.40, 0.45, 0.08, 0.10);
    addActuator("M3_TAIL_LIFT", "🚀 Tail Lift Motor (M3)", "Motors",
                "Rear liftoff motor. Operates in hover and vertical transition for pitch balance and yaw vectoring.",
                "Tail Lift & Pitch Stability", 1.85, 0.60, 0.12, 0.00);

    // 2. MOTOR TILT AOA SERVOS (3 Servos)
    addActuator("SERVO_TILT_LEFT", "🔄 Left Wing Tilt Servo (AOA)", "Tilt Servos",
                "Precision digital servo controlling left wing engine nacelle angle of attack (0° cruise to 90° hover).",
                "Left Tilt / AOA Transition", 1.10, 0.30, 0.06, 0.15, 1000, 2000, 1500);
    addActuator("SERVO_TILT_RIGHT", "🔄 Right Wing Tilt Servo (AOA)", "Tilt Servos",
                "Precision digital servo controlling right wing engine nacelle angle of attack (0° cruise to 90° hover).",
                "Right Tilt / AOA Transition", 1.10, 0.30, 0.06, 0.15, 1000, 2000, 1500);
    addActuator("SERVO_TILT_TAIL", "🔄 Tail Motor Tilt Servo (AOA)", "Tilt Servos",
                "Vectoring servo adjusting tail lift motor thrust angle for hover yaw and pitch trim.",
                "Tail Vectoring / Pitch Trim", 1.30, 0.40, 0.09, 0.05, 1100, 1900, 1500);

    // 3. WING AERODYNAMIC SURFACES
    addActuator("SURF_AIL_LEFT", "🪽 Left Aileron / Elevon", "Wing Surfaces",
                "Primary wing roll surface. High dynamic response in transition and fixed-wing forward flight.",
                "Roll Control (Left Wing)", 0.95, 0.25, 0.04, 0.05, 1000, 2000, 1500);
    addActuator("SURF_AIL_RIGHT", "🪽 Right Aileron / Elevon", "Wing Surfaces",
                "Primary wing roll surface. High dynamic response in transition and fixed-wing forward flight.",
                "Roll Control (Right Wing)", 0.95, 0.25, 0.04, 0.05, 1000, 2000, 1500);
    addActuator("SURF_FLAPS", "🪽 Wing Flaps / Flaperons", "Wing Surfaces",
                "Inner wing trailing-edge high-lift flaps for slow-speed transitions and short-field stall prevention.",
                "Lift & Transition Flaps", 0.70, 0.15, 0.02, 0.00, 1000, 2000, 1000);

    // 4. V-TAIL MECHANICS
    addActuator("SURF_VTAIL_LEFT", "🕊️ V-Tail Left Ruddervator", "V-Tail",
                "Combined elevator and rudder control on left V-tail stabilizer fin (+45° dihedral).",
                "Pitch & Yaw Vector (Left Fin)", 1.25, 0.35, 0.07, 0.08, 1000, 2000, 1500);
    addActuator("SURF_VTAIL_RIGHT", "🕊️ V-Tail Right Ruddervator", "V-Tail",
                "Combined elevator and rudder control on right V-tail stabilizer fin (-45° dihedral).",
                "Pitch & Yaw Vector (Right Fin)", 1.25, 0.35, 0.07, 0.08, 1000, 2000, 1500);

    // 5. ATTITUDE & RATE FLIGHT LOOPS
    addActuator("LOOP_ROLL", "🧭 Roll Rate / Attitude PID", "Flight Loops",
                "Outer/inner attitude rate loop for aircraft roll stabilization across both hover and cruise.",
                "Roll Axis Controller", 1.20, 0.40, 0.08, 0.10);
    addActuator("LOOP_PITCH", "🧭 Pitch Rate / Attitude PID", "Flight Loops",
                "Attitude loop controlling differential tilt and tail motor lift in hover, and ruddervators in cruise.",
                "Pitch Axis Controller", 1.50, 0.55, 0.10, 0.12);
    addActuator("LOOP_YAW", "🧭 Yaw Rate / Heading PID", "Flight Loops",
                "Heading hold loop controlling differential wing rotor tilt in hover, and rudder mixer in cruise.",
                "Yaw & Heading Controller", 1.30, 0.35, 0.06, 0.05);
    addActuator("LOOP_ALT", "🧭 Altitude / Climb Rate PID", "Flight Loops",
                "Barometer/LiDAR vertical speed control loop adjusting collective motor thrust.",
                "Vertical Climb Controller", 1.70, 0.60, 0.14, 0.20);
    addActuator("LOOP_TRANSITION", "🧭 VTOL Transition Angle PID", "Flight Loops",
                "Nacelle tilt transition scheduler blending hover motor thrust into aerodynamic wing lift.",
                "AOA Transition Coordinator", 1.00, 0.20, 0.05, 0.30);
}

void pid_config_widget::onActuatorSelected(int index)
{
    if (index < 0 || index >= m_actuatorIds.size()) return;

    if (!m_currentActuatorId.isEmpty()) {
        saveCurrentUiToActuator();
    }

    m_currentActuatorId = m_actuatorIds[index];
    loadActuatorToUi(m_currentActuatorId);
}

void pid_config_widget::loadActuatorToUi(const QString &actuatorId)
{
    if (!m_actuators.contains(actuatorId)) return;
    const ActuatorPidConfig &cfg = m_actuators[actuatorId];

    m_updatingUi = true;

    // Numerical gains
    ui->spinKp->setValue(cfg.kp);
    ui->sliderKp->setValue(static_cast<int>(cfg.kp * 100.0));
    ui->spinKi->setValue(cfg.ki);
    ui->sliderKi->setValue(static_cast<int>(cfg.ki * 100.0));
    ui->spinKd->setValue(cfg.kd);
    ui->sliderKd->setValue(static_cast<int>(cfg.kd * 200.0));
    ui->spinFf->setValue(cfg.ff);
    ui->spinImax->setValue(cfg.imax);
    ui->spinFilter->setValue(static_cast<int>(cfg.dFilterHz));

    // Graph points
    ui->graphWidget->setPoints(PidCurveType::Proportional, cfg.pPoints);
    ui->graphWidget->setPoints(PidCurveType::Integral, cfg.iPoints);
    ui->graphWidget->setPoints(PidCurveType::Derivative, cfg.dPoints);
    ui->graphWidget->setBaseGains(cfg.kp, cfg.ki, cfg.kd);

    // Reset selected point inspector
    ui->selectedPointLabel->setText("CLICK POINT ON GRAPH TO EDIT");
    ui->spinPointX->setValue(0.0);
    ui->spinPointY->setValue(0.0);

    updateAirframeSchematic(cfg);

    m_updatingUi = false;
}

void pid_config_widget::saveCurrentUiToActuator()
{
    if (m_currentActuatorId.isEmpty() || !m_actuators.contains(m_currentActuatorId)) return;

    ActuatorPidConfig &cfg = m_actuators[m_currentActuatorId];
    cfg.kp = ui->spinKp->value();
    cfg.ki = ui->spinKi->value();
    cfg.kd = ui->spinKd->value();
    cfg.ff = ui->spinFf->value();
    cfg.imax = ui->spinImax->value();
    cfg.dFilterHz = ui->spinFilter->value();

    cfg.pPoints = ui->graphWidget->points(PidCurveType::Proportional);
    cfg.iPoints = ui->graphWidget->points(PidCurveType::Integral);
    cfg.dPoints = ui->graphWidget->points(PidCurveType::Derivative);
}

void pid_config_widget::updateAirframeSchematic(const ActuatorPidConfig &cfg)
{
    ui->actuatorRoleLabel->setText(QString("Role: %1").arg(cfg.role));
    ui->actuatorDescLabel->setText(cfg.description);
    ui->actuatorPwmLabel->setText(QString("PWM Limits: %1 µs - %2 µs (Neutral: %3 µs)")
                                      .arg(cfg.minPwm).arg(cfg.maxPwm).arg(cfg.neutralPwm));
}

void pid_config_widget::onGainSpinboxChanged()
{
    if (m_updatingUi) return;
    double kp = ui->spinKp->value();
    double ki = ui->spinKi->value();
    double kd = ui->spinKd->value();

    ui->graphWidget->setBaseGains(kp, ki, kd);
    saveCurrentUiToActuator();
}

void pid_config_widget::onPointSelected(PidCurveType type, int index, double x, double y)
{
    QString curveName;
    switch (type) {
    case PidCurveType::Proportional: curveName = "P (Proportional)"; break;
    case PidCurveType::Integral: curveName = "I (Integral)"; break;
    case PidCurveType::Derivative: curveName = "D (Derivative)"; break;
    }

    ui->selectedPointLabel->setText(QString("Point #%1 [%2]").arg(index + 1).arg(curveName));

    ui->spinPointX->blockSignals(true);
    ui->spinPointY->blockSignals(true);
    ui->spinPointX->setValue(x);
    ui->spinPointY->setValue(y);
    ui->spinPointX->blockSignals(false);
    ui->spinPointY->blockSignals(false);
}

void pid_config_widget::onGraphPointsChanged(PidCurveType type)
{
    Q_UNUSED(type);
    saveCurrentUiToActuator();
}

void pid_config_widget::onPointEditorChanged()
{
    double nx = ui->spinPointX->value();
    double ny = ui->spinPointY->value();
    ui->graphWidget->setSelectedPointX(nx);
    ui->graphWidget->setSelectedPointY(ny);
}

void pid_config_widget::onCurvePillClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    if (btn == ui->btnCurveP) {
        ui->graphWidget->setActiveCurve(PidCurveType::Proportional);
        ui->graphWidget->setCurveVisible(PidCurveType::Proportional, btn->isChecked());
    } else if (btn == ui->btnCurveI) {
        ui->graphWidget->setActiveCurve(PidCurveType::Integral);
        ui->graphWidget->setCurveVisible(PidCurveType::Integral, btn->isChecked());
    } else if (btn == ui->btnCurveD) {
        ui->graphWidget->setActiveCurve(PidCurveType::Derivative);
        ui->graphWidget->setCurveVisible(PidCurveType::Derivative, btn->isChecked());
    }
}

void pid_config_widget::onPresetApplied(int presetIndex)
{
    if (m_currentActuatorId.isEmpty() || !m_actuators.contains(m_currentActuatorId)) return;

    switch (presetIndex) {
    case 1: // VTOL Hover Stability
        ui->spinKp->setValue(1.60);
        ui->spinKi->setValue(0.55);
        ui->spinKd->setValue(0.11);
        ui->spinFf->setValue(0.05);
        emit statusMessageLogged(QString("[PID: PRESET] Applied 'VTOL Hover Stability' to %1").arg(m_currentActuatorId));
        break;
    case 2: // Transition Phase
        ui->spinKp->setValue(1.25);
        ui->spinKi->setValue(0.38);
        ui->spinKd->setValue(0.08);
        ui->spinFf->setValue(0.18);
        emit statusMessageLogged(QString("[PID: PRESET] Applied 'Transition Phase' to %1").arg(m_currentActuatorId));
        break;
    case 3: // High-Speed Fixed Wing Cruise
        ui->spinKp->setValue(0.90);
        ui->spinKi->setValue(0.20);
        ui->spinKd->setValue(0.04);
        ui->spinFf->setValue(0.10);
        emit statusMessageLogged(QString("[PID: PRESET] Applied 'High-Speed Cruise' to %1").arg(m_currentActuatorId));
        break;
    case 4: // Safe Default
        ui->spinKp->setValue(1.00);
        ui->spinKi->setValue(0.30);
        ui->spinKd->setValue(0.05);
        ui->spinFf->setValue(0.00);
        emit statusMessageLogged(QString("[PID: PRESET] Applied 'Safe Default Tuning' to %1").arg(m_currentActuatorId));
        break;
    default:
        return;
    }
}

void pid_config_widget::onUploadClicked()
{
    if (m_currentActuatorId.isEmpty() || !m_actuators.contains(m_currentActuatorId)) return;
    saveCurrentUiToActuator();

    const ActuatorPidConfig &cfg = m_actuators[m_currentActuatorId];
    emit uploadPidRequested(cfg.id, cfg.kp, cfg.ki, cfg.kd, cfg.ff);

    QString log = QString("[PID: UPLOAD] Transmitted PID configuration for %1: Kp=%.3f, Ki=%.3f, Kd=%.3f, FF=%.3f")
                      .arg(cfg.name).arg(cfg.kp).arg(cfg.ki).arg(cfg.kd).arg(cfg.ff);
    emit statusMessageLogged(log);
}

void pid_config_widget::onFetchClicked()
{
    if (m_currentActuatorId.isEmpty()) return;
    emit fetchPidRequested(m_currentActuatorId);
    emit statusMessageLogged(QString("[PID: FETCH] Querying active PID parameters from STM32 for %1...").arg(m_currentActuatorId));
}

void pid_config_widget::onResetClicked()
{
    initializeActuatorDatabase();
    if (!m_currentActuatorId.isEmpty()) {
        loadActuatorToUi(m_currentActuatorId);
    }
    emit statusMessageLogged("[PID: RESET] Reset all actuator configs to aircraft factory defaults");
}

void pid_config_widget::onSaveProfileClicked()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Export PID Tuning Profile", "", "JSON Files (*.json)");
    if (filePath.isEmpty()) return;

    saveCurrentUiToActuator();

    QJsonObject rootObj;
    rootObj["airframe"] = "VTOL_3_ENGINE_TILTROTOR_VTAIL";

    QJsonObject actuatorsObj;
    for (auto it = m_actuators.begin(); it != m_actuators.end(); ++it) {
        const ActuatorPidConfig &cfg = it.value();
        QJsonObject actObj;
        actObj["name"] = cfg.name;
        actObj["category"] = cfg.category;
        actObj["kp"] = cfg.kp;
        actObj["ki"] = cfg.ki;
        actObj["kd"] = cfg.kd;
        actObj["ff"] = cfg.ff;
        actObj["imax"] = cfg.imax;
        actObj["filter_hz"] = cfg.dFilterHz;

        QJsonArray pArr, iArr, dArr;
        for (const auto &pt : cfg.pPoints) { QJsonObject o; o["x"] = pt.x; o["y"] = pt.y; pArr.append(o); }
        for (const auto &pt : cfg.iPoints) { QJsonObject o; o["x"] = pt.x; o["y"] = pt.y; iArr.append(o); }
        for (const auto &pt : cfg.dPoints) { QJsonObject o; o["x"] = pt.x; o["y"] = pt.y; dArr.append(o); }

        actObj["p_curve"] = pArr;
        actObj["i_curve"] = iArr;
        actObj["d_curve"] = dArr;

        actuatorsObj[it.key()] = actObj;
    }
    rootObj["actuators"] = actuatorsObj;

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(rootObj).toJson(QJsonDocument::Indented));
        file.close();
        emit statusMessageLogged(QString("[PID: EXPORT] Saved configuration profile to: %1").arg(filePath));
    }
}

void pid_config_widget::onLoadProfileClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Import PID Tuning Profile", "", "JSON Files (*.json)");
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject root = doc.object();
    QJsonObject actuatorsObj = root["actuators"].toObject();

    for (auto it = actuatorsObj.begin(); it != actuatorsObj.end(); ++it) {
        QString actId = it.key();
        if (m_actuators.contains(actId)) {
            QJsonObject actObj = it.value().toObject();
            ActuatorPidConfig &cfg = m_actuators[actId];
            cfg.kp = actObj["kp"].toDouble(cfg.kp);
            cfg.ki = actObj["ki"].toDouble(cfg.ki);
            cfg.kd = actObj["kd"].toDouble(cfg.kd);
            cfg.ff = actObj["ff"].toDouble(cfg.ff);
            cfg.imax = actObj["imax"].toDouble(cfg.imax);
            cfg.dFilterHz = actObj["filter_hz"].toDouble(cfg.dFilterHz);

            auto loadCurve = [](const QJsonArray &arr) {
                QVector<PidPoint> pts;
                for (const auto &val : arr) {
                    QJsonObject o = val.toObject();
                    pts.append({o["x"].toDouble(), o["y"].toDouble()});
                }
                return pts;
            };

            if (actObj.contains("p_curve")) cfg.pPoints = loadCurve(actObj["p_curve"].toArray());
            if (actObj.contains("i_curve")) cfg.iPoints = loadCurve(actObj["i_curve"].toArray());
            if (actObj.contains("d_curve")) cfg.dPoints = loadCurve(actObj["d_curve"].toArray());
        }
    }

    if (!m_currentActuatorId.isEmpty()) {
        loadActuatorToUi(m_currentActuatorId);
    }
    emit statusMessageLogged(QString("[PID: IMPORT] Loaded configuration profile from: %1").arg(filePath));
}

const ActuatorPidConfig* pid_config_widget::currentConfig() const
{
    auto it = m_actuators.constFind(m_currentActuatorId);
    if (it != m_actuators.constEnd()) {
        return &it.value();
    }
    return nullptr;
}

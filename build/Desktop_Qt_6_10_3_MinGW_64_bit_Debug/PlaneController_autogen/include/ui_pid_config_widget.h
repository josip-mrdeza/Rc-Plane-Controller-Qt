/********************************************************************************
** Form generated from reading UI file 'pid_config_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PID_CONFIG_WIDGET_H
#define UI_PID_CONFIG_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include "pid_graph_widget.h"

QT_BEGIN_NAMESPACE

class Ui_pid_config_widget
{
public:
    QHBoxLayout *mainHLayout;
    QFrame *leftPanel;
    QVBoxLayout *leftVLayout;
    QLabel *hdrActuator;
    QListWidget *actuatorList;
    QGroupBox *schematicGroup;
    QVBoxLayout *schematicVLayout;
    QLabel *actuatorRoleLabel;
    QLabel *actuatorDescLabel;
    QLabel *actuatorPwmLabel;
    QGroupBox *presetGroup;
    QVBoxLayout *presetVLayout;
    QComboBox *presetCombo;
    QPushButton *applyPresetBtn;
    QSpacerItem *leftSpacer;
    QFrame *centerPanel;
    QVBoxLayout *centerVLayout;
    QFrame *curveBar;
    QHBoxLayout *curveHLayout;
    QPushButton *btnCurveP;
    QPushButton *btnCurveI;
    QPushButton *btnCurveD;
    QPushButton *btnToggleSim;
    QSpacerItem *curveSpacer;
    QPushButton *btnResetCurves;
    pid_graph_widget *graphWidget;
    QFrame *pointInspectorBar;
    QHBoxLayout *pointHLayout;
    QLabel *selectedPointLabel;
    QSpacerItem *pointSpacer;
    QLabel *lblPointX;
    QDoubleSpinBox *spinPointX;
    QLabel *lblPointY;
    QDoubleSpinBox *spinPointY;
    QFrame *rightPanel;
    QVBoxLayout *rightVLayout;
    QLabel *hdrGains;
    QGroupBox *gainsGroup;
    QGridLayout *gainsGridLayout;
    QLabel *lblKp;
    QDoubleSpinBox *spinKp;
    QSlider *sliderKp;
    QLabel *lblKi;
    QDoubleSpinBox *spinKi;
    QSlider *sliderKi;
    QLabel *lblKd;
    QDoubleSpinBox *spinKd;
    QSlider *sliderKd;
    QLabel *lblFf;
    QDoubleSpinBox *spinFf;
    QLabel *lblImax;
    QDoubleSpinBox *spinImax;
    QLabel *lblFilter;
    QSpinBox *spinFilter;
    QGroupBox *actionsGroup;
    QVBoxLayout *actionsVLayout;
    QPushButton *uploadBtn;
    QPushButton *fetchBtn;
    QPushButton *resetBtn;
    QPushButton *saveFileBtn;
    QPushButton *loadFileBtn;
    QSpacerItem *rightSpacer;

    void setupUi(QFrame *pid_config_widget)
    {
        if (pid_config_widget->objectName().isEmpty())
            pid_config_widget->setObjectName("pid_config_widget");
        pid_config_widget->resize(1085, 730);
        pid_config_widget->setStyleSheet(QString::fromUtf8("QFrame#pid_config_widget {\n"
"    background-color: #090c0f;\n"
"}\n"
"QLabel {\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    color: #b0c4de;\n"
"}\n"
"QListWidget {\n"
"    background-color: #0d1217;\n"
"    border: 1px solid #1f2d3d;\n"
"    border-radius: 4px;\n"
"    color: #cfd8dc;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    padding: 2px;\n"
"}\n"
"QListWidget::item {\n"
"    padding: 6px 8px;\n"
"    border-bottom: 1px solid #151d26;\n"
"    border-radius: 2px;\n"
"}\n"
"QListWidget::item:selected {\n"
"    background-color: #1a2a3a;\n"
"    color: #00ffaa;\n"
"    border-left: 3px solid #00e676;\n"
"}\n"
"QListWidget::item:hover:!selected {\n"
"    background-color: #141c26;\n"
"    color: #80d8ff;\n"
"}\n"
"QGroupBox {\n"
"    background-color: #0d1217;\n"
"    border: 1px solid #1f2d3d;\n"
"    border-radius: 4px;\n"
"    margin-top: 14px;\n"
"    padding-top: 10px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 10px;\n"
""
                        "    font-weight: bold;\n"
"    color: #00e5ff;\n"
"}\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top left;\n"
"    left: 8px;\n"
"    padding: 0 4px;\n"
"    background-color: #090c0f;\n"
"}\n"
"QDoubleSpinBox, QSpinBox {\n"
"    background-color: #141b24;\n"
"    border: 1px solid #283a4e;\n"
"    border-radius: 3px;\n"
"    color: #00ffcc;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 3px 6px;\n"
"}\n"
"QDoubleSpinBox:focus, QSpinBox:focus {\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QComboBox {\n"
"    background-color: #141b24;\n"
"    border: 1px solid #283a4e;\n"
"    border-radius: 3px;\n"
"    color: #cfd8dc;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    padding: 4px 8px;\n"
"}\n"
"QComboBox QAbstractItemView {\n"
"    background-color: #10161f;\n"
"    border: 1px solid #00e5ff;\n"
"    color: #cfd8dc;\n"
"    selection-background-color: #1c2b3d;\n"
"    select"
                        "ion-color: #00ffaa;\n"
"}\n"
"QPushButton {\n"
"    background-color: #141c26;\n"
"    border: 1px solid #27384a;\n"
"    border-radius: 3px;\n"
"    color: #cfd8dc;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 6px 10px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #1f2d3d;\n"
"    color: #00ffaa;\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0d1217;\n"
"}\n"
"QPushButton#uploadBtn {\n"
"    background-color: #143322;\n"
"    color: #69f0ae;\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QPushButton#uploadBtn:hover {\n"
"    background-color: #1e4d34;\n"
"    color: #ffffff;\n"
"}\n"
"QPushButton#fetchBtn {\n"
"    background-color: #132a3a;\n"
"    color: #80d8ff;\n"
"    border: 1px solid #00e5ff;\n"
"}\n"
"QPushButton#fetchBtn:hover {\n"
"    background-color: #1a3d54;\n"
"    color: #ffffff;\n"
"}\n"
"QSlider::groove:horizontal {\n"
"    border: 1px solid #1f2b38;\n"
"    height: 4px"
                        ";\n"
"    background: #111822;\n"
"    border-radius: 2px;\n"
"}\n"
"QSlider::sub-page:horizontal {\n"
"    background: #00e676;\n"
"    border-radius: 2px;\n"
"}\n"
"QSlider::handle:horizontal {\n"
"    background: #00ffaa;\n"
"    border: 1px solid #00e676;\n"
"    width: 12px;\n"
"    margin-top: -4px;\n"
"    margin-bottom: -4px;\n"
"    border-radius: 6px;\n"
"}\n"
""));
        mainHLayout = new QHBoxLayout(pid_config_widget);
        mainHLayout->setSpacing(8);
        mainHLayout->setObjectName("mainHLayout");
        mainHLayout->setContentsMargins(6, 6, 6, 6);
        leftPanel = new QFrame(pid_config_widget);
        leftPanel->setObjectName("leftPanel");
        leftPanel->setMinimumSize(QSize(270, 0));
        leftPanel->setMaximumSize(QSize(290, 16777215));
        leftVLayout = new QVBoxLayout(leftPanel);
        leftVLayout->setSpacing(6);
        leftVLayout->setObjectName("leftVLayout");
        leftVLayout->setContentsMargins(0, 0, 0, 0);
        hdrActuator = new QLabel(leftPanel);
        hdrActuator->setObjectName("hdrActuator");
        hdrActuator->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-weight: bold; font-size: 11px; padding: 4px; background-color: #0d1217; border: 1px solid #1f2d3d; border-radius: 3px;"));
        hdrActuator->setAlignment(Qt::AlignmentFlag::AlignCenter);

        leftVLayout->addWidget(hdrActuator);

        actuatorList = new QListWidget(leftPanel);
        actuatorList->setObjectName("actuatorList");
        actuatorList->setMinimumSize(QSize(0, 340));

        leftVLayout->addWidget(actuatorList);

        schematicGroup = new QGroupBox(leftPanel);
        schematicGroup->setObjectName("schematicGroup");
        schematicVLayout = new QVBoxLayout(schematicGroup);
        schematicVLayout->setSpacing(4);
        schematicVLayout->setObjectName("schematicVLayout");
        actuatorRoleLabel = new QLabel(schematicGroup);
        actuatorRoleLabel->setObjectName("actuatorRoleLabel");
        actuatorRoleLabel->setStyleSheet(QString::fromUtf8("color: #00ffaa; font-weight: bold;"));

        schematicVLayout->addWidget(actuatorRoleLabel);

        actuatorDescLabel = new QLabel(schematicGroup);
        actuatorDescLabel->setObjectName("actuatorDescLabel");
        actuatorDescLabel->setStyleSheet(QString::fromUtf8("color: #8899aa; font-size: 10px;"));
        actuatorDescLabel->setWordWrap(true);

        schematicVLayout->addWidget(actuatorDescLabel);

        actuatorPwmLabel = new QLabel(schematicGroup);
        actuatorPwmLabel->setObjectName("actuatorPwmLabel");
        actuatorPwmLabel->setStyleSheet(QString::fromUtf8("color: #ffb300; font-size: 10px;"));

        schematicVLayout->addWidget(actuatorPwmLabel);


        leftVLayout->addWidget(schematicGroup);

        presetGroup = new QGroupBox(leftPanel);
        presetGroup->setObjectName("presetGroup");
        presetVLayout = new QVBoxLayout(presetGroup);
        presetVLayout->setSpacing(4);
        presetVLayout->setObjectName("presetVLayout");
        presetCombo = new QComboBox(presetGroup);
        presetCombo->addItem(QString());
        presetCombo->addItem(QString());
        presetCombo->addItem(QString());
        presetCombo->addItem(QString());
        presetCombo->addItem(QString());
        presetCombo->setObjectName("presetCombo");

        presetVLayout->addWidget(presetCombo);

        applyPresetBtn = new QPushButton(presetGroup);
        applyPresetBtn->setObjectName("applyPresetBtn");

        presetVLayout->addWidget(applyPresetBtn);


        leftVLayout->addWidget(presetGroup);

        leftSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        leftVLayout->addItem(leftSpacer);


        mainHLayout->addWidget(leftPanel);

        centerPanel = new QFrame(pid_config_widget);
        centerPanel->setObjectName("centerPanel");
        centerVLayout = new QVBoxLayout(centerPanel);
        centerVLayout->setSpacing(6);
        centerVLayout->setObjectName("centerVLayout");
        centerVLayout->setContentsMargins(0, 0, 0, 0);
        curveBar = new QFrame(centerPanel);
        curveBar->setObjectName("curveBar");
        curveBar->setMinimumSize(QSize(0, 34));
        curveBar->setStyleSheet(QString::fromUtf8("QFrame#curveBar { background-color: #0d1217; border: 1px solid #1f2d3d; border-radius: 4px; }"));
        curveHLayout = new QHBoxLayout(curveBar);
        curveHLayout->setSpacing(6);
        curveHLayout->setObjectName("curveHLayout");
        curveHLayout->setContentsMargins(6, 3, 6, 3);
        btnCurveP = new QPushButton(curveBar);
        btnCurveP->setObjectName("btnCurveP");
        btnCurveP->setStyleSheet(QString::fromUtf8("color: #00e5ff; border: 1px solid #00e5ff; background-color: #102636;"));
        btnCurveP->setCheckable(true);
        btnCurveP->setChecked(true);

        curveHLayout->addWidget(btnCurveP);

        btnCurveI = new QPushButton(curveBar);
        btnCurveI->setObjectName("btnCurveI");
        btnCurveI->setStyleSheet(QString::fromUtf8("color: #ffb300; border: 1px solid #ffb300; background-color: #2b220d;"));
        btnCurveI->setCheckable(true);
        btnCurveI->setChecked(true);

        curveHLayout->addWidget(btnCurveI);

        btnCurveD = new QPushButton(curveBar);
        btnCurveD->setObjectName("btnCurveD");
        btnCurveD->setStyleSheet(QString::fromUtf8("color: #ff4081; border: 1px solid #ff4081; background-color: #2b101c;"));
        btnCurveD->setCheckable(true);
        btnCurveD->setChecked(true);

        curveHLayout->addWidget(btnCurveD);

        btnToggleSim = new QPushButton(curveBar);
        btnToggleSim->setObjectName("btnToggleSim");
        btnToggleSim->setStyleSheet(QString::fromUtf8("color: #69f0ae; border: 1px solid #00e676; background-color: #102b1c;"));
        btnToggleSim->setCheckable(true);
        btnToggleSim->setChecked(true);

        curveHLayout->addWidget(btnToggleSim);

        curveSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        curveHLayout->addItem(curveSpacer);

        btnResetCurves = new QPushButton(curveBar);
        btnResetCurves->setObjectName("btnResetCurves");

        curveHLayout->addWidget(btnResetCurves);


        centerVLayout->addWidget(curveBar);

        graphWidget = new pid_graph_widget(centerPanel);
        graphWidget->setObjectName("graphWidget");
        graphWidget->setMinimumSize(QSize(480, 500));

        centerVLayout->addWidget(graphWidget);

        pointInspectorBar = new QFrame(centerPanel);
        pointInspectorBar->setObjectName("pointInspectorBar");
        pointInspectorBar->setMinimumSize(QSize(0, 42));
        pointInspectorBar->setStyleSheet(QString::fromUtf8("QFrame#pointInspectorBar { background-color: #0d1217; border: 1px solid #1f2d3d; border-radius: 4px; }"));
        pointHLayout = new QHBoxLayout(pointInspectorBar);
        pointHLayout->setSpacing(8);
        pointHLayout->setObjectName("pointHLayout");
        pointHLayout->setContentsMargins(8, 4, 8, 4);
        selectedPointLabel = new QLabel(pointInspectorBar);
        selectedPointLabel->setObjectName("selectedPointLabel");
        selectedPointLabel->setStyleSheet(QString::fromUtf8("color: #00ffaa; font-weight: bold;"));

        pointHLayout->addWidget(selectedPointLabel);

        pointSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        pointHLayout->addItem(pointSpacer);

        lblPointX = new QLabel(pointInspectorBar);
        lblPointX->setObjectName("lblPointX");

        pointHLayout->addWidget(lblPointX);

        spinPointX = new QDoubleSpinBox(pointInspectorBar);
        spinPointX->setObjectName("spinPointX");
        spinPointX->setSingleStep(0.050000000000000);
        spinPointX->setMaximum(1.000000000000000);

        pointHLayout->addWidget(spinPointX);

        lblPointY = new QLabel(pointInspectorBar);
        lblPointY->setObjectName("lblPointY");

        pointHLayout->addWidget(lblPointY);

        spinPointY = new QDoubleSpinBox(pointInspectorBar);
        spinPointY->setObjectName("spinPointY");
        spinPointY->setSingleStep(0.050000000000000);
        spinPointY->setMaximum(2.500000000000000);

        pointHLayout->addWidget(spinPointY);


        centerVLayout->addWidget(pointInspectorBar);


        mainHLayout->addWidget(centerPanel);

        rightPanel = new QFrame(pid_config_widget);
        rightPanel->setObjectName("rightPanel");
        rightPanel->setMinimumSize(QSize(260, 0));
        rightPanel->setMaximumSize(QSize(280, 16777215));
        rightVLayout = new QVBoxLayout(rightPanel);
        rightVLayout->setSpacing(6);
        rightVLayout->setObjectName("rightVLayout");
        rightVLayout->setContentsMargins(0, 0, 0, 0);
        hdrGains = new QLabel(rightPanel);
        hdrGains->setObjectName("hdrGains");
        hdrGains->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-weight: bold; font-size: 11px; padding: 4px; background-color: #0d1217; border: 1px solid #1f2d3d; border-radius: 3px;"));
        hdrGains->setAlignment(Qt::AlignmentFlag::AlignCenter);

        rightVLayout->addWidget(hdrGains);

        gainsGroup = new QGroupBox(rightPanel);
        gainsGroup->setObjectName("gainsGroup");
        gainsGridLayout = new QGridLayout(gainsGroup);
        gainsGridLayout->setSpacing(6);
        gainsGridLayout->setObjectName("gainsGridLayout");
        lblKp = new QLabel(gainsGroup);
        lblKp->setObjectName("lblKp");
        lblKp->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-weight: bold;"));

        gainsGridLayout->addWidget(lblKp, 0, 0, 1, 1);

        spinKp = new QDoubleSpinBox(gainsGroup);
        spinKp->setObjectName("spinKp");
        spinKp->setDecimals(3);
        spinKp->setMaximum(10.000000000000000);
        spinKp->setSingleStep(0.050000000000000);
        spinKp->setValue(1.200000000000000);

        gainsGridLayout->addWidget(spinKp, 0, 1, 1, 1);

        sliderKp = new QSlider(gainsGroup);
        sliderKp->setObjectName("sliderKp");
        sliderKp->setMaximum(1000);
        sliderKp->setValue(120);
        sliderKp->setOrientation(Qt::Orientation::Horizontal);

        gainsGridLayout->addWidget(sliderKp, 1, 0, 1, 2);

        lblKi = new QLabel(gainsGroup);
        lblKi->setObjectName("lblKi");
        lblKi->setStyleSheet(QString::fromUtf8("color: #ffb300; font-weight: bold;"));

        gainsGridLayout->addWidget(lblKi, 2, 0, 1, 1);

        spinKi = new QDoubleSpinBox(gainsGroup);
        spinKi->setObjectName("spinKi");
        spinKi->setDecimals(3);
        spinKi->setMaximum(5.000000000000000);
        spinKi->setSingleStep(0.020000000000000);
        spinKi->setValue(0.400000000000000);

        gainsGridLayout->addWidget(spinKi, 2, 1, 1, 1);

        sliderKi = new QSlider(gainsGroup);
        sliderKi->setObjectName("sliderKi");
        sliderKi->setMaximum(500);
        sliderKi->setValue(40);
        sliderKi->setOrientation(Qt::Orientation::Horizontal);

        gainsGridLayout->addWidget(sliderKi, 3, 0, 1, 2);

        lblKd = new QLabel(gainsGroup);
        lblKd->setObjectName("lblKd");
        lblKd->setStyleSheet(QString::fromUtf8("color: #ff4081; font-weight: bold;"));

        gainsGridLayout->addWidget(lblKd, 4, 0, 1, 1);

        spinKd = new QDoubleSpinBox(gainsGroup);
        spinKd->setObjectName("spinKd");
        spinKd->setDecimals(3);
        spinKd->setMaximum(2.000000000000000);
        spinKd->setSingleStep(0.005000000000000);
        spinKd->setValue(0.080000000000000);

        gainsGridLayout->addWidget(spinKd, 4, 1, 1, 1);

        sliderKd = new QSlider(gainsGroup);
        sliderKd->setObjectName("sliderKd");
        sliderKd->setMaximum(200);
        sliderKd->setValue(16);
        sliderKd->setOrientation(Qt::Orientation::Horizontal);

        gainsGridLayout->addWidget(sliderKd, 5, 0, 1, 2);

        lblFf = new QLabel(gainsGroup);
        lblFf->setObjectName("lblFf");

        gainsGridLayout->addWidget(lblFf, 6, 0, 1, 1);

        spinFf = new QDoubleSpinBox(gainsGroup);
        spinFf->setObjectName("spinFf");
        spinFf->setDecimals(3);
        spinFf->setMaximum(2.000000000000000);
        spinFf->setSingleStep(0.020000000000000);
        spinFf->setValue(0.050000000000000);

        gainsGridLayout->addWidget(spinFf, 6, 1, 1, 1);

        lblImax = new QLabel(gainsGroup);
        lblImax->setObjectName("lblImax");

        gainsGridLayout->addWidget(lblImax, 7, 0, 1, 1);

        spinImax = new QDoubleSpinBox(gainsGroup);
        spinImax->setObjectName("spinImax");
        spinImax->setMaximum(100.000000000000000);
        spinImax->setValue(50.000000000000000);

        gainsGridLayout->addWidget(spinImax, 7, 1, 1, 1);

        lblFilter = new QLabel(gainsGroup);
        lblFilter->setObjectName("lblFilter");

        gainsGridLayout->addWidget(lblFilter, 8, 0, 1, 1);

        spinFilter = new QSpinBox(gainsGroup);
        spinFilter->setObjectName("spinFilter");
        spinFilter->setMinimum(5);
        spinFilter->setMaximum(150);
        spinFilter->setValue(40);

        gainsGridLayout->addWidget(spinFilter, 8, 1, 1, 1);


        rightVLayout->addWidget(gainsGroup);

        actionsGroup = new QGroupBox(rightPanel);
        actionsGroup->setObjectName("actionsGroup");
        actionsVLayout = new QVBoxLayout(actionsGroup);
        actionsVLayout->setSpacing(6);
        actionsVLayout->setObjectName("actionsVLayout");
        uploadBtn = new QPushButton(actionsGroup);
        uploadBtn->setObjectName("uploadBtn");
        uploadBtn->setMinimumSize(QSize(0, 32));

        actionsVLayout->addWidget(uploadBtn);

        fetchBtn = new QPushButton(actionsGroup);
        fetchBtn->setObjectName("fetchBtn");
        fetchBtn->setMinimumSize(QSize(0, 30));

        actionsVLayout->addWidget(fetchBtn);

        resetBtn = new QPushButton(actionsGroup);
        resetBtn->setObjectName("resetBtn");

        actionsVLayout->addWidget(resetBtn);

        saveFileBtn = new QPushButton(actionsGroup);
        saveFileBtn->setObjectName("saveFileBtn");

        actionsVLayout->addWidget(saveFileBtn);

        loadFileBtn = new QPushButton(actionsGroup);
        loadFileBtn->setObjectName("loadFileBtn");

        actionsVLayout->addWidget(loadFileBtn);


        rightVLayout->addWidget(actionsGroup);

        rightSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        rightVLayout->addItem(rightSpacer);


        mainHLayout->addWidget(rightPanel);


        retranslateUi(pid_config_widget);

        QMetaObject::connectSlotsByName(pid_config_widget);
    } // setupUi

    void retranslateUi(QFrame *pid_config_widget)
    {
        hdrActuator->setText(QCoreApplication::translate("pid_config_widget", "// VTOL ACTUATORS & FLIGHT LOOPS //", nullptr));
        schematicGroup->setTitle(QCoreApplication::translate("pid_config_widget", "AIRFRAME MAPPING", nullptr));
        actuatorRoleLabel->setText(QCoreApplication::translate("pid_config_widget", "Role: Left Wing Thrust & Lift", nullptr));
        actuatorDescLabel->setText(QCoreApplication::translate("pid_config_widget", "ESC M1: Counter-rotating brushless motor mounted on left wing tilt mechanism.", nullptr));
        actuatorPwmLabel->setText(QCoreApplication::translate("pid_config_widget", "PWM Output: 1000 \302\265s - 2000 \302\265s (Trim: 1500)", nullptr));
        presetGroup->setTitle(QCoreApplication::translate("pid_config_widget", "FLIGHT MODE PRESETS", nullptr));
        presetCombo->setItemText(0, QCoreApplication::translate("pid_config_widget", "-- Select Flight Preset --", nullptr));
        presetCombo->setItemText(1, QCoreApplication::translate("pid_config_widget", "VTOL Hover Stability", nullptr));
        presetCombo->setItemText(2, QCoreApplication::translate("pid_config_widget", "Transition Phase (AOA Blended)", nullptr));
        presetCombo->setItemText(3, QCoreApplication::translate("pid_config_widget", "High-Speed Fixed Wing Cruise", nullptr));
        presetCombo->setItemText(4, QCoreApplication::translate("pid_config_widget", "Safe Default Tuning", nullptr));

        applyPresetBtn->setText(QCoreApplication::translate("pid_config_widget", "\342\232\241 APPLY PRESET TO ACTUATOR", nullptr));
        btnCurveP->setText(QCoreApplication::translate("pid_config_widget", "\342\227\217 P (PROPORTIONAL)", nullptr));
        btnCurveI->setText(QCoreApplication::translate("pid_config_widget", "\342\226\240 I (INTEGRAL)", nullptr));
        btnCurveD->setText(QCoreApplication::translate("pid_config_widget", "\342\227\206 D (DERIVATIVE)", nullptr));
        btnToggleSim->setText(QCoreApplication::translate("pid_config_widget", "--- STEP SIM", nullptr));
        btnResetCurves->setText(QCoreApplication::translate("pid_config_widget", "\342\244\272 RESET CURVES", nullptr));
        selectedPointLabel->setText(QCoreApplication::translate("pid_config_widget", "SELECT POINT ON GRAPH (DRAG / DBL-CLICK TO ADD)", nullptr));
        lblPointX->setText(QCoreApplication::translate("pid_config_widget", "Error (X):", nullptr));
        lblPointY->setText(QCoreApplication::translate("pid_config_widget", "Weight (Y):", nullptr));
        hdrGains->setText(QCoreApplication::translate("pid_config_widget", "// BASE GAINS & TUNING //", nullptr));
        gainsGroup->setTitle(QCoreApplication::translate("pid_config_widget", "CLOSED-LOOP GAINS", nullptr));
        lblKp->setText(QCoreApplication::translate("pid_config_widget", "Kp (Prop):", nullptr));
        lblKi->setText(QCoreApplication::translate("pid_config_widget", "Ki (Integ):", nullptr));
        lblKd->setText(QCoreApplication::translate("pid_config_widget", "Kd (Deriv):", nullptr));
        lblFf->setText(QCoreApplication::translate("pid_config_widget", "Feedforward:", nullptr));
        lblImax->setText(QCoreApplication::translate("pid_config_widget", "I-Max Limit (%):", nullptr));
        lblFilter->setText(QCoreApplication::translate("pid_config_widget", "D-Filter (Hz):", nullptr));
        actionsGroup->setTitle(QCoreApplication::translate("pid_config_widget", "TELEMETRY & SYNC", nullptr));
        uploadBtn->setText(QCoreApplication::translate("pid_config_widget", "\342\254\206 UPLOAD PID TO MCU", nullptr));
        fetchBtn->setText(QCoreApplication::translate("pid_config_widget", "\342\254\207 FETCH FROM MCU", nullptr));
        resetBtn->setText(QCoreApplication::translate("pid_config_widget", "\342\244\272 RESET ACTUATOR DEFAULTS", nullptr));
        saveFileBtn->setText(QCoreApplication::translate("pid_config_widget", "\360\237\222\276 EXPORT PROFILES (JSON)", nullptr));
        loadFileBtn->setText(QCoreApplication::translate("pid_config_widget", "\360\237\223\202 IMPORT PROFILES (JSON)", nullptr));
        (void)pid_config_widget;
    } // retranslateUi

};

namespace Ui {
    class pid_config_widget: public Ui_pid_config_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PID_CONFIG_WIDGET_H

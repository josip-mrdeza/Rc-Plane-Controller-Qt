/********************************************************************************
** Form generated from reading UI file 'battery_graph_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BATTERY_GRAPH_WIDGET_H
#define UI_BATTERY_GRAPH_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_battery_graph_widget
{
public:
    QVBoxLayout *mainVLayout;
    QFrame *hudCardsFrame;
    QHBoxLayout *hudCardsLayout;
    QFrame *card_vbat;
    QVBoxLayout *vLayout1;
    QLabel *lblTitleVbat;
    QLabel *valVbat;
    QLabel *subVbat;
    QFrame *card_current;
    QVBoxLayout *vLayout2;
    QLabel *lblTitleCurrent;
    QLabel *valCurrent;
    QLabel *subCurrent;
    QFrame *card_power;
    QVBoxLayout *vLayout3;
    QLabel *lblTitlePower;
    QLabel *valPower;
    QLabel *subPower;
    QFrame *card_delta;
    QVBoxLayout *vLayout4;
    QLabel *lblTitleDelta;
    QLabel *valDelta;
    QLabel *subDelta;
    QFrame *card_capacity;
    QVBoxLayout *vLayout5;
    QLabel *lblTitleCap;
    QLabel *valSoc;
    QLabel *subSoc;
    QFrame *toolBarFrame;
    QHBoxLayout *toolBarLayout;
    QLabel *lblWindow;
    QComboBox *comboTimeWindow;
    QPushButton *btnToggleVbat;
    QPushButton *btnToggleCharge;
    QPushButton *btnToggleDischarge;
    QPushButton *btnToggleCells;
    QSpacerItem *toolSpacer;
    QPushButton *btnClear;
    QFrame *graphPlaceholder;
    QScrollArea *cellScrollArea;
    QWidget *cellScrollWidget;
    QGridLayout *cellGridLayout;

    void setupUi(QFrame *battery_graph_widget)
    {
        if (battery_graph_widget->objectName().isEmpty())
            battery_graph_widget->setObjectName("battery_graph_widget");
        battery_graph_widget->resize(1085, 730);
        battery_graph_widget->setStyleSheet(QString::fromUtf8("QFrame#battery_graph_widget {\n"
"    background-color: #090c0f;\n"
"}\n"
"QLabel {\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    color: #b0c4de;\n"
"}\n"
"QFrame.metricCard {\n"
"    background-color: #0d131a;\n"
"    border: 1px solid #1c2a38;\n"
"    border-radius: 4px;\n"
"    padding: 2px;\n"
"}\n"
"QFrame.metricCard:hover {\n"
"    border: 1px solid #00e5ff;\n"
"}\n"
"QPushButton {\n"
"    background-color: #141c26;\n"
"    border: 1px solid #27384a;\n"
"    border-radius: 3px;\n"
"    color: #cfd8dc;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 5px 10px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #1f2d3d;\n"
"    color: #00ffaa;\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0d1217;\n"
"}\n"
"QComboBox {\n"
"    background-color: #141b24;\n"
"    border: 1px solid #283a4e;\n"
"    border-radius: 3px;\n"
"    color: #00ffcc;\n"
"    font-family: 'C"
                        "onsolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 4px 8px;\n"
"}\n"
"QProgressBar {\n"
"    background-color: #10151c;\n"
"    border: 1px solid #1e2936;\n"
"    border-radius: 3px;\n"
"    text-align: center;\n"
"    color: #ffffff;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 10px;\n"
"    font-weight: bold;\n"
"}\n"
"QProgressBar::chunk {\n"
"    background-color: #00e676;\n"
"    border-radius: 2px;\n"
"}\n"
""));
        mainVLayout = new QVBoxLayout(battery_graph_widget);
        mainVLayout->setSpacing(6);
        mainVLayout->setObjectName("mainVLayout");
        mainVLayout->setContentsMargins(8, 6, 8, 6);
        hudCardsFrame = new QFrame(battery_graph_widget);
        hudCardsFrame->setObjectName("hudCardsFrame");
        hudCardsFrame->setMinimumSize(QSize(0, 58));
        hudCardsFrame->setMaximumSize(QSize(16777215, 58));
        hudCardsLayout = new QHBoxLayout(hudCardsFrame);
        hudCardsLayout->setSpacing(8);
        hudCardsLayout->setObjectName("hudCardsLayout");
        hudCardsLayout->setContentsMargins(0, 0, 0, 0);
        card_vbat = new QFrame(hudCardsFrame);
        card_vbat->setObjectName("card_vbat");
        vLayout1 = new QVBoxLayout(card_vbat);
        vLayout1->setSpacing(1);
        vLayout1->setObjectName("vLayout1");
        vLayout1->setContentsMargins(8, 4, 8, 4);
        lblTitleVbat = new QLabel(card_vbat);
        lblTitleVbat->setObjectName("lblTitleVbat");
        lblTitleVbat->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-size: 9px; font-weight: bold;"));

        vLayout1->addWidget(lblTitleVbat);

        valVbat = new QLabel(card_vbat);
        valVbat->setObjectName("valVbat");
        valVbat->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-size: 16px; font-weight: bold;"));

        vLayout1->addWidget(valVbat);

        subVbat = new QLabel(card_vbat);
        subVbat->setObjectName("subVbat");
        subVbat->setStyleSheet(QString::fromUtf8("color: #78909c; font-size: 9px;"));

        vLayout1->addWidget(subVbat);


        hudCardsLayout->addWidget(card_vbat);

        card_current = new QFrame(hudCardsFrame);
        card_current->setObjectName("card_current");
        vLayout2 = new QVBoxLayout(card_current);
        vLayout2->setSpacing(1);
        vLayout2->setObjectName("vLayout2");
        vLayout2->setContentsMargins(8, 4, 8, 4);
        lblTitleCurrent = new QLabel(card_current);
        lblTitleCurrent->setObjectName("lblTitleCurrent");
        lblTitleCurrent->setStyleSheet(QString::fromUtf8("color: #00e676; font-size: 9px; font-weight: bold;"));

        vLayout2->addWidget(lblTitleCurrent);

        valCurrent = new QLabel(card_current);
        valCurrent->setObjectName("valCurrent");
        valCurrent->setStyleSheet(QString::fromUtf8("color: #ffffff; font-size: 15px; font-weight: bold;"));

        vLayout2->addWidget(valCurrent);

        subCurrent = new QLabel(card_current);
        subCurrent->setObjectName("subCurrent");
        subCurrent->setStyleSheet(QString::fromUtf8("color: #78909c; font-size: 9px;"));

        vLayout2->addWidget(subCurrent);


        hudCardsLayout->addWidget(card_current);

        card_power = new QFrame(hudCardsFrame);
        card_power->setObjectName("card_power");
        vLayout3 = new QVBoxLayout(card_power);
        vLayout3->setSpacing(1);
        vLayout3->setObjectName("vLayout3");
        vLayout3->setContentsMargins(8, 4, 8, 4);
        lblTitlePower = new QLabel(card_power);
        lblTitlePower->setObjectName("lblTitlePower");
        lblTitlePower->setStyleSheet(QString::fromUtf8("color: #00ffaa; font-size: 9px; font-weight: bold;"));

        vLayout3->addWidget(lblTitlePower);

        valPower = new QLabel(card_power);
        valPower->setObjectName("valPower");
        valPower->setStyleSheet(QString::fromUtf8("color: #00ffaa; font-size: 16px; font-weight: bold;"));

        vLayout3->addWidget(valPower);

        subPower = new QLabel(card_power);
        subPower->setObjectName("subPower");
        subPower->setStyleSheet(QString::fromUtf8("color: #78909c; font-size: 9px;"));

        vLayout3->addWidget(subPower);


        hudCardsLayout->addWidget(card_power);

        card_delta = new QFrame(hudCardsFrame);
        card_delta->setObjectName("card_delta");
        vLayout4 = new QVBoxLayout(card_delta);
        vLayout4->setSpacing(1);
        vLayout4->setObjectName("vLayout4");
        vLayout4->setContentsMargins(8, 4, 8, 4);
        lblTitleDelta = new QLabel(card_delta);
        lblTitleDelta->setObjectName("lblTitleDelta");
        lblTitleDelta->setStyleSheet(QString::fromUtf8("color: #ffeb3b; font-size: 9px; font-weight: bold;"));

        vLayout4->addWidget(lblTitleDelta);

        valDelta = new QLabel(card_delta);
        valDelta->setObjectName("valDelta");
        valDelta->setStyleSheet(QString::fromUtf8("color: #ffeb3b; font-size: 16px; font-weight: bold;"));

        vLayout4->addWidget(valDelta);

        subDelta = new QLabel(card_delta);
        subDelta->setObjectName("subDelta");
        subDelta->setStyleSheet(QString::fromUtf8("color: #78909c; font-size: 9px;"));

        vLayout4->addWidget(subDelta);


        hudCardsLayout->addWidget(card_delta);

        card_capacity = new QFrame(hudCardsFrame);
        card_capacity->setObjectName("card_capacity");
        vLayout5 = new QVBoxLayout(card_capacity);
        vLayout5->setSpacing(1);
        vLayout5->setObjectName("vLayout5");
        vLayout5->setContentsMargins(8, 4, 8, 4);
        lblTitleCap = new QLabel(card_capacity);
        lblTitleCap->setObjectName("lblTitleCap");
        lblTitleCap->setStyleSheet(QString::fromUtf8("color: #b388ff; font-size: 9px; font-weight: bold;"));

        vLayout5->addWidget(lblTitleCap);

        valSoc = new QLabel(card_capacity);
        valSoc->setObjectName("valSoc");
        valSoc->setStyleSheet(QString::fromUtf8("color: #b388ff; font-size: 16px; font-weight: bold;"));

        vLayout5->addWidget(valSoc);

        subSoc = new QLabel(card_capacity);
        subSoc->setObjectName("subSoc");
        subSoc->setStyleSheet(QString::fromUtf8("color: #78909c; font-size: 9px;"));

        vLayout5->addWidget(subSoc);


        hudCardsLayout->addWidget(card_capacity);


        mainVLayout->addWidget(hudCardsFrame);

        toolBarFrame = new QFrame(battery_graph_widget);
        toolBarFrame->setObjectName("toolBarFrame");
        toolBarFrame->setMinimumSize(QSize(0, 34));
        toolBarFrame->setStyleSheet(QString::fromUtf8("QFrame#toolBarFrame { background-color: #0d1217; border: 1px solid #1f2d3d; border-radius: 4px; }"));
        toolBarLayout = new QHBoxLayout(toolBarFrame);
        toolBarLayout->setSpacing(6);
        toolBarLayout->setObjectName("toolBarLayout");
        toolBarLayout->setContentsMargins(6, 3, 6, 3);
        lblWindow = new QLabel(toolBarFrame);
        lblWindow->setObjectName("lblWindow");

        toolBarLayout->addWidget(lblWindow);

        comboTimeWindow = new QComboBox(toolBarFrame);
        comboTimeWindow->addItem(QString());
        comboTimeWindow->addItem(QString());
        comboTimeWindow->addItem(QString());
        comboTimeWindow->addItem(QString());
        comboTimeWindow->addItem(QString());
        comboTimeWindow->setObjectName("comboTimeWindow");

        toolBarLayout->addWidget(comboTimeWindow);

        btnToggleVbat = new QPushButton(toolBarFrame);
        btnToggleVbat->setObjectName("btnToggleVbat");
        btnToggleVbat->setStyleSheet(QString::fromUtf8("color: #00e5ff; border: 1px solid #00e5ff; background-color: #102636;"));
        btnToggleVbat->setCheckable(true);
        btnToggleVbat->setChecked(true);

        toolBarLayout->addWidget(btnToggleVbat);

        btnToggleCharge = new QPushButton(toolBarFrame);
        btnToggleCharge->setObjectName("btnToggleCharge");
        btnToggleCharge->setStyleSheet(QString::fromUtf8("color: #00e676; border: 1px solid #00e676; background-color: #0e291b;"));
        btnToggleCharge->setCheckable(true);
        btnToggleCharge->setChecked(true);

        toolBarLayout->addWidget(btnToggleCharge);

        btnToggleDischarge = new QPushButton(toolBarFrame);
        btnToggleDischarge->setObjectName("btnToggleDischarge");
        btnToggleDischarge->setStyleSheet(QString::fromUtf8("color: #ff5252; border: 1px solid #ff5252; background-color: #2b1111;"));
        btnToggleDischarge->setCheckable(true);
        btnToggleDischarge->setChecked(true);

        toolBarLayout->addWidget(btnToggleDischarge);

        btnToggleCells = new QPushButton(toolBarFrame);
        btnToggleCells->setObjectName("btnToggleCells");
        btnToggleCells->setStyleSheet(QString::fromUtf8("color: #ffd740; border: 1px solid #ffd740; background-color: #262011;"));
        btnToggleCells->setCheckable(true);
        btnToggleCells->setChecked(true);

        toolBarLayout->addWidget(btnToggleCells);

        toolSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        toolBarLayout->addItem(toolSpacer);

        btnClear = new QPushButton(toolBarFrame);
        btnClear->setObjectName("btnClear");

        toolBarLayout->addWidget(btnClear);


        mainVLayout->addWidget(toolBarFrame);

        graphPlaceholder = new QFrame(battery_graph_widget);
        graphPlaceholder->setObjectName("graphPlaceholder");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(1);
        sizePolicy.setHeightForWidth(graphPlaceholder->sizePolicy().hasHeightForWidth());
        graphPlaceholder->setSizePolicy(sizePolicy);
        graphPlaceholder->setMinimumSize(QSize(0, 450));

        mainVLayout->addWidget(graphPlaceholder);

        cellScrollArea = new QScrollArea(battery_graph_widget);
        cellScrollArea->setObjectName("cellScrollArea");
        cellScrollArea->setMinimumSize(QSize(0, 75));
        cellScrollArea->setMaximumSize(QSize(16777215, 125));
        cellScrollArea->setWidgetResizable(true);
        cellScrollArea->setFrameShape(QFrame::Shape::NoFrame);
        cellScrollArea->setStyleSheet(QString::fromUtf8("QScrollArea#cellScrollArea {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"QScrollBar:vertical {\n"
"    background: #0d1217;\n"
"    width: 6px;\n"
"    border-radius: 3px;\n"
"}\n"
"QScrollBar::handle:vertical {\n"
"    background: #233446;\n"
"    min-height: 15px;\n"
"    border-radius: 3px;\n"
"}\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #00e5ff;\n"
"}\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    height: 0px;\n"
"}\n"
""));
        cellScrollWidget = new QWidget();
        cellScrollWidget->setObjectName("cellScrollWidget");
        cellScrollWidget->setGeometry(QRect(0, 0, 1069, 75));
        cellScrollWidget->setStyleSheet(QString::fromUtf8("background: transparent;"));
        cellGridLayout = new QGridLayout(cellScrollWidget);
        cellGridLayout->setSpacing(6);
        cellGridLayout->setObjectName("cellGridLayout");
        cellGridLayout->setContentsMargins(0, 0, 0, 0);
        cellScrollArea->setWidget(cellScrollWidget);

        mainVLayout->addWidget(cellScrollArea);


        retranslateUi(battery_graph_widget);

        QMetaObject::connectSlotsByName(battery_graph_widget);
    } // setupUi

    void retranslateUi(QFrame *battery_graph_widget)
    {
        card_vbat->setProperty("class", QVariant(QCoreApplication::translate("battery_graph_widget", "metricCard", nullptr)));
        lblTitleVbat->setText(QCoreApplication::translate("battery_graph_widget", "PACK VOLTAGE", nullptr));
        valVbat->setText(QCoreApplication::translate("battery_graph_widget", "--.-- V", nullptr));
        subVbat->setText(QCoreApplication::translate("battery_graph_widget", "Config: 4S LiPo", nullptr));
        card_current->setProperty("class", QVariant(QCoreApplication::translate("battery_graph_widget", "metricCard", nullptr)));
        lblTitleCurrent->setText(QCoreApplication::translate("battery_graph_widget", "CURRENT (CHG / DIS)", nullptr));
        valCurrent->setText(QCoreApplication::translate("battery_graph_widget", "--.-- A", nullptr));
        subCurrent->setText(QCoreApplication::translate("battery_graph_widget", "Chg: 0.00 A | Dis: 0.00 A", nullptr));
        card_power->setProperty("class", QVariant(QCoreApplication::translate("battery_graph_widget", "metricCard", nullptr)));
        lblTitlePower->setText(QCoreApplication::translate("battery_graph_widget", "POWER DRAW", nullptr));
        valPower->setText(QCoreApplication::translate("battery_graph_widget", "--.- W", nullptr));
        subPower->setText(QCoreApplication::translate("battery_graph_widget", "Load: 0.0 W", nullptr));
        card_delta->setProperty("class", QVariant(QCoreApplication::translate("battery_graph_widget", "metricCard", nullptr)));
        lblTitleDelta->setText(QCoreApplication::translate("battery_graph_widget", "CELL IMBALANCE", nullptr));
        valDelta->setText(QCoreApplication::translate("battery_graph_widget", "-- mV", nullptr));
        subDelta->setText(QCoreApplication::translate("battery_graph_widget", "Delta: OPTIMAL", nullptr));
        card_capacity->setProperty("class", QVariant(QCoreApplication::translate("battery_graph_widget", "metricCard", nullptr)));
        lblTitleCap->setText(QCoreApplication::translate("battery_graph_widget", "STATE OF CHARGE", nullptr));
        valSoc->setText(QCoreApplication::translate("battery_graph_widget", "-- %", nullptr));
        subSoc->setText(QCoreApplication::translate("battery_graph_widget", "Est. Capacity: ~2200 mAh", nullptr));
        lblWindow->setText(QCoreApplication::translate("battery_graph_widget", "WINDOW:", nullptr));
        comboTimeWindow->setItemText(0, QCoreApplication::translate("battery_graph_widget", "30 Seconds", nullptr));
        comboTimeWindow->setItemText(1, QCoreApplication::translate("battery_graph_widget", "1 Minute", nullptr));
        comboTimeWindow->setItemText(2, QCoreApplication::translate("battery_graph_widget", "5 Minutes", nullptr));
        comboTimeWindow->setItemText(3, QCoreApplication::translate("battery_graph_widget", "15 Minutes", nullptr));
        comboTimeWindow->setItemText(4, QCoreApplication::translate("battery_graph_widget", "All Telemetry", nullptr));

        btnToggleVbat->setText(QCoreApplication::translate("battery_graph_widget", "PACK VOLTAGE (CYAN)", nullptr));
        btnToggleCharge->setText(QCoreApplication::translate("battery_graph_widget", "CHARGING (GREEN)", nullptr));
        btnToggleDischarge->setText(QCoreApplication::translate("battery_graph_widget", "DISCHARGING (RED)", nullptr));
        btnToggleCells->setText(QCoreApplication::translate("battery_graph_widget", "CELLS (DOTTED)", nullptr));
        btnClear->setText(QCoreApplication::translate("battery_graph_widget", "CLEAR GRAPH", nullptr));
        (void)battery_graph_widget;
    } // retranslateUi

};

namespace Ui {
    class battery_graph_widget: public Ui_battery_graph_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BATTERY_GRAPH_WIDGET_H

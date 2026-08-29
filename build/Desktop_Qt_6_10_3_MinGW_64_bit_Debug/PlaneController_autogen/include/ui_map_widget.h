/********************************************************************************
** Form generated from reading UI file 'map_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAP_WIDGET_H
#define UI_MAP_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include "map_menu_widget.h"

QT_BEGIN_NAMESPACE

class Ui_map_widget
{
public:
    map_menu_widget *map_menu;
    QFrame *controlBar;
    QHBoxLayout *horizontalLayout;
    QPushButton *zoomInBtn;
    QPushButton *zoomOutBtn;
    QPushButton *centerPlaneBtn;
    QPushButton *layerToggleBtn;
    QPushButton *setCoordsBtn;
    QPushButton *clearWpBtn;

    void setupUi(QFrame *map_widget)
    {
        if (map_widget->objectName().isEmpty())
            map_widget->setObjectName("map_widget");
        map_widget->resize(1091, 761);
        map_widget->setMinimumSize(QSize(400, 300));
        map_widget->setStyleSheet(QString::fromUtf8("QFrame#map_widget {\n"
"    background-color: #0f1318;\n"
"    border: 1px solid #202b38;\n"
"}\n"
"QFrame#controlBar {\n"
"    background-color: rgba(15, 19, 24, 0.85);\n"
"    border: 1px solid #2e3c4d;\n"
"    border-radius: 4px;\n"
"}\n"
"QPushButton.hudBtn {\n"
"    background-color: rgba(26, 36, 48, 0.9);\n"
"    color: #00ffaa;\n"
"    border: 1px solid #3d5066;\n"
"    border-radius: 3px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 4px 8px;\n"
"    min-height: 24px;\n"
"}\n"
"QPushButton.hudBtn:hover {\n"
"    background-color: #2b425b;\n"
"    border: 1px solid #00ffaa;\n"
"    color: #ffffff;\n"
"}\n"
"QPushButton.hudBtn:pressed {\n"
"    background-color: #121c26;\n"
"}"));
        map_menu = new map_menu_widget(map_widget);
        map_menu->setObjectName("map_menu");
        map_menu->setGeometry(QRect(100, 100, 230, 230));
        map_menu->setMinimumSize(QSize(230, 230));
        map_menu->setMaximumSize(QSize(230, 230));
        controlBar = new QFrame(map_widget);
        controlBar->setObjectName("controlBar");
        controlBar->setGeometry(QRect(10, 10, 540, 40));
        horizontalLayout = new QHBoxLayout(controlBar);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(6, 4, 6, 4);
        zoomInBtn = new QPushButton(controlBar);
        zoomInBtn->setObjectName("zoomInBtn");
        zoomInBtn->setMinimumSize(QSize(32, 0));

        horizontalLayout->addWidget(zoomInBtn);

        zoomOutBtn = new QPushButton(controlBar);
        zoomOutBtn->setObjectName("zoomOutBtn");
        zoomOutBtn->setMinimumSize(QSize(32, 0));

        horizontalLayout->addWidget(zoomOutBtn);

        centerPlaneBtn = new QPushButton(controlBar);
        centerPlaneBtn->setObjectName("centerPlaneBtn");

        horizontalLayout->addWidget(centerPlaneBtn);

        layerToggleBtn = new QPushButton(controlBar);
        layerToggleBtn->setObjectName("layerToggleBtn");

        horizontalLayout->addWidget(layerToggleBtn);

        setCoordsBtn = new QPushButton(controlBar);
        setCoordsBtn->setObjectName("setCoordsBtn");

        horizontalLayout->addWidget(setCoordsBtn);

        clearWpBtn = new QPushButton(controlBar);
        clearWpBtn->setObjectName("clearWpBtn");

        horizontalLayout->addWidget(clearWpBtn);


        retranslateUi(map_widget);

        QMetaObject::connectSlotsByName(map_widget);
    } // setupUi

    void retranslateUi(QFrame *map_widget)
    {
        map_widget->setWindowTitle(QCoreApplication::translate("map_widget", "Tactical Map", nullptr));
        zoomInBtn->setText(QCoreApplication::translate("map_widget", "+", nullptr));
#if QT_CONFIG(tooltip)
        zoomInBtn->setToolTip(QCoreApplication::translate("map_widget", "Zoom In (Wheel Up)", nullptr));
#endif // QT_CONFIG(tooltip)
        zoomInBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
        zoomOutBtn->setText(QCoreApplication::translate("map_widget", "-", nullptr));
#if QT_CONFIG(tooltip)
        zoomOutBtn->setToolTip(QCoreApplication::translate("map_widget", "Zoom Out (Wheel Down)", nullptr));
#endif // QT_CONFIG(tooltip)
        zoomOutBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
        centerPlaneBtn->setText(QCoreApplication::translate("map_widget", "\342\214\226 TRACK PLANE", nullptr));
#if QT_CONFIG(tooltip)
        centerPlaneBtn->setToolTip(QCoreApplication::translate("map_widget", "Center map on plane position", nullptr));
#endif // QT_CONFIG(tooltip)
        centerPlaneBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
        layerToggleBtn->setText(QCoreApplication::translate("map_widget", "MAP: DARK", nullptr));
#if QT_CONFIG(tooltip)
        layerToggleBtn->setToolTip(QCoreApplication::translate("map_widget", "Switch between Tactical Dark, Satellite, and Street maps", nullptr));
#endif // QT_CONFIG(tooltip)
        layerToggleBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
        setCoordsBtn->setText(QCoreApplication::translate("map_widget", "\342\232\231 SET COORDS", nullptr));
#if QT_CONFIG(tooltip)
        setCoordsBtn->setToolTip(QCoreApplication::translate("map_widget", "Open coordinate configuration popup", nullptr));
#endif // QT_CONFIG(tooltip)
        setCoordsBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
        clearWpBtn->setText(QCoreApplication::translate("map_widget", "\342\234\225 CLEAR", nullptr));
#if QT_CONFIG(tooltip)
        clearWpBtn->setToolTip(QCoreApplication::translate("map_widget", "Clear waypoints and flight paths", nullptr));
#endif // QT_CONFIG(tooltip)
        clearWpBtn->setProperty("class", QVariant(QCoreApplication::translate("map_widget", "hudBtn", nullptr)));
    } // retranslateUi

};

namespace Ui {
    class map_widget: public Ui_map_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAP_WIDGET_H

/********************************************************************************
** Form generated from reading UI file 'map_menu_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAP_MENU_WIDGET_H
#define UI_MAP_MENU_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_map_menu_widget
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *headerCoordLabel;
    QPushButton *btn_connect;
    QPushButton *btn_waypoint;
    QPushButton *btn_pilot;
    QPushButton *btn_center;
    QPushButton *btn_clear;

    void setupUi(QFrame *map_menu_widget)
    {
        if (map_menu_widget->objectName().isEmpty())
            map_menu_widget->setObjectName("map_menu_widget");
        map_menu_widget->resize(240, 245);
        map_menu_widget->setMinimumSize(QSize(240, 245));
        map_menu_widget->setMaximumSize(QSize(260, 260));
        map_menu_widget->setStyleSheet(QString::fromUtf8("QFrame#map_menu_widget {\n"
"    background-color: rgba(15, 20, 26, 0.96);\n"
"    border: 2px solid #00e676;\n"
"    border-radius: 6px;\n"
"}\n"
"QLabel#headerCoordLabel {\n"
"    color: #00ffaa;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 10px;\n"
"    font-weight: bold;\n"
"    padding: 3px 4px;\n"
"    background-color: #0d1217;\n"
"    border-bottom: 1px solid #23342b;\n"
"    border-radius: 2px;\n"
"}\n"
"QPushButton {\n"
"    background-color: #161e27;\n"
"    color: #cfd8dc;\n"
"    border: 1px solid #283747;\n"
"    border-radius: 3px;\n"
"    padding: 5px 8px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    text-align: left;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #243445;\n"
"    color: #ffffff;\n"
"    border: 1px solid #00ffaa;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #101c26;\n"
"}\n"
"QPushButton#btn_connect {\n"
"    color: #00e5ff;\n"
"    border-left: 3px solid #00e5ff;\n"
"}\n"
"QPush"
                        "Button#btn_connect:hover {\n"
"    background-color: #112d3d;\n"
"    color: #80d8ff;\n"
"    border-left: 3px solid #80d8ff;\n"
"}\n"
"QPushButton#btn_waypoint {\n"
"    color: #00e676;\n"
"    border-left: 3px solid #00e676;\n"
"}\n"
"QPushButton#btn_waypoint:hover {\n"
"    background-color: #153823;\n"
"    color: #69f0ae;\n"
"    border-left: 3px solid #69f0ae;\n"
"}\n"
"QPushButton#btn_pilot {\n"
"    color: #ff9100;\n"
"    border-left: 3px solid #ff9100;\n"
"}\n"
"QPushButton#btn_pilot:hover {\n"
"    background-color: #382512;\n"
"    color: #ffb74d;\n"
"    border-left: 3px solid #ffb74d;\n"
"}\n"
"QPushButton#btn_center {\n"
"    color: #40c4ff;\n"
"    border-left: 3px solid #40c4ff;\n"
"}\n"
"QPushButton#btn_center:hover {\n"
"    background-color: #142a3a;\n"
"    color: #80d8ff;\n"
"    border-left: 3px solid #80d8ff;\n"
"}\n"
"QPushButton#btn_clear {\n"
"    color: #ff5252;\n"
"    border-left: 3px solid #ff5252;\n"
"}\n"
"QPushButton#btn_clear:hover {\n"
"    background-color: #381a1a;\n"
"   "
                        " color: #ff8a80;\n"
"    border-left: 3px solid #ff8a80;\n"
"}"));
        verticalLayout = new QVBoxLayout(map_menu_widget);
        verticalLayout->setSpacing(4);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(6, 6, 6, 6);
        headerCoordLabel = new QLabel(map_menu_widget);
        headerCoordLabel->setObjectName("headerCoordLabel");
        headerCoordLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(headerCoordLabel);

        btn_connect = new QPushButton(map_menu_widget);
        btn_connect->setObjectName("btn_connect");
        btn_connect->setMinimumSize(QSize(0, 30));

        verticalLayout->addWidget(btn_connect);

        btn_waypoint = new QPushButton(map_menu_widget);
        btn_waypoint->setObjectName("btn_waypoint");
        btn_waypoint->setMinimumSize(QSize(0, 30));

        verticalLayout->addWidget(btn_waypoint);

        btn_pilot = new QPushButton(map_menu_widget);
        btn_pilot->setObjectName("btn_pilot");
        btn_pilot->setMinimumSize(QSize(0, 30));

        verticalLayout->addWidget(btn_pilot);

        btn_center = new QPushButton(map_menu_widget);
        btn_center->setObjectName("btn_center");
        btn_center->setMinimumSize(QSize(0, 30));

        verticalLayout->addWidget(btn_center);

        btn_clear = new QPushButton(map_menu_widget);
        btn_clear->setObjectName("btn_clear");
        btn_clear->setMinimumSize(QSize(0, 30));

        verticalLayout->addWidget(btn_clear);


        retranslateUi(map_menu_widget);

        QMetaObject::connectSlotsByName(map_menu_widget);
    } // setupUi

    void retranslateUi(QFrame *map_menu_widget)
    {
        map_menu_widget->setWindowTitle(QCoreApplication::translate("map_menu_widget", "Tactical Context Menu", nullptr));
        headerCoordLabel->setText(QCoreApplication::translate("map_menu_widget", "// TARGET VECTOR //", nullptr));
        btn_connect->setText(QCoreApplication::translate("map_menu_widget", "\360\237\224\227 CONNECT FROM LAST WP", nullptr));
        btn_waypoint->setText(QCoreApplication::translate("map_menu_widget", "+ ADD TO WAYPOINTS", nullptr));
        btn_pilot->setText(QCoreApplication::translate("map_menu_widget", "\342\226\272 PILOT TOWARDS POINT", nullptr));
        btn_center->setText(QCoreApplication::translate("map_menu_widget", "\342\227\216 CENTER ON PLANE", nullptr));
        btn_clear->setText(QCoreApplication::translate("map_menu_widget", "\342\234\225 CLEAR ALL WAYPOINTS", nullptr));
    } // retranslateUi

};

namespace Ui {
    class map_menu_widget: public Ui_map_menu_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAP_MENU_WIDGET_H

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
    QPushButton *pilot;
    QPushButton *waypoint;
    QPushButton *placeholder1;
    QPushButton *placeholder2;

    void setupUi(QFrame *map_menu_widget)
    {
        if (map_menu_widget->objectName().isEmpty())
            map_menu_widget->setObjectName("map_menu_widget");
        map_menu_widget->resize(230, 230);
        map_menu_widget->setMinimumSize(QSize(230, 230));
        map_menu_widget->setMaximumSize(QSize(230, 230));
        map_menu_widget->setStyleSheet(QString::fromUtf8("QFrame#map_menu_widget {\n"
"    background-color: rgba(18, 22, 28, 0.95);\n"
"    border: 2px solid #00e676;\n"
"    border-radius: 6px;\n"
"}\n"
"QLabel#headerCoordLabel {\n"
"    color: #00ffaa;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 10px;\n"
"    font-weight: bold;\n"
"    padding: 2px 4px;\n"
"    background-color: #0d1217;\n"
"    border-bottom: 1px solid #23342b;\n"
"    border-radius: 2px;\n"
"}\n"
"QPushButton {\n"
"    background-color: #1a222c;\n"
"    color: #cfd8dc;\n"
"    border: 1px solid #334454;\n"
"    border-radius: 3px;\n"
"    padding: 6px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    text-align: left;\n"
"    padding-left: 10px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #26384a;\n"
"    color: #00ffcc;\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #101c26;\n"
"    color: #ffffff;\n"
"}\n"
"QPushButton#pilot {\n"
"    color: #ff9100;\n"
"    borde"
                        "r-left: 3px solid #ff9100;\n"
"}\n"
"QPushButton#pilot:hover {\n"
"    background-color: #3b2814;\n"
"    color: #ffb74d;\n"
"    border-left: 3px solid #ffb74d;\n"
"}\n"
"QPushButton#waypoint {\n"
"    color: #00e676;\n"
"    border-left: 3px solid #00e676;\n"
"}\n"
"QPushButton#waypoint:hover {\n"
"    background-color: #163824;\n"
"    color: #69f0ae;\n"
"    border-left: 3px solid #69f0ae;\n"
"}\n"
"QPushButton#placeholder1 {\n"
"    color: #00b0ff;\n"
"    border-left: 3px solid #00b0ff;\n"
"}\n"
"QPushButton#placeholder1:hover {\n"
"    background-color: #132d3d;\n"
"    color: #40c4ff;\n"
"    border-left: 3px solid #40c4ff;\n"
"}\n"
"QPushButton#placeholder2 {\n"
"    color: #ff5252;\n"
"    border-left: 3px solid #ff5252;\n"
"}\n"
"QPushButton#placeholder2:hover {\n"
"    background-color: #381a1a;\n"
"    color: #ff8a80;\n"
"    border-left: 3px solid #ff8a80;\n"
"}"));
        verticalLayout = new QVBoxLayout(map_menu_widget);
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(8, 8, 8, 8);
        headerCoordLabel = new QLabel(map_menu_widget);
        headerCoordLabel->setObjectName("headerCoordLabel");
        headerCoordLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(headerCoordLabel);

        pilot = new QPushButton(map_menu_widget);
        pilot->setObjectName("pilot");
        pilot->setMinimumSize(QSize(0, 34));

        verticalLayout->addWidget(pilot);

        waypoint = new QPushButton(map_menu_widget);
        waypoint->setObjectName("waypoint");
        waypoint->setMinimumSize(QSize(0, 34));

        verticalLayout->addWidget(waypoint);

        placeholder1 = new QPushButton(map_menu_widget);
        placeholder1->setObjectName("placeholder1");
        placeholder1->setMinimumSize(QSize(0, 34));

        verticalLayout->addWidget(placeholder1);

        placeholder2 = new QPushButton(map_menu_widget);
        placeholder2->setObjectName("placeholder2");
        placeholder2->setMinimumSize(QSize(0, 34));

        verticalLayout->addWidget(placeholder2);


        retranslateUi(map_menu_widget);

        QMetaObject::connectSlotsByName(map_menu_widget);
    } // setupUi

    void retranslateUi(QFrame *map_menu_widget)
    {
        map_menu_widget->setWindowTitle(QCoreApplication::translate("map_menu_widget", "Tactical Context Menu", nullptr));
        headerCoordLabel->setText(QCoreApplication::translate("map_menu_widget", "// TARGET VECTOR //", nullptr));
        pilot->setText(QCoreApplication::translate("map_menu_widget", "\342\226\272 PILOT TOWARDS POINT", nullptr));
        waypoint->setText(QCoreApplication::translate("map_menu_widget", "+ ADD TO WAYPOINTS", nullptr));
        placeholder1->setText(QCoreApplication::translate("map_menu_widget", "\342\227\216 CENTER ON PLANE", nullptr));
        placeholder2->setText(QCoreApplication::translate("map_menu_widget", "\342\234\225 CLEAR WAYPOINTS", nullptr));
    } // retranslateUi

};

namespace Ui {
    class map_menu_widget: public Ui_map_menu_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAP_MENU_WIDGET_H

/********************************************************************************
** Form generated from reading UI file 'map_menu_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAP_MENU_WIDGET_H
#define UI_MAP_MENU_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_map_menu_widget
{
public:
    QGridLayout *gridLayout;
    QPushButton *pilot;
    QPushButton *waypoint;
    QPushButton *placeholder1;
    QPushButton *placeholder2;

    void setupUi(QFrame *map_menu_widget)
    {
        if (map_menu_widget->objectName().isEmpty())
            map_menu_widget->setObjectName("map_menu_widget");
        map_menu_widget->resize(200, 200);
        gridLayout = new QGridLayout(map_menu_widget);
        gridLayout->setObjectName("gridLayout");
        pilot = new QPushButton(map_menu_widget);
        pilot->setObjectName("pilot");
        pilot->setMinimumSize(QSize(100, 40));
        pilot->setMaximumSize(QSize(200, 40));

        gridLayout->addWidget(pilot, 0, 0, 1, 1);

        waypoint = new QPushButton(map_menu_widget);
        waypoint->setObjectName("waypoint");
        waypoint->setMinimumSize(QSize(100, 40));
        waypoint->setMaximumSize(QSize(200, 40));

        gridLayout->addWidget(waypoint, 1, 0, 1, 1);

        placeholder1 = new QPushButton(map_menu_widget);
        placeholder1->setObjectName("placeholder1");
        placeholder1->setMinimumSize(QSize(100, 40));
        placeholder1->setMaximumSize(QSize(200, 40));

        gridLayout->addWidget(placeholder1, 2, 0, 1, 1);

        placeholder2 = new QPushButton(map_menu_widget);
        placeholder2->setObjectName("placeholder2");
        placeholder2->setMinimumSize(QSize(100, 40));
        placeholder2->setMaximumSize(QSize(200, 40));

        gridLayout->addWidget(placeholder2, 3, 0, 1, 1);


        retranslateUi(map_menu_widget);

        QMetaObject::connectSlotsByName(map_menu_widget);
    } // setupUi

    void retranslateUi(QFrame *map_menu_widget)
    {
        map_menu_widget->setWindowTitle(QCoreApplication::translate("map_menu_widget", "Frame", nullptr));
        pilot->setText(QCoreApplication::translate("map_menu_widget", "Pilot towards point", nullptr));
        waypoint->setText(QCoreApplication::translate("map_menu_widget", "Add to waypoint", nullptr));
        placeholder1->setText(QCoreApplication::translate("map_menu_widget", "Placeholder", nullptr));
        placeholder2->setText(QCoreApplication::translate("map_menu_widget", "Placeholder", nullptr));
    } // retranslateUi

};

namespace Ui {
    class map_menu_widget: public Ui_map_menu_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAP_MENU_WIDGET_H

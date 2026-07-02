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
#include <QtWidgets/QGraphicsView>
#include "map_menu_widget.h"

QT_BEGIN_NAMESPACE

class Ui_map_widget
{
public:
    QGraphicsView *graphicsView;
    map_menu_widget *map_menu;

    void setupUi(QFrame *map_widget)
    {
        if (map_widget->objectName().isEmpty())
            map_widget->setObjectName("map_widget");
        map_widget->resize(1091, 761);
        map_widget->setMinimumSize(QSize(1091, 761));
        map_widget->setMaximumSize(QSize(1091, 761));
        graphicsView = new QGraphicsView(map_widget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(-1, -1, 1091, 761));
        graphicsView->setMouseTracking(true);
        graphicsView->setContextMenuPolicy(Qt::ContextMenuPolicy::CustomContextMenu);
        QBrush brush(QColor(71, 75, 2, 255));
        brush.setStyle(Qt::BrushStyle::Dense7Pattern);
        graphicsView->setBackgroundBrush(brush);
        QBrush brush1(QColor(85, 85, 0, 255));
        brush1.setStyle(Qt::BrushStyle::Dense7Pattern);
        graphicsView->setForegroundBrush(brush1);
        graphicsView->setDragMode(QGraphicsView::DragMode::ScrollHandDrag);
        map_menu = new map_menu_widget(map_widget);
        map_menu->setObjectName("map_menu");
        map_menu->setGeometry(QRect(340, 10, 200, 200));
        map_menu->setMinimumSize(QSize(200, 200));
        map_menu->setMaximumSize(QSize(200, 200));
        map_menu->setFrameShape(QFrame::Shape::StyledPanel);
        map_menu->setFrameShadow(QFrame::Shadow::Raised);

        retranslateUi(map_widget);

        QMetaObject::connectSlotsByName(map_widget);
    } // setupUi

    void retranslateUi(QFrame *map_widget)
    {
        map_widget->setWindowTitle(QCoreApplication::translate("map_widget", "Frame", nullptr));
    } // retranslateUi

};

namespace Ui {
    class map_widget: public Ui_map_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAP_WIDGET_H

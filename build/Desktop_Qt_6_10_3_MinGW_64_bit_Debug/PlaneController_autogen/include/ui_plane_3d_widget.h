/********************************************************************************
** Form generated from reading UI file 'plane_3d_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLANE_3D_WIDGET_H
#define UI_PLANE_3D_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>

QT_BEGIN_NAMESPACE

class Ui_plane_3d_widget
{
public:

    void setupUi(QFrame *plane_3d_widget)
    {
        if (plane_3d_widget->objectName().isEmpty())
            plane_3d_widget->setObjectName("plane_3d_widget");
        plane_3d_widget->resize(850, 650);
        plane_3d_widget->setMinimumSize(QSize(850, 650));
        plane_3d_widget->setStyleSheet(QString::fromUtf8("QFrame#plane_3d_widget {\n"
"    background-color: #0c0f13;\n"
"    border: 1px solid #202b38;\n"
"    border-radius: 4px;\n"
"}"));

        retranslateUi(plane_3d_widget);

        QMetaObject::connectSlotsByName(plane_3d_widget);
    } // setupUi

    void retranslateUi(QFrame *plane_3d_widget)
    {
        plane_3d_widget->setWindowTitle(QCoreApplication::translate("plane_3d_widget", "3D Attitude & Orientation", nullptr));
    } // retranslateUi

};

namespace Ui {
    class plane_3d_widget: public Ui_plane_3d_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLANE_3D_WIDGET_H

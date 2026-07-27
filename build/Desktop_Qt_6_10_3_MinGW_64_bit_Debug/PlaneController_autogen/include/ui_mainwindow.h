/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>
#include "extra_stats_widget.h"
#include "map_widget.h"
#include "plane_3d_widget.h"
#include "stats_widget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tab_widget_left;
    QWidget *tab;
    stats_widget *status_fr;
    extra_stats_widget *extra_status_fr;
    QWidget *tab_2;
    QLabel *console_label_static;
    QLabel *console_text;
    QTabWidget *tab_widget_right;
    QWidget *map_tab;
    map_widget *map_fr;
    QWidget *plane_rot_tab;
    plane_3d_widget *plane_rot_frame;
    QMenuBar *menubar;
    QMenu *menuSearchRc;
    QMenu *menuCloseConnection;
    QMenu *menuSettings;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1462, 840);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Maximum, QSizePolicy::Policy::Maximum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMinimumSize(QSize(1462, 840));
        MainWindow->setMaximumSize(QSize(1462, 840));
        MainWindow->setDocumentMode(false);
        MainWindow->setDockOptions(QMainWindow::DockOption::AllowTabbedDocks|QMainWindow::DockOption::AnimatedDocks);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tab_widget_left = new QTabWidget(centralwidget);
        tab_widget_left->setObjectName("tab_widget_left");
        tab_widget_left->setGeometry(QRect(10, 0, 335, 780));
        tab_widget_left->setStyleSheet(QString::fromUtf8(""));
        tab = new QWidget();
        tab->setObjectName("tab");
        status_fr = new stats_widget(tab);
        status_fr->setObjectName("status_fr");
        status_fr->setGeometry(QRect(0, 0, 330, 400));
        sizePolicy.setHeightForWidth(status_fr->sizePolicy().hasHeightForWidth());
        status_fr->setSizePolicy(sizePolicy);
        status_fr->setMinimumSize(QSize(330, 400));
        status_fr->setMaximumSize(QSize(330, 400));
        status_fr->setFrameShape(QFrame::Shape::StyledPanel);
        status_fr->setFrameShadow(QFrame::Shadow::Raised);
        extra_status_fr = new extra_stats_widget(tab);
        extra_status_fr->setObjectName("extra_status_fr");
        extra_status_fr->setGeometry(QRect(0, 400, 330, 280));
        sizePolicy.setHeightForWidth(extra_status_fr->sizePolicy().hasHeightForWidth());
        extra_status_fr->setSizePolicy(sizePolicy);
        extra_status_fr->setMinimumSize(QSize(330, 280));
        extra_status_fr->setMaximumSize(QSize(330, 280));
        extra_status_fr->setFrameShape(QFrame::Shape::StyledPanel);
        extra_status_fr->setFrameShadow(QFrame::Shadow::Raised);
        tab_widget_left->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tab_widget_left->addTab(tab_2, QString());
        console_label_static = new QLabel(centralwidget);
        console_label_static->setObjectName("console_label_static");
        console_label_static->setGeometry(QRect(356, 760, 101, 25));
        console_label_static->setMinimumSize(QSize(0, 25));
        console_label_static->setMaximumSize(QSize(16777215, 25));
        console_label_static->setAutoFillBackground(false);
        console_label_static->setStyleSheet(QString::fromUtf8("background-color: rgb(35, 35, 35);"));
        console_label_static->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        console_label_static->setMargin(5);
        console_text = new QLabel(centralwidget);
        console_text->setObjectName("console_text");
        console_text->setGeometry(QRect(462, 760, 985, 25));
        console_text->setMinimumSize(QSize(0, 25));
        console_text->setMaximumSize(QSize(16777215, 25));
        console_text->setAutoFillBackground(false);
        console_text->setStyleSheet(QString::fromUtf8("background-color: rgb(35, 35, 35);"));
        console_text->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        console_text->setMargin(5);
        tab_widget_right = new QTabWidget(centralwidget);
        tab_widget_right->setObjectName("tab_widget_right");
        tab_widget_right->setGeometry(QRect(356, 0, 1091, 761));
        map_tab = new QWidget();
        map_tab->setObjectName("map_tab");
        map_fr = new map_widget(map_tab);
        map_fr->setObjectName("map_fr");
        map_fr->setGeometry(QRect(0, 0, 1086, 734));
        map_fr->setFrameShape(QFrame::Shape::StyledPanel);
        map_fr->setFrameShadow(QFrame::Shadow::Raised);
        tab_widget_right->addTab(map_tab, QString());
        plane_rot_tab = new QWidget();
        plane_rot_tab->setObjectName("plane_rot_tab");
        plane_rot_frame = new plane_3d_widget(plane_rot_tab);
        plane_rot_frame->setObjectName("plane_rot_frame");
        plane_rot_frame->setGeometry(QRect(9, 9, 1071, 721));
        plane_rot_frame->setFrameShape(QFrame::Shape::StyledPanel);
        plane_rot_frame->setFrameShadow(QFrame::Shadow::Raised);
        tab_widget_right->addTab(plane_rot_tab, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1462, 33));
        menuSearchRc = new QMenu(menubar);
        menuSearchRc->setObjectName("menuSearchRc");
        menuCloseConnection = new QMenu(menubar);
        menuCloseConnection->setObjectName("menuCloseConnection");
        menuSettings = new QMenu(menubar);
        menuSettings->setObjectName("menuSettings");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuSearchRc->menuAction());
        menubar->addAction(menuCloseConnection->menuAction());
        menubar->addAction(menuSettings->menuAction());

        retranslateUi(MainWindow);

        tab_widget_left->setCurrentIndex(0);
        tab_widget_right->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Plane Controller", nullptr));
        tab_widget_left->setTabText(tab_widget_left->indexOf(tab), QCoreApplication::translate("MainWindow", "Plane data", nullptr));
        tab_widget_left->setTabText(tab_widget_left->indexOf(tab_2), QCoreApplication::translate("MainWindow", "Controller data", nullptr));
        console_label_static->setText(QCoreApplication::translate("MainWindow", "Console output:", nullptr));
        console_text->setText(QString());
        tab_widget_right->setTabText(tab_widget_right->indexOf(map_tab), QCoreApplication::translate("MainWindow", "Waypoint Map", nullptr));
        tab_widget_right->setTabText(tab_widget_right->indexOf(plane_rot_tab), QCoreApplication::translate("MainWindow", "Plane Rotation", nullptr));
        menuSearchRc->setTitle(QCoreApplication::translate("MainWindow", "Search RC", nullptr));
        menuCloseConnection->setTitle(QCoreApplication::translate("MainWindow", "Close connection", nullptr));
        menuSettings->setTitle(QCoreApplication::translate("MainWindow", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

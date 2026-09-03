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
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "battery_graph_widget.h"
#include "extra_stats_widget.h"
#include "map_widget.h"
#include "pid_config_widget.h"
#include "plane_3d_widget.h"
#include "stats_widget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tab_widget_left;
    QWidget *tab;
    QVBoxLayout *tabLayout;
    stats_widget *status_fr;
    extra_stats_widget *extra_status_fr;
    QWidget *tab_2;
    QVBoxLayout *tab2Layout;
    QLabel *ctrl_hdr_conn;
    QHBoxLayout *ctrl_port_layout;
    QComboBox *ctrl_port_combo;
    QPushButton *ctrl_refresh_btn;
    QPushButton *ctrl_connect_btn;
    QLabel *ctrl_status_lbl;
    QLabel *ctrl_hdr_pos;
    QGridLayout *ctrl_pos_grid;
    QLabel *lbl_ctrl_lat_title;
    QLabel *ctrl_lat_val;
    QLabel *lbl_ctrl_lon_title;
    QLabel *ctrl_lon_val;
    QLabel *lbl_ctrl_alt_title;
    QLabel *ctrl_alt_val;
    QLabel *ctrl_hdr_los;
    QGridLayout *ctrl_los_grid;
    QLabel *lbl_dist_title;
    QLabel *ctrl_plane_dist_val;
    QLabel *lbl_az_title;
    QLabel *ctrl_azimuth_val;
    QLabel *lbl_rssi_title;
    QLabel *ctrl_rssi_val;
    QPushButton *ctrl_center_map_btn;
    QSpacerItem *tab2Spacer;
    QLabel *console_label_static;
    QLabel *console_text;
    QTabWidget *tab_widget_right;
    QWidget *map_tab;
    map_widget *map_fr;
    QWidget *plane_rot_tab;
    plane_3d_widget *plane_rot_frame;
    QWidget *pid_tab;
    QVBoxLayout *pidTabLayout;
    pid_config_widget *pid_config_fr;
    QWidget *battery_tab;
    QVBoxLayout *batteryTabLayout;
    battery_graph_widget *battery_graph_fr;
    QMenuBar *menubar;
    QMenu *menuSearchRc;
    QMenu *menuCloseConnection;
    QMenu *menuSettings;
    QMenu *menuPidTuning;
    QMenu *menuBattery;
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
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #090c0f;\n"
"}\n"
"QWidget#centralwidget {\n"
"    background-color: #090c0f;\n"
"}\n"
"QTabWidget::pane {\n"
"    border: 1px solid #202b38;\n"
"    background-color: #0c1015;\n"
"    top: -1px;\n"
"    border-radius: 2px;\n"
"}\n"
"QTabBar::tab {\n"
"    background-color: #12171f;\n"
"    color: #7d93a8;\n"
"    border: 1px solid #202b38;\n"
"    border-bottom: none;\n"
"    padding: 6px 16px;\n"
"    font-family: 'Consolas', 'Segoe UI', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    min-width: 90px;\n"
"    border-top-left-radius: 4px;\n"
"    border-top-right-radius: 4px;\n"
"}\n"
"QTabBar::tab:selected {\n"
"    background-color: #1a222e;\n"
"    color: #00ffaa;\n"
"    border-top: 2px solid #00e676;\n"
"    border-bottom: 1px solid #1a222e;\n"
"}\n"
"QTabBar::tab:hover:!selected {\n"
"    background-color: #161e28;\n"
"    color: #c0d4e8;\n"
"}\n"
"QScrollBar:vertical {\n"
"    background: #0c1015;\n"
"    width: 8px;\n"
"    margin: 0px;\n"
""
                        "}\n"
"QScrollBar::handle:vertical {\n"
"    background: #243344;\n"
"    min-height: 20px;\n"
"    border-radius: 3px;\n"
"}\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #00e676;\n"
"}\n"
"QScrollBar:horizontal {\n"
"    background: #0c1015;\n"
"    height: 8px;\n"
"    margin: 0px;\n"
"}\n"
"QScrollBar::handle:horizontal {\n"
"    background: #243344;\n"
"    min-width: 20px;\n"
"    border-radius: 3px;\n"
"}\n"
"QScrollBar::handle:horizontal:hover {\n"
"    background: #00e676;\n"
"}"));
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
        tabLayout = new QVBoxLayout(tab);
        tabLayout->setSpacing(6);
        tabLayout->setObjectName("tabLayout");
        tabLayout->setContentsMargins(2, 4, 2, 4);
        status_fr = new stats_widget(tab);
        status_fr->setObjectName("status_fr");
        status_fr->setMinimumSize(QSize(324, 465));
        status_fr->setMaximumSize(QSize(330, 500));

        tabLayout->addWidget(status_fr);

        extra_status_fr = new extra_stats_widget(tab);
        extra_status_fr->setObjectName("extra_status_fr");
        extra_status_fr->setMinimumSize(QSize(324, 240));
        extra_status_fr->setMaximumSize(QSize(330, 255));

        tabLayout->addWidget(extra_status_fr);

        tab_widget_left->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tab2Layout = new QVBoxLayout(tab_2);
        tab2Layout->setSpacing(6);
        tab2Layout->setObjectName("tab2Layout");
        tab2Layout->setContentsMargins(8, 8, 8, 8);
        ctrl_hdr_conn = new QLabel(tab_2);
        ctrl_hdr_conn->setObjectName("ctrl_hdr_conn");
        ctrl_hdr_conn->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));

        tab2Layout->addWidget(ctrl_hdr_conn);

        ctrl_port_layout = new QHBoxLayout();
        ctrl_port_layout->setSpacing(4);
        ctrl_port_layout->setObjectName("ctrl_port_layout");
        ctrl_port_combo = new QComboBox(tab_2);
        ctrl_port_combo->setObjectName("ctrl_port_combo");
        ctrl_port_combo->setMinimumSize(QSize(0, 28));
        ctrl_port_combo->setStyleSheet(QString::fromUtf8("background-color: #090c10; color: #00ffaa; border: 1px solid #1f2c3a; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 2px 4px;"));

        ctrl_port_layout->addWidget(ctrl_port_combo);

        ctrl_refresh_btn = new QPushButton(tab_2);
        ctrl_refresh_btn->setObjectName("ctrl_refresh_btn");
        ctrl_refresh_btn->setMinimumSize(QSize(32, 28));
        ctrl_refresh_btn->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #00e5ff; border: 1px solid #233142; border-radius: 3px; font-weight: bold;"));

        ctrl_port_layout->addWidget(ctrl_refresh_btn);

        ctrl_connect_btn = new QPushButton(tab_2);
        ctrl_connect_btn->setObjectName("ctrl_connect_btn");
        ctrl_connect_btn->setMinimumSize(QSize(80, 28));
        ctrl_connect_btn->setStyleSheet(QString::fromUtf8("background-color: #11283a; color: #00e5ff; border: 1px solid #00b0ff; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));

        ctrl_port_layout->addWidget(ctrl_connect_btn);


        tab2Layout->addLayout(ctrl_port_layout);

        ctrl_status_lbl = new QLabel(tab_2);
        ctrl_status_lbl->setObjectName("ctrl_status_lbl");
        ctrl_status_lbl->setMinimumSize(QSize(0, 22));
        ctrl_status_lbl->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #78909c; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; padding: 2px 4px;"));
        ctrl_status_lbl->setAlignment(Qt::AlignmentFlag::AlignCenter);

        tab2Layout->addWidget(ctrl_status_lbl);

        ctrl_hdr_pos = new QLabel(tab_2);
        ctrl_hdr_pos->setObjectName("ctrl_hdr_pos");
        ctrl_hdr_pos->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; margin-top: 4px;"));

        tab2Layout->addWidget(ctrl_hdr_pos);

        ctrl_pos_grid = new QGridLayout();
        ctrl_pos_grid->setSpacing(4);
        ctrl_pos_grid->setObjectName("ctrl_pos_grid");
        lbl_ctrl_lat_title = new QLabel(tab_2);
        lbl_ctrl_lat_title->setObjectName("lbl_ctrl_lat_title");
        lbl_ctrl_lat_title->setMinimumSize(QSize(0, 28));
        lbl_ctrl_lat_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_ctrl_lat_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(lbl_ctrl_lat_title, 0, 0, 1, 1);

        ctrl_lat_val = new QLabel(tab_2);
        ctrl_lat_val->setObjectName("ctrl_lat_val");
        ctrl_lat_val->setMinimumSize(QSize(0, 28));
        ctrl_lat_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_lat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(ctrl_lat_val, 0, 1, 1, 1);

        lbl_ctrl_lon_title = new QLabel(tab_2);
        lbl_ctrl_lon_title->setObjectName("lbl_ctrl_lon_title");
        lbl_ctrl_lon_title->setMinimumSize(QSize(0, 28));
        lbl_ctrl_lon_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_ctrl_lon_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(lbl_ctrl_lon_title, 1, 0, 1, 1);

        ctrl_lon_val = new QLabel(tab_2);
        ctrl_lon_val->setObjectName("ctrl_lon_val");
        ctrl_lon_val->setMinimumSize(QSize(0, 28));
        ctrl_lon_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_lon_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(ctrl_lon_val, 1, 1, 1, 1);

        lbl_ctrl_alt_title = new QLabel(tab_2);
        lbl_ctrl_alt_title->setObjectName("lbl_ctrl_alt_title");
        lbl_ctrl_alt_title->setMinimumSize(QSize(0, 28));
        lbl_ctrl_alt_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_ctrl_alt_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(lbl_ctrl_alt_title, 2, 0, 1, 1);

        ctrl_alt_val = new QLabel(tab_2);
        ctrl_alt_val->setObjectName("ctrl_alt_val");
        ctrl_alt_val->setMinimumSize(QSize(0, 28));
        ctrl_alt_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_alt_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_pos_grid->addWidget(ctrl_alt_val, 2, 1, 1, 1);


        tab2Layout->addLayout(ctrl_pos_grid);

        ctrl_hdr_los = new QLabel(tab_2);
        ctrl_hdr_los->setObjectName("ctrl_hdr_los");
        ctrl_hdr_los->setStyleSheet(QString::fromUtf8("color: #00e5ff; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold; margin-top: 4px;"));

        tab2Layout->addWidget(ctrl_hdr_los);

        ctrl_los_grid = new QGridLayout();
        ctrl_los_grid->setSpacing(4);
        ctrl_los_grid->setObjectName("ctrl_los_grid");
        lbl_dist_title = new QLabel(tab_2);
        lbl_dist_title->setObjectName("lbl_dist_title");
        lbl_dist_title->setMinimumSize(QSize(0, 28));
        lbl_dist_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_dist_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(lbl_dist_title, 0, 0, 1, 1);

        ctrl_plane_dist_val = new QLabel(tab_2);
        ctrl_plane_dist_val->setObjectName("ctrl_plane_dist_val");
        ctrl_plane_dist_val->setMinimumSize(QSize(0, 28));
        ctrl_plane_dist_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_plane_dist_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(ctrl_plane_dist_val, 0, 1, 1, 1);

        lbl_az_title = new QLabel(tab_2);
        lbl_az_title->setObjectName("lbl_az_title");
        lbl_az_title->setMinimumSize(QSize(0, 28));
        lbl_az_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_az_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(lbl_az_title, 1, 0, 1, 1);

        ctrl_azimuth_val = new QLabel(tab_2);
        ctrl_azimuth_val->setObjectName("ctrl_azimuth_val");
        ctrl_azimuth_val->setMinimumSize(QSize(0, 28));
        ctrl_azimuth_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_azimuth_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(ctrl_azimuth_val, 1, 1, 1, 1);

        lbl_rssi_title = new QLabel(tab_2);
        lbl_rssi_title->setObjectName("lbl_rssi_title");
        lbl_rssi_title->setMinimumSize(QSize(0, 28));
        lbl_rssi_title->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        lbl_rssi_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(lbl_rssi_title, 2, 0, 1, 1);

        ctrl_rssi_val = new QLabel(tab_2);
        ctrl_rssi_val->setObjectName("ctrl_rssi_val");
        ctrl_rssi_val->setMinimumSize(QSize(0, 28));
        ctrl_rssi_val->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00e5ff; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        ctrl_rssi_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        ctrl_los_grid->addWidget(ctrl_rssi_val, 2, 1, 1, 1);


        tab2Layout->addLayout(ctrl_los_grid);

        ctrl_center_map_btn = new QPushButton(tab_2);
        ctrl_center_map_btn->setObjectName("ctrl_center_map_btn");
        ctrl_center_map_btn->setMinimumSize(QSize(0, 30));
        ctrl_center_map_btn->setStyleSheet(QString::fromUtf8("background-color: #152230; color: #00e5ff; border: 1px solid #1f364d; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));

        tab2Layout->addWidget(ctrl_center_map_btn);

        tab2Spacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        tab2Layout->addItem(tab2Spacer);

        tab_widget_left->addTab(tab_2, QString());
        console_label_static = new QLabel(centralwidget);
        console_label_static->setObjectName("console_label_static");
        console_label_static->setGeometry(QRect(356, 760, 101, 25));
        console_label_static->setMinimumSize(QSize(0, 25));
        console_label_static->setMaximumSize(QSize(16777215, 25));
        console_label_static->setAutoFillBackground(false);
        console_label_static->setStyleSheet(QString::fromUtf8("background-color: #151b22; color: #78909c; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; border: 1px solid #233446; border-right: none; border-radius: 2px;"));
        console_label_static->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        console_label_static->setMargin(5);
        console_text = new QLabel(centralwidget);
        console_text->setObjectName("console_text");
        console_text->setGeometry(QRect(462, 760, 985, 25));
        console_text->setMinimumSize(QSize(0, 25));
        console_text->setMaximumSize(QSize(16777215, 25));
        console_text->setAutoFillBackground(false);
        console_text->setStyleSheet(QString::fromUtf8("background-color: #0d1217; color: #00ffaa; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; border: 1px solid #233446; border-radius: 2px;"));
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
        pid_tab = new QWidget();
        pid_tab->setObjectName("pid_tab");
        pidTabLayout = new QVBoxLayout(pid_tab);
        pidTabLayout->setSpacing(0);
        pidTabLayout->setObjectName("pidTabLayout");
        pidTabLayout->setContentsMargins(0, 0, 0, 0);
        pid_config_fr = new pid_config_widget(pid_tab);
        pid_config_fr->setObjectName("pid_config_fr");
        pid_config_fr->setFrameShape(QFrame::Shape::NoFrame);
        pid_config_fr->setFrameShadow(QFrame::Shadow::Plain);

        pidTabLayout->addWidget(pid_config_fr);

        tab_widget_right->addTab(pid_tab, QString());
        battery_tab = new QWidget();
        battery_tab->setObjectName("battery_tab");
        batteryTabLayout = new QVBoxLayout(battery_tab);
        batteryTabLayout->setSpacing(0);
        batteryTabLayout->setObjectName("batteryTabLayout");
        batteryTabLayout->setContentsMargins(0, 0, 0, 0);
        battery_graph_fr = new battery_graph_widget(battery_tab);
        battery_graph_fr->setObjectName("battery_graph_fr");
        battery_graph_fr->setFrameShape(QFrame::Shape::NoFrame);
        battery_graph_fr->setFrameShadow(QFrame::Shadow::Plain);

        batteryTabLayout->addWidget(battery_graph_fr);

        tab_widget_right->addTab(battery_tab, QString());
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
        menuPidTuning = new QMenu(menubar);
        menuPidTuning->setObjectName("menuPidTuning");
        menuBattery = new QMenu(menubar);
        menuBattery->setObjectName("menuBattery");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuSearchRc->menuAction());
        menubar->addAction(menuCloseConnection->menuAction());
        menubar->addAction(menuSettings->menuAction());
        menubar->addAction(menuPidTuning->menuAction());
        menubar->addAction(menuBattery->menuAction());

        retranslateUi(MainWindow);

        tab_widget_left->setCurrentIndex(0);
        tab_widget_right->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "TACTICAL UAV GROUND CONTROL STATION // GCS-10", nullptr));
        tab_widget_left->setTabText(tab_widget_left->indexOf(tab), QCoreApplication::translate("MainWindow", "Plane data", nullptr));
        ctrl_hdr_conn->setText(QCoreApplication::translate("MainWindow", "// CONTROLLER UART LINK //", nullptr));
        ctrl_refresh_btn->setText(QCoreApplication::translate("MainWindow", "\342\237\263", nullptr));
#if QT_CONFIG(tooltip)
        ctrl_refresh_btn->setToolTip(QCoreApplication::translate("MainWindow", "Refresh COM Ports", nullptr));
#endif // QT_CONFIG(tooltip)
        ctrl_connect_btn->setText(QCoreApplication::translate("MainWindow", "CONNECT", nullptr));
        ctrl_status_lbl->setText(QCoreApplication::translate("MainWindow", "STATUS: LISTENING ON MAIN UART", nullptr));
        ctrl_hdr_pos->setText(QCoreApplication::translate("MainWindow", "// OPERATOR LOCATION (GPS) //", nullptr));
        lbl_ctrl_lat_title->setText(QCoreApplication::translate("MainWindow", "LATITUDE", nullptr));
        ctrl_lat_val->setText(QCoreApplication::translate("MainWindow", "45.815000\302\260 N", nullptr));
        lbl_ctrl_lon_title->setText(QCoreApplication::translate("MainWindow", "LONGITUDE", nullptr));
        ctrl_lon_val->setText(QCoreApplication::translate("MainWindow", "15.981900\302\260 E", nullptr));
        lbl_ctrl_alt_title->setText(QCoreApplication::translate("MainWindow", "ALTITUDE", nullptr));
        ctrl_alt_val->setText(QCoreApplication::translate("MainWindow", "135.0 m MSL", nullptr));
        ctrl_hdr_los->setText(QCoreApplication::translate("MainWindow", "// LINE OF SIGHT (LOS) TRACKING //", nullptr));
        lbl_dist_title->setText(QCoreApplication::translate("MainWindow", "PLANE RANGE", nullptr));
        ctrl_plane_dist_val->setText(QCoreApplication::translate("MainWindow", "0.00 m", nullptr));
        lbl_az_title->setText(QCoreApplication::translate("MainWindow", "ANTENNA AZIMUTH", nullptr));
        ctrl_azimuth_val->setText(QCoreApplication::translate("MainWindow", "000\302\260 (N)", nullptr));
        lbl_rssi_title->setText(QCoreApplication::translate("MainWindow", "RADIO LINK", nullptr));
        ctrl_rssi_val->setText(QCoreApplication::translate("MainWindow", "-65 dBm (SNR 10dB)", nullptr));
        ctrl_center_map_btn->setText(QCoreApplication::translate("MainWindow", "\342\214\226 CENTER MAP ON OPERATOR", nullptr));
        tab_widget_left->setTabText(tab_widget_left->indexOf(tab_2), QCoreApplication::translate("MainWindow", "Controller data", nullptr));
        console_label_static->setText(QCoreApplication::translate("MainWindow", "Console output:", nullptr));
        console_text->setText(QString());
        tab_widget_right->setTabText(tab_widget_right->indexOf(map_tab), QCoreApplication::translate("MainWindow", "Waypoint Map", nullptr));
        tab_widget_right->setTabText(tab_widget_right->indexOf(plane_rot_tab), QCoreApplication::translate("MainWindow", "Plane Rotation", nullptr));
        tab_widget_right->setTabText(tab_widget_right->indexOf(pid_tab), QCoreApplication::translate("MainWindow", "PID & Actuators", nullptr));
        tab_widget_right->setTabText(tab_widget_right->indexOf(battery_tab), QCoreApplication::translate("MainWindow", "Battery & Power", nullptr));
        menuSearchRc->setTitle(QCoreApplication::translate("MainWindow", "Search RC", nullptr));
        menuCloseConnection->setTitle(QCoreApplication::translate("MainWindow", "Close connection", nullptr));
        menuSettings->setTitle(QCoreApplication::translate("MainWindow", "Settings", nullptr));
        menuPidTuning->setTitle(QCoreApplication::translate("MainWindow", "PID Tuning", nullptr));
        menuBattery->setTitle(QCoreApplication::translate("MainWindow", "Battery & Power", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

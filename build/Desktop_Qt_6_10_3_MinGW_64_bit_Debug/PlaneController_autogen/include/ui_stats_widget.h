/********************************************************************************
** Form generated from reading UI file 'stats_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATS_WIDGET_H
#define UI_STATS_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_stats_widget
{
public:
    QVBoxLayout *mainLayout;
    QLabel *plane_callsign_label;
    QFrame *box_accel;
    QVBoxLayout *box_accel_layout;
    QLabel *hdr_accel;
    QHBoxLayout *layout_accel;
    QLabel *accel_x;
    QLabel *accel_y;
    QLabel *accel_z;
    QFrame *box_vel;
    QVBoxLayout *box_vel_layout;
    QLabel *hdr_speed;
    QHBoxLayout *layout_speed;
    QLabel *speed_x;
    QLabel *speed_y;
    QLabel *speed_z;
    QFrame *box_gyro;
    QVBoxLayout *box_gyro_layout;
    QLabel *hdr_gyro;
    QHBoxLayout *layout_gyro;
    QLabel *gyro_x;
    QLabel *gyro_y;
    QLabel *gyro_z;
    QFrame *box_env;
    QVBoxLayout *box_env_layout;
    QLabel *hdr_env;
    QHBoxLayout *layout_env;
    QLabel *temp_val;
    QLabel *alt_val;
    QLabel *press_val;
    QFrame *box_bat;
    QVBoxLayout *box_bat_layout;
    QLabel *hdr_bat;
    QHBoxLayout *layout_bat;
    QLabel *vbat_val;
    QLabel *ibat_val;
    QLabel *pbat_val;
    QFrame *box_solar;
    QVBoxLayout *box_solar_layout;
    QLabel *hdr_solar;
    QHBoxLayout *layout_solar;
    QLabel *vsolar_val;
    QLabel *isolar_val;
    QLabel *psolar_val;

    void setupUi(QFrame *stats_widget)
    {
        if (stats_widget->objectName().isEmpty())
            stats_widget->setObjectName("stats_widget");
        stats_widget->resize(330, 485);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(1);
        sizePolicy.setHeightForWidth(stats_widget->sizePolicy().hasHeightForWidth());
        stats_widget->setSizePolicy(sizePolicy);
        stats_widget->setMinimumSize(QSize(324, 465));
        stats_widget->setMaximumSize(QSize(330, 500));
        stats_widget->setStyleSheet(QString::fromUtf8("QFrame#stats_widget {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"QFrame.categoryBox {\n"
"    background-color: #0c1016;\n"
"    border: 1px solid #1c2738;\n"
"    border-radius: 4px;\n"
"}\n"
"QFrame.categoryBox:hover {\n"
"    border: 1px solid #283a50;\n"
"}\n"
"QLabel.sectionHeader {\n"
"    color: #00e676;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 10px;\n"
"    font-weight: bold;\n"
"    letter-spacing: 0.5px;\n"
"    padding-left: 2px;\n"
"}\n"
"QLabel.fieldBox {\n"
"    background-color: #090c10;\n"
"    color: #00ffaa;\n"
"    border: 1px solid #1c2736;\n"
"    border-radius: 3px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 12px;\n"
"    font-weight: bold;\n"
"}\n"
"QLabel.fieldBox:hover {\n"
"    border: 1px solid #00e676;\n"
"    background-color: #0e141c;\n"
"}"));
        mainLayout = new QVBoxLayout(stats_widget);
        mainLayout->setSpacing(5);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(2, 2, 2, 2);
        plane_callsign_label = new QLabel(stats_widget);
        plane_callsign_label->setObjectName("plane_callsign_label");
        plane_callsign_label->setMinimumSize(QSize(0, 25));
        plane_callsign_label->setMaximumSize(QSize(16777215, 25));
        plane_callsign_label->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #ff9100; border: 1px solid #283749; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; padding: 2px 4px;"));
        plane_callsign_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        mainLayout->addWidget(plane_callsign_label);

        box_accel = new QFrame(stats_widget);
        box_accel->setObjectName("box_accel");
        sizePolicy.setHeightForWidth(box_accel->sizePolicy().hasHeightForWidth());
        box_accel->setSizePolicy(sizePolicy);
        box_accel_layout = new QVBoxLayout(box_accel);
        box_accel_layout->setSpacing(3);
        box_accel_layout->setObjectName("box_accel_layout");
        box_accel_layout->setContentsMargins(6, 5, 6, 5);
        hdr_accel = new QLabel(box_accel);
        hdr_accel->setObjectName("hdr_accel");

        box_accel_layout->addWidget(hdr_accel);

        layout_accel = new QHBoxLayout();
        layout_accel->setSpacing(4);
        layout_accel->setObjectName("layout_accel");
        accel_x = new QLabel(box_accel);
        accel_x->setObjectName("accel_x");
        accel_x->setMinimumSize(QSize(0, 30));
        accel_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_x);

        accel_y = new QLabel(box_accel);
        accel_y->setObjectName("accel_y");
        accel_y->setMinimumSize(QSize(0, 30));
        accel_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_y);

        accel_z = new QLabel(box_accel);
        accel_z->setObjectName("accel_z");
        accel_z->setMinimumSize(QSize(0, 30));
        accel_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_z);


        box_accel_layout->addLayout(layout_accel);


        mainLayout->addWidget(box_accel);

        box_vel = new QFrame(stats_widget);
        box_vel->setObjectName("box_vel");
        sizePolicy.setHeightForWidth(box_vel->sizePolicy().hasHeightForWidth());
        box_vel->setSizePolicy(sizePolicy);
        box_vel_layout = new QVBoxLayout(box_vel);
        box_vel_layout->setSpacing(3);
        box_vel_layout->setObjectName("box_vel_layout");
        box_vel_layout->setContentsMargins(6, 5, 6, 5);
        hdr_speed = new QLabel(box_vel);
        hdr_speed->setObjectName("hdr_speed");

        box_vel_layout->addWidget(hdr_speed);

        layout_speed = new QHBoxLayout();
        layout_speed->setSpacing(4);
        layout_speed->setObjectName("layout_speed");
        speed_x = new QLabel(box_vel);
        speed_x->setObjectName("speed_x");
        speed_x->setMinimumSize(QSize(0, 30));
        speed_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_x);

        speed_y = new QLabel(box_vel);
        speed_y->setObjectName("speed_y");
        speed_y->setMinimumSize(QSize(0, 30));
        speed_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_y);

        speed_z = new QLabel(box_vel);
        speed_z->setObjectName("speed_z");
        speed_z->setMinimumSize(QSize(0, 30));
        speed_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_z);


        box_vel_layout->addLayout(layout_speed);


        mainLayout->addWidget(box_vel);

        box_gyro = new QFrame(stats_widget);
        box_gyro->setObjectName("box_gyro");
        sizePolicy.setHeightForWidth(box_gyro->sizePolicy().hasHeightForWidth());
        box_gyro->setSizePolicy(sizePolicy);
        box_gyro_layout = new QVBoxLayout(box_gyro);
        box_gyro_layout->setSpacing(3);
        box_gyro_layout->setObjectName("box_gyro_layout");
        box_gyro_layout->setContentsMargins(6, 5, 6, 5);
        hdr_gyro = new QLabel(box_gyro);
        hdr_gyro->setObjectName("hdr_gyro");

        box_gyro_layout->addWidget(hdr_gyro);

        layout_gyro = new QHBoxLayout();
        layout_gyro->setSpacing(4);
        layout_gyro->setObjectName("layout_gyro");
        gyro_x = new QLabel(box_gyro);
        gyro_x->setObjectName("gyro_x");
        gyro_x->setMinimumSize(QSize(0, 30));
        gyro_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_x);

        gyro_y = new QLabel(box_gyro);
        gyro_y->setObjectName("gyro_y");
        gyro_y->setMinimumSize(QSize(0, 30));
        gyro_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_y);

        gyro_z = new QLabel(box_gyro);
        gyro_z->setObjectName("gyro_z");
        gyro_z->setMinimumSize(QSize(0, 30));
        gyro_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_z);


        box_gyro_layout->addLayout(layout_gyro);


        mainLayout->addWidget(box_gyro);

        box_env = new QFrame(stats_widget);
        box_env->setObjectName("box_env");
        sizePolicy.setHeightForWidth(box_env->sizePolicy().hasHeightForWidth());
        box_env->setSizePolicy(sizePolicy);
        box_env_layout = new QVBoxLayout(box_env);
        box_env_layout->setSpacing(3);
        box_env_layout->setObjectName("box_env_layout");
        box_env_layout->setContentsMargins(6, 5, 6, 5);
        hdr_env = new QLabel(box_env);
        hdr_env->setObjectName("hdr_env");

        box_env_layout->addWidget(hdr_env);

        layout_env = new QHBoxLayout();
        layout_env->setSpacing(4);
        layout_env->setObjectName("layout_env");
        temp_val = new QLabel(box_env);
        temp_val->setObjectName("temp_val");
        temp_val->setMinimumSize(QSize(0, 30));
        temp_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(temp_val);

        alt_val = new QLabel(box_env);
        alt_val->setObjectName("alt_val");
        alt_val->setMinimumSize(QSize(0, 30));
        alt_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(alt_val);

        press_val = new QLabel(box_env);
        press_val->setObjectName("press_val");
        press_val->setMinimumSize(QSize(0, 30));
        press_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(press_val);


        box_env_layout->addLayout(layout_env);


        mainLayout->addWidget(box_env);

        box_bat = new QFrame(stats_widget);
        box_bat->setObjectName("box_bat");
        sizePolicy.setHeightForWidth(box_bat->sizePolicy().hasHeightForWidth());
        box_bat->setSizePolicy(sizePolicy);
        box_bat_layout = new QVBoxLayout(box_bat);
        box_bat_layout->setSpacing(3);
        box_bat_layout->setObjectName("box_bat_layout");
        box_bat_layout->setContentsMargins(6, 5, 6, 5);
        hdr_bat = new QLabel(box_bat);
        hdr_bat->setObjectName("hdr_bat");

        box_bat_layout->addWidget(hdr_bat);

        layout_bat = new QHBoxLayout();
        layout_bat->setSpacing(4);
        layout_bat->setObjectName("layout_bat");
        vbat_val = new QLabel(box_bat);
        vbat_val->setObjectName("vbat_val");
        vbat_val->setMinimumSize(QSize(0, 30));
        vbat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(vbat_val);

        ibat_val = new QLabel(box_bat);
        ibat_val->setObjectName("ibat_val");
        ibat_val->setMinimumSize(QSize(0, 30));
        ibat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(ibat_val);

        pbat_val = new QLabel(box_bat);
        pbat_val->setObjectName("pbat_val");
        pbat_val->setMinimumSize(QSize(0, 30));
        pbat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(pbat_val);


        box_bat_layout->addLayout(layout_bat);


        mainLayout->addWidget(box_bat);

        box_solar = new QFrame(stats_widget);
        box_solar->setObjectName("box_solar");
        sizePolicy.setHeightForWidth(box_solar->sizePolicy().hasHeightForWidth());
        box_solar->setSizePolicy(sizePolicy);
        box_solar_layout = new QVBoxLayout(box_solar);
        box_solar_layout->setSpacing(3);
        box_solar_layout->setObjectName("box_solar_layout");
        box_solar_layout->setContentsMargins(6, 5, 6, 5);
        hdr_solar = new QLabel(box_solar);
        hdr_solar->setObjectName("hdr_solar");

        box_solar_layout->addWidget(hdr_solar);

        layout_solar = new QHBoxLayout();
        layout_solar->setSpacing(4);
        layout_solar->setObjectName("layout_solar");
        vsolar_val = new QLabel(box_solar);
        vsolar_val->setObjectName("vsolar_val");
        vsolar_val->setMinimumSize(QSize(0, 30));
        vsolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(vsolar_val);

        isolar_val = new QLabel(box_solar);
        isolar_val->setObjectName("isolar_val");
        isolar_val->setMinimumSize(QSize(0, 30));
        isolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(isolar_val);

        psolar_val = new QLabel(box_solar);
        psolar_val->setObjectName("psolar_val");
        psolar_val->setMinimumSize(QSize(0, 30));
        psolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(psolar_val);


        box_solar_layout->addLayout(layout_solar);


        mainLayout->addWidget(box_solar);


        retranslateUi(stats_widget);

        QMetaObject::connectSlotsByName(stats_widget);
    } // setupUi

    void retranslateUi(QFrame *stats_widget)
    {
        stats_widget->setWindowTitle(QCoreApplication::translate("stats_widget", "Sensor Telemetry", nullptr));
        plane_callsign_label->setText(QCoreApplication::translate("stats_widget", "CALLSIGN: UNKNOWN", nullptr));
        box_accel->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_accel->setText(QCoreApplication::translate("stats_widget", "// ACCELERATION (m/s\302\262)", nullptr));
        hdr_accel->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        accel_x->setText(QCoreApplication::translate("stats_widget", "X: N/A", nullptr));
        accel_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        accel_y->setText(QCoreApplication::translate("stats_widget", "Y: N/A", nullptr));
        accel_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        accel_z->setText(QCoreApplication::translate("stats_widget", "Z: N/A", nullptr));
        accel_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        box_vel->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_speed->setText(QCoreApplication::translate("stats_widget", "// VELOCITY (m/s)", nullptr));
        hdr_speed->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        speed_x->setText(QCoreApplication::translate("stats_widget", "X: N/A", nullptr));
        speed_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        speed_y->setText(QCoreApplication::translate("stats_widget", "Y: N/A", nullptr));
        speed_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        speed_z->setText(QCoreApplication::translate("stats_widget", "Z: N/A", nullptr));
        speed_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        box_gyro->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_gyro->setText(QCoreApplication::translate("stats_widget", "// GYROSCOPE (deg)", nullptr));
        hdr_gyro->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        gyro_x->setText(QCoreApplication::translate("stats_widget", "X: N/A", nullptr));
        gyro_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        gyro_y->setText(QCoreApplication::translate("stats_widget", "Y: N/A", nullptr));
        gyro_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        gyro_z->setText(QCoreApplication::translate("stats_widget", "Z: N/A", nullptr));
        gyro_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        box_env->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_env->setText(QCoreApplication::translate("stats_widget", "// ENVIRONMENT", nullptr));
        hdr_env->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        temp_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        temp_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        alt_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        alt_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        press_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        press_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        box_bat->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_bat->setText(QCoreApplication::translate("stats_widget", "// BATTERY POWER", nullptr));
        hdr_bat->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        vbat_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        vbat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        ibat_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        ibat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        pbat_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        pbat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        box_solar->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "categoryBox", nullptr)));
        hdr_solar->setText(QCoreApplication::translate("stats_widget", "// SOLAR POWER", nullptr));
        hdr_solar->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        vsolar_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        vsolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        isolar_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        isolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        psolar_val->setText(QCoreApplication::translate("stats_widget", "N/A", nullptr));
        psolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
    } // retranslateUi

};

namespace Ui {
    class stats_widget: public Ui_stats_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATS_WIDGET_H

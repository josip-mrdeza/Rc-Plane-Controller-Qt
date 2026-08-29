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
    QLabel *hdr_accel;
    QHBoxLayout *layout_accel;
    QLabel *accel_x;
    QLabel *accel_y;
    QLabel *accel_z;
    QLabel *hdr_speed;
    QHBoxLayout *layout_speed;
    QLabel *speed_x;
    QLabel *speed_y;
    QLabel *speed_z;
    QLabel *hdr_gyro;
    QHBoxLayout *layout_gyro;
    QLabel *gyro_x;
    QLabel *gyro_y;
    QLabel *gyro_z;
    QLabel *hdr_env;
    QHBoxLayout *layout_env;
    QLabel *temp_val;
    QLabel *alt_val;
    QLabel *press_val;
    QLabel *hdr_bat;
    QHBoxLayout *layout_bat;
    QLabel *vbat_val;
    QLabel *ibat_val;
    QLabel *pbat_val;
    QLabel *hdr_solar;
    QHBoxLayout *layout_solar;
    QLabel *vsolar_val;
    QLabel *isolar_val;
    QLabel *psolar_val;

    void setupUi(QFrame *stats_widget)
    {
        if (stats_widget->objectName().isEmpty())
            stats_widget->setObjectName("stats_widget");
        stats_widget->resize(330, 400);
        stats_widget->setMinimumSize(QSize(330, 400));
        stats_widget->setMaximumSize(QSize(330, 410));
        stats_widget->setStyleSheet(QString::fromUtf8("QFrame#stats_widget {\n"
"    background-color: #0c1015;\n"
"    border: 1px solid #202c3c;\n"
"    border-radius: 4px;\n"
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
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"    padding: 3px 2px;\n"
"}\n"
"QLabel.fieldBox:hover {\n"
"    border: 1px solid #00e676;\n"
"    background-color: #0e141c;\n"
"}"));
        mainLayout = new QVBoxLayout(stats_widget);
        mainLayout->setSpacing(4);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(8, 6, 8, 6);
        hdr_accel = new QLabel(stats_widget);
        hdr_accel->setObjectName("hdr_accel");

        mainLayout->addWidget(hdr_accel);

        layout_accel = new QHBoxLayout();
        layout_accel->setSpacing(4);
        layout_accel->setObjectName("layout_accel");
        accel_x = new QLabel(stats_widget);
        accel_x->setObjectName("accel_x");
        accel_x->setMinimumSize(QSize(0, 26));
        accel_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_x);

        accel_y = new QLabel(stats_widget);
        accel_y->setObjectName("accel_y");
        accel_y->setMinimumSize(QSize(0, 26));
        accel_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_y);

        accel_z = new QLabel(stats_widget);
        accel_z->setObjectName("accel_z");
        accel_z->setMinimumSize(QSize(0, 26));
        accel_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_accel->addWidget(accel_z);


        mainLayout->addLayout(layout_accel);

        hdr_speed = new QLabel(stats_widget);
        hdr_speed->setObjectName("hdr_speed");

        mainLayout->addWidget(hdr_speed);

        layout_speed = new QHBoxLayout();
        layout_speed->setSpacing(4);
        layout_speed->setObjectName("layout_speed");
        speed_x = new QLabel(stats_widget);
        speed_x->setObjectName("speed_x");
        speed_x->setMinimumSize(QSize(0, 26));
        speed_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_x);

        speed_y = new QLabel(stats_widget);
        speed_y->setObjectName("speed_y");
        speed_y->setMinimumSize(QSize(0, 26));
        speed_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_y);

        speed_z = new QLabel(stats_widget);
        speed_z->setObjectName("speed_z");
        speed_z->setMinimumSize(QSize(0, 26));
        speed_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_speed->addWidget(speed_z);


        mainLayout->addLayout(layout_speed);

        hdr_gyro = new QLabel(stats_widget);
        hdr_gyro->setObjectName("hdr_gyro");

        mainLayout->addWidget(hdr_gyro);

        layout_gyro = new QHBoxLayout();
        layout_gyro->setSpacing(4);
        layout_gyro->setObjectName("layout_gyro");
        gyro_x = new QLabel(stats_widget);
        gyro_x->setObjectName("gyro_x");
        gyro_x->setMinimumSize(QSize(0, 26));
        gyro_x->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_x);

        gyro_y = new QLabel(stats_widget);
        gyro_y->setObjectName("gyro_y");
        gyro_y->setMinimumSize(QSize(0, 26));
        gyro_y->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_y);

        gyro_z = new QLabel(stats_widget);
        gyro_z->setObjectName("gyro_z");
        gyro_z->setMinimumSize(QSize(0, 26));
        gyro_z->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_gyro->addWidget(gyro_z);


        mainLayout->addLayout(layout_gyro);

        hdr_env = new QLabel(stats_widget);
        hdr_env->setObjectName("hdr_env");

        mainLayout->addWidget(hdr_env);

        layout_env = new QHBoxLayout();
        layout_env->setSpacing(4);
        layout_env->setObjectName("layout_env");
        temp_val = new QLabel(stats_widget);
        temp_val->setObjectName("temp_val");
        temp_val->setMinimumSize(QSize(0, 26));
        temp_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(temp_val);

        alt_val = new QLabel(stats_widget);
        alt_val->setObjectName("alt_val");
        alt_val->setMinimumSize(QSize(0, 26));
        alt_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(alt_val);

        press_val = new QLabel(stats_widget);
        press_val->setObjectName("press_val");
        press_val->setMinimumSize(QSize(0, 26));
        press_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_env->addWidget(press_val);


        mainLayout->addLayout(layout_env);

        hdr_bat = new QLabel(stats_widget);
        hdr_bat->setObjectName("hdr_bat");

        mainLayout->addWidget(hdr_bat);

        layout_bat = new QHBoxLayout();
        layout_bat->setSpacing(4);
        layout_bat->setObjectName("layout_bat");
        vbat_val = new QLabel(stats_widget);
        vbat_val->setObjectName("vbat_val");
        vbat_val->setMinimumSize(QSize(0, 26));
        vbat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(vbat_val);

        ibat_val = new QLabel(stats_widget);
        ibat_val->setObjectName("ibat_val");
        ibat_val->setMinimumSize(QSize(0, 26));
        ibat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(ibat_val);

        pbat_val = new QLabel(stats_widget);
        pbat_val->setObjectName("pbat_val");
        pbat_val->setMinimumSize(QSize(0, 26));
        pbat_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_bat->addWidget(pbat_val);


        mainLayout->addLayout(layout_bat);

        hdr_solar = new QLabel(stats_widget);
        hdr_solar->setObjectName("hdr_solar");

        mainLayout->addWidget(hdr_solar);

        layout_solar = new QHBoxLayout();
        layout_solar->setSpacing(4);
        layout_solar->setObjectName("layout_solar");
        vsolar_val = new QLabel(stats_widget);
        vsolar_val->setObjectName("vsolar_val");
        vsolar_val->setMinimumSize(QSize(0, 26));
        vsolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(vsolar_val);

        isolar_val = new QLabel(stats_widget);
        isolar_val->setObjectName("isolar_val");
        isolar_val->setMinimumSize(QSize(0, 26));
        isolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(isolar_val);

        psolar_val = new QLabel(stats_widget);
        psolar_val->setObjectName("psolar_val");
        psolar_val->setMinimumSize(QSize(0, 26));
        psolar_val->setAlignment(Qt::AlignmentFlag::AlignCenter);

        layout_solar->addWidget(psolar_val);


        mainLayout->addLayout(layout_solar);


        retranslateUi(stats_widget);

        QMetaObject::connectSlotsByName(stats_widget);
    } // setupUi

    void retranslateUi(QFrame *stats_widget)
    {
        stats_widget->setWindowTitle(QCoreApplication::translate("stats_widget", "Sensor Telemetry", nullptr));
        hdr_accel->setText(QCoreApplication::translate("stats_widget", "// ACCELERATION (m/s\302\262)", nullptr));
        hdr_accel->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        accel_x->setText(QCoreApplication::translate("stats_widget", "X: 0.00", nullptr));
        accel_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        accel_y->setText(QCoreApplication::translate("stats_widget", "Y: 0.00", nullptr));
        accel_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        accel_z->setText(QCoreApplication::translate("stats_widget", "Z: 0.00", nullptr));
        accel_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        hdr_speed->setText(QCoreApplication::translate("stats_widget", "// VELOCITY (m/s)", nullptr));
        hdr_speed->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        speed_x->setText(QCoreApplication::translate("stats_widget", "X: 0.00", nullptr));
        speed_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        speed_y->setText(QCoreApplication::translate("stats_widget", "Y: 0.00", nullptr));
        speed_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        speed_z->setText(QCoreApplication::translate("stats_widget", "Z: 0.00", nullptr));
        speed_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        hdr_gyro->setText(QCoreApplication::translate("stats_widget", "// GYROSCOPE (deg)", nullptr));
        hdr_gyro->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        gyro_x->setText(QCoreApplication::translate("stats_widget", "X: 0.00", nullptr));
        gyro_x->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        gyro_y->setText(QCoreApplication::translate("stats_widget", "Y: 0.00", nullptr));
        gyro_y->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        gyro_z->setText(QCoreApplication::translate("stats_widget", "Z: 0.00", nullptr));
        gyro_z->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        hdr_env->setText(QCoreApplication::translate("stats_widget", "// ENVIRONMENT", nullptr));
        hdr_env->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        temp_val->setText(QCoreApplication::translate("stats_widget", "0.00 \302\260C", nullptr));
        temp_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        alt_val->setText(QCoreApplication::translate("stats_widget", "0.00 m", nullptr));
        alt_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        press_val->setText(QCoreApplication::translate("stats_widget", "0.00 bar", nullptr));
        press_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        hdr_bat->setText(QCoreApplication::translate("stats_widget", "// BATTERY POWER", nullptr));
        hdr_bat->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        vbat_val->setText(QCoreApplication::translate("stats_widget", "14.800 V", nullptr));
        vbat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        ibat_val->setText(QCoreApplication::translate("stats_widget", "1.000 A", nullptr));
        ibat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        pbat_val->setText(QCoreApplication::translate("stats_widget", "14.80 W", nullptr));
        pbat_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        hdr_solar->setText(QCoreApplication::translate("stats_widget", "// SOLAR POWER", nullptr));
        hdr_solar->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "sectionHeader", nullptr)));
        vsolar_val->setText(QCoreApplication::translate("stats_widget", "11.900 V", nullptr));
        vsolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        isolar_val->setText(QCoreApplication::translate("stats_widget", "1.563 A", nullptr));
        isolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
        psolar_val->setText(QCoreApplication::translate("stats_widget", "18.60 W", nullptr));
        psolar_val->setProperty("class", QVariant(QCoreApplication::translate("stats_widget", "fieldBox", nullptr)));
    } // retranslateUi

};

namespace Ui {
    class stats_widget: public Ui_stats_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATS_WIDGET_H

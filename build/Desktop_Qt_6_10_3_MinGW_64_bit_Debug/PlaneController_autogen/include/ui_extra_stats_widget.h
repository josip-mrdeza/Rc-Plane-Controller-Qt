/********************************************************************************
** Form generated from reading UI file 'extra_stats_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EXTRA_STATS_WIDGET_H
#define UI_EXTRA_STATS_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>

QT_BEGIN_NAMESPACE

class Ui_extra_stats_widget
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *distance_value;
    QLabel *label_4;
    QLabel *bat_cap_value;
    QLabel *label_6;
    QLabel *solar_energy_value;
    QLabel *last_update_label;
    QLabel *last_update_value;
    QLabel *label_10;
    QLabel *stale_time_value;
    QLabel *label_12;
    QLabel *average_lag_value;

    void setupUi(QFrame *extra_stats_widget)
    {
        if (extra_stats_widget->objectName().isEmpty())
            extra_stats_widget->setObjectName("extra_stats_widget");
        extra_stats_widget->resize(330, 280);
        extra_stats_widget->setMinimumSize(QSize(330, 280));
        extra_stats_widget->setMaximumSize(QSize(330, 300));
        extra_stats_widget->setStyleSheet(QString::fromUtf8("QFrame#extra_stats_widget {\n"
"    background-color: #0c1015;\n"
"    border: 1px solid #202c3c;\n"
"    border-radius: 4px;\n"
"}"));
        gridLayout = new QGridLayout(extra_stats_widget);
        gridLayout->setSpacing(6);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(8, 8, 8, 8);
        label = new QLabel(extra_stats_widget);
        label->setObjectName("label");
        label->setMinimumSize(QSize(0, 32));
        label->setMaximumSize(QSize(165, 32));
        label->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        distance_value = new QLabel(extra_stats_widget);
        distance_value->setObjectName("distance_value");
        distance_value->setMinimumSize(QSize(0, 32));
        distance_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        distance_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(distance_value, 0, 1, 1, 1);

        label_4 = new QLabel(extra_stats_widget);
        label_4->setObjectName("label_4");
        label_4->setMinimumSize(QSize(0, 32));
        label_4->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label_4, 1, 0, 1, 1);

        bat_cap_value = new QLabel(extra_stats_widget);
        bat_cap_value->setObjectName("bat_cap_value");
        bat_cap_value->setMinimumSize(QSize(0, 32));
        bat_cap_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        bat_cap_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(bat_cap_value, 1, 1, 1, 1);

        label_6 = new QLabel(extra_stats_widget);
        label_6->setObjectName("label_6");
        label_6->setMinimumSize(QSize(0, 32));
        label_6->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        label_6->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        solar_energy_value = new QLabel(extra_stats_widget);
        solar_energy_value->setObjectName("solar_energy_value");
        solar_energy_value->setMinimumSize(QSize(0, 32));
        solar_energy_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        solar_energy_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(solar_energy_value, 2, 1, 1, 1);

        last_update_label = new QLabel(extra_stats_widget);
        last_update_label->setObjectName("last_update_label");
        last_update_label->setMinimumSize(QSize(0, 32));
        last_update_label->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        last_update_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(last_update_label, 3, 0, 1, 1);

        last_update_value = new QLabel(extra_stats_widget);
        last_update_value->setObjectName("last_update_value");
        last_update_value->setMinimumSize(QSize(0, 32));
        last_update_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        last_update_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(last_update_value, 3, 1, 1, 1);

        label_10 = new QLabel(extra_stats_widget);
        label_10->setObjectName("label_10");
        label_10->setMinimumSize(QSize(0, 32));
        label_10->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        label_10->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label_10, 4, 0, 1, 1);

        stale_time_value = new QLabel(extra_stats_widget);
        stale_time_value->setObjectName("stale_time_value");
        stale_time_value->setMinimumSize(QSize(0, 32));
        stale_time_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        stale_time_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(stale_time_value, 4, 1, 1, 1);

        label_12 = new QLabel(extra_stats_widget);
        label_12->setObjectName("label_12");
        label_12->setMinimumSize(QSize(0, 32));
        label_12->setStyleSheet(QString::fromUtf8("background-color: #141b24; color: #8fa3b7; border: 1px solid #233142; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 10px; font-weight: bold;"));
        label_12->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label_12, 5, 0, 1, 1);

        average_lag_value = new QLabel(extra_stats_widget);
        average_lag_value->setObjectName("average_lag_value");
        average_lag_value->setMinimumSize(QSize(0, 32));
        average_lag_value->setStyleSheet(QString::fromUtf8("background-color: #0b0f14; color: #00ffaa; border: 1px solid #1c2736; border-radius: 3px; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold;"));
        average_lag_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(average_lag_value, 5, 1, 1, 1);


        retranslateUi(extra_stats_widget);

        QMetaObject::connectSlotsByName(extra_stats_widget);
    } // setupUi

    void retranslateUi(QFrame *extra_stats_widget)
    {
        extra_stats_widget->setWindowTitle(QCoreApplication::translate("extra_stats_widget", "Mission Telemetry Stats", nullptr));
        label->setText(QCoreApplication::translate("extra_stats_widget", "DIST TRAVELLED", nullptr));
        distance_value->setText(QCoreApplication::translate("extra_stats_widget", "0 m", nullptr));
        label_4->setText(QCoreApplication::translate("extra_stats_widget", "BATTERY DRAINED", nullptr));
        bat_cap_value->setText(QCoreApplication::translate("extra_stats_widget", "0 J", nullptr));
        label_6->setText(QCoreApplication::translate("extra_stats_widget", "SOLAR HARVESTED", nullptr));
        solar_energy_value->setText(QCoreApplication::translate("extra_stats_widget", "0 J", nullptr));
        last_update_label->setText(QCoreApplication::translate("extra_stats_widget", "LAST TELEMETRY", nullptr));
        last_update_value->setText(QCoreApplication::translate("extra_stats_widget", "--:--:--", nullptr));
        label_10->setText(QCoreApplication::translate("extra_stats_widget", "DATA STALE AGE", nullptr));
        stale_time_value->setText(QCoreApplication::translate("extra_stats_widget", "0.00 s", nullptr));
        label_12->setText(QCoreApplication::translate("extra_stats_widget", "MAX PACKET LAG", nullptr));
        average_lag_value->setText(QCoreApplication::translate("extra_stats_widget", "0.00 ms", nullptr));
    } // retranslateUi

};

namespace Ui {
    class extra_stats_widget: public Ui_extra_stats_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EXTRA_STATS_WIDGET_H

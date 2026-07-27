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
    QLabel *label_9;
    QLabel *stale_time_value;
    QLabel *label_11;
    QLabel *average_lag_value;
    QLabel *throttle_label;
    QLabel *throttle_value;

    void setupUi(QFrame *extra_stats_widget)
    {
        if (extra_stats_widget->objectName().isEmpty())
            extra_stats_widget->setObjectName("extra_stats_widget");
        extra_stats_widget->resize(330, 280);
        extra_stats_widget->setMinimumSize(QSize(330, 280));
        extra_stats_widget->setMaximumSize(QSize(330, 300));
        gridLayout = new QGridLayout(extra_stats_widget);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(extra_stats_widget);
        label->setObjectName("label");
        label->setMinimumSize(QSize(0, 30));
        label->setMaximumSize(QSize(165, 30));
        label->setAutoFillBackground(false);
        label->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        label->setTextFormat(Qt::TextFormat::PlainText);
        label->setScaledContents(false);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label->setWordWrap(false);
        label->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        distance_value = new QLabel(extra_stats_widget);
        distance_value->setObjectName("distance_value");
        distance_value->setMinimumSize(QSize(0, 30));
        distance_value->setMaximumSize(QSize(16777215, 30));
        distance_value->setAutoFillBackground(false);
        distance_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        distance_value->setTextFormat(Qt::TextFormat::PlainText);
        distance_value->setScaledContents(false);
        distance_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        distance_value->setWordWrap(false);
        distance_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(distance_value, 0, 1, 1, 1);

        label_4 = new QLabel(extra_stats_widget);
        label_4->setObjectName("label_4");
        label_4->setMinimumSize(QSize(0, 30));
        label_4->setMaximumSize(QSize(16777215, 30));
        label_4->setAutoFillBackground(false);
        label_4->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        label_4->setTextFormat(Qt::TextFormat::PlainText);
        label_4->setScaledContents(false);
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_4->setWordWrap(false);
        label_4->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(label_4, 1, 0, 1, 1);

        bat_cap_value = new QLabel(extra_stats_widget);
        bat_cap_value->setObjectName("bat_cap_value");
        bat_cap_value->setMinimumSize(QSize(0, 30));
        bat_cap_value->setMaximumSize(QSize(16777215, 30));
        bat_cap_value->setAutoFillBackground(false);
        bat_cap_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        bat_cap_value->setTextFormat(Qt::TextFormat::PlainText);
        bat_cap_value->setScaledContents(false);
        bat_cap_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        bat_cap_value->setWordWrap(false);
        bat_cap_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(bat_cap_value, 1, 1, 1, 1);

        label_6 = new QLabel(extra_stats_widget);
        label_6->setObjectName("label_6");
        label_6->setMinimumSize(QSize(0, 30));
        label_6->setMaximumSize(QSize(16777215, 30));
        label_6->setAutoFillBackground(false);
        label_6->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        label_6->setTextFormat(Qt::TextFormat::PlainText);
        label_6->setScaledContents(false);
        label_6->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_6->setWordWrap(false);
        label_6->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        solar_energy_value = new QLabel(extra_stats_widget);
        solar_energy_value->setObjectName("solar_energy_value");
        solar_energy_value->setMinimumSize(QSize(0, 30));
        solar_energy_value->setMaximumSize(QSize(16777215, 30));
        solar_energy_value->setAutoFillBackground(false);
        solar_energy_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        solar_energy_value->setTextFormat(Qt::TextFormat::PlainText);
        solar_energy_value->setScaledContents(false);
        solar_energy_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        solar_energy_value->setWordWrap(false);
        solar_energy_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(solar_energy_value, 2, 1, 1, 1);

        last_update_label = new QLabel(extra_stats_widget);
        last_update_label->setObjectName("last_update_label");
        last_update_label->setMinimumSize(QSize(0, 30));
        last_update_label->setMaximumSize(QSize(16777215, 30));
        last_update_label->setAutoFillBackground(false);
        last_update_label->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        last_update_label->setTextFormat(Qt::TextFormat::PlainText);
        last_update_label->setScaledContents(false);
        last_update_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        last_update_label->setWordWrap(false);
        last_update_label->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(last_update_label, 3, 0, 1, 1);

        last_update_value = new QLabel(extra_stats_widget);
        last_update_value->setObjectName("last_update_value");
        last_update_value->setMinimumSize(QSize(0, 30));
        last_update_value->setMaximumSize(QSize(16777215, 30));
        last_update_value->setAutoFillBackground(false);
        last_update_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        last_update_value->setTextFormat(Qt::TextFormat::PlainText);
        last_update_value->setScaledContents(false);
        last_update_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        last_update_value->setWordWrap(false);
        last_update_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(last_update_value, 3, 1, 1, 1);

        label_9 = new QLabel(extra_stats_widget);
        label_9->setObjectName("label_9");
        label_9->setMinimumSize(QSize(0, 30));
        label_9->setMaximumSize(QSize(16777215, 30));
        label_9->setAutoFillBackground(false);
        label_9->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        label_9->setTextFormat(Qt::TextFormat::PlainText);
        label_9->setScaledContents(false);
        label_9->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_9->setWordWrap(false);
        label_9->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(label_9, 4, 0, 1, 1);

        stale_time_value = new QLabel(extra_stats_widget);
        stale_time_value->setObjectName("stale_time_value");
        stale_time_value->setMinimumSize(QSize(0, 30));
        stale_time_value->setMaximumSize(QSize(16777215, 30));
        stale_time_value->setAutoFillBackground(false);
        stale_time_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        stale_time_value->setTextFormat(Qt::TextFormat::PlainText);
        stale_time_value->setScaledContents(false);
        stale_time_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        stale_time_value->setWordWrap(false);
        stale_time_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(stale_time_value, 4, 1, 1, 1);

        label_11 = new QLabel(extra_stats_widget);
        label_11->setObjectName("label_11");
        label_11->setMinimumSize(QSize(0, 30));
        label_11->setMaximumSize(QSize(16777215, 30));
        label_11->setAutoFillBackground(false);
        label_11->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        label_11->setTextFormat(Qt::TextFormat::PlainText);
        label_11->setScaledContents(false);
        label_11->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_11->setWordWrap(false);
        label_11->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(label_11, 5, 0, 1, 1);

        average_lag_value = new QLabel(extra_stats_widget);
        average_lag_value->setObjectName("average_lag_value");
        average_lag_value->setMinimumSize(QSize(0, 30));
        average_lag_value->setMaximumSize(QSize(16777215, 30));
        average_lag_value->setAutoFillBackground(false);
        average_lag_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        average_lag_value->setTextFormat(Qt::TextFormat::PlainText);
        average_lag_value->setScaledContents(false);
        average_lag_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        average_lag_value->setWordWrap(false);
        average_lag_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(average_lag_value, 5, 1, 1, 1);

        throttle_label = new QLabel(extra_stats_widget);
        throttle_label->setObjectName("throttle_label");
        throttle_label->setMinimumSize(QSize(0, 30));
        throttle_label->setMaximumSize(QSize(16777215, 30));
        throttle_label->setAutoFillBackground(false);
        throttle_label->setStyleSheet(QString::fromUtf8("background:rgb(55,55,55);border-radius:5px"));
        throttle_label->setTextFormat(Qt::TextFormat::PlainText);
        throttle_label->setScaledContents(false);
        throttle_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        throttle_label->setWordWrap(false);
        throttle_label->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(throttle_label, 6, 0, 1, 1);

        throttle_value = new QLabel(extra_stats_widget);
        throttle_value->setObjectName("throttle_value");
        throttle_value->setMinimumSize(QSize(0, 30));
        throttle_value->setMaximumSize(QSize(16777215, 30));
        throttle_value->setAutoFillBackground(false);
        throttle_value->setStyleSheet(QString::fromUtf8("background:rgb(35,35,35);border-radius:1px"));
        throttle_value->setTextFormat(Qt::TextFormat::PlainText);
        throttle_value->setScaledContents(false);
        throttle_value->setAlignment(Qt::AlignmentFlag::AlignCenter);
        throttle_value->setWordWrap(false);
        throttle_value->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        gridLayout->addWidget(throttle_value, 6, 1, 1, 1);


        retranslateUi(extra_stats_widget);

        QMetaObject::connectSlotsByName(extra_stats_widget);
    } // setupUi

    void retranslateUi(QFrame *extra_stats_widget)
    {
        extra_stats_widget->setWindowTitle(QCoreApplication::translate("extra_stats_widget", "Frame", nullptr));
        label->setText(QCoreApplication::translate("extra_stats_widget", "Distance travelled", nullptr));
        distance_value->setText(QCoreApplication::translate("extra_stats_widget", "0 m", nullptr));
        label_4->setText(QCoreApplication::translate("extra_stats_widget", "Battery capacity consumed", nullptr));
        bat_cap_value->setText(QCoreApplication::translate("extra_stats_widget", "0 mAh", nullptr));
        label_6->setText(QCoreApplication::translate("extra_stats_widget", "Solar energy received", nullptr));
        solar_energy_value->setText(QCoreApplication::translate("extra_stats_widget", "0 mAh", nullptr));
        last_update_label->setText(QCoreApplication::translate("extra_stats_widget", "Last update", nullptr));
        last_update_value->setText(QString());
        label_9->setText(QCoreApplication::translate("extra_stats_widget", "Time since last update", nullptr));
        stale_time_value->setText(QCoreApplication::translate("extra_stats_widget", "0ms", nullptr));
        label_11->setText(QCoreApplication::translate("extra_stats_widget", "Average lag", nullptr));
        average_lag_value->setText(QCoreApplication::translate("extra_stats_widget", "0ms", nullptr));
        throttle_label->setText(QCoreApplication::translate("extra_stats_widget", "Throttle", nullptr));
        throttle_value->setText(QCoreApplication::translate("extra_stats_widget", "0%", nullptr));
    } // retranslateUi

};

namespace Ui {
    class extra_stats_widget: public Ui_extra_stats_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EXTRA_STATS_WIDGET_H

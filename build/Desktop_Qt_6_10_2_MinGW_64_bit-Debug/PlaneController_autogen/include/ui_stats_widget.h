/********************************************************************************
** Form generated from reading UI file 'stats_widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATS_WIDGET_H
#define UI_STATS_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_stats_widget
{
public:
    QGridLayout *gridLayout;
    QTableWidget *gyro_widget;
    QTableWidget *temp_widget;
    QTableWidget *electrical_widget;
    QTableWidget *accel_widget;
    QTableWidget *speed_widget;

    void setupUi(QFrame *stats_widget)
    {
        if (stats_widget->objectName().isEmpty())
            stats_widget->setObjectName("stats_widget");
        stats_widget->resize(330, 395);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Maximum, QSizePolicy::Policy::Maximum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(stats_widget->sizePolicy().hasHeightForWidth());
        stats_widget->setSizePolicy(sizePolicy);
        stats_widget->setMinimumSize(QSize(330, 395));
        stats_widget->setMaximumSize(QSize(330, 395));
        gridLayout = new QGridLayout(stats_widget);
        gridLayout->setObjectName("gridLayout");
        gyro_widget = new QTableWidget(stats_widget);
        if (gyro_widget->columnCount() < 3)
            gyro_widget->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        gyro_widget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        gyro_widget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        gyro_widget->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        if (gyro_widget->rowCount() < 1)
            gyro_widget->setRowCount(1);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        gyro_widget->setVerticalHeaderItem(0, __qtablewidgetitem3);
        QBrush brush(QColor(255, 0, 0, 255));
        brush.setStyle(Qt::BrushStyle::NoBrush);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        __qtablewidgetitem4->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem4->setBackground(brush);
        __qtablewidgetitem4->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        gyro_widget->setItem(0, 0, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        __qtablewidgetitem5->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem5->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        gyro_widget->setItem(0, 1, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        __qtablewidgetitem6->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem6->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        gyro_widget->setItem(0, 2, __qtablewidgetitem6);
        gyro_widget->setObjectName("gyro_widget");
        gyro_widget->setMinimumSize(QSize(310, 0));
        gyro_widget->setMaximumSize(QSize(310, 70));
        gyro_widget->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
        gyro_widget->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        gyro_widget->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        gyro_widget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        gyro_widget->setDragDropOverwriteMode(false);
        gyro_widget->setAlternatingRowColors(false);
        gyro_widget->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        gyro_widget->setShowGrid(true);
        gyro_widget->setGridStyle(Qt::PenStyle::SolidLine);
        gyro_widget->setSortingEnabled(false);
        gyro_widget->setCornerButtonEnabled(false);
        gyro_widget->setSupportedDragActions(Qt::DropAction::IgnoreAction);
        gyro_widget->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        gyro_widget->verticalHeader()->setStretchLastSection(false);

        gridLayout->addWidget(gyro_widget, 2, 0, 1, 1);

        temp_widget = new QTableWidget(stats_widget);
        if (temp_widget->columnCount() < 3)
            temp_widget->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        temp_widget->setHorizontalHeaderItem(0, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        temp_widget->setHorizontalHeaderItem(1, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        temp_widget->setHorizontalHeaderItem(2, __qtablewidgetitem9);
        if (temp_widget->rowCount() < 1)
            temp_widget->setRowCount(1);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        temp_widget->setVerticalHeaderItem(0, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        __qtablewidgetitem11->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem11->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        temp_widget->setItem(0, 0, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        __qtablewidgetitem12->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem12->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        temp_widget->setItem(0, 1, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        __qtablewidgetitem13->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem13->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        temp_widget->setItem(0, 2, __qtablewidgetitem13);
        temp_widget->setObjectName("temp_widget");
        temp_widget->setMinimumSize(QSize(310, 0));
        temp_widget->setMaximumSize(QSize(310, 70));
        temp_widget->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
        temp_widget->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        temp_widget->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        temp_widget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        temp_widget->setDragDropOverwriteMode(false);
        temp_widget->setAlternatingRowColors(false);
        temp_widget->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        temp_widget->setShowGrid(true);
        temp_widget->setGridStyle(Qt::PenStyle::SolidLine);
        temp_widget->setSortingEnabled(false);
        temp_widget->setCornerButtonEnabled(false);
        temp_widget->setSupportedDragActions(Qt::DropAction::IgnoreAction);
        temp_widget->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        temp_widget->verticalHeader()->setStretchLastSection(false);

        gridLayout->addWidget(temp_widget, 3, 0, 1, 1);

        electrical_widget = new QTableWidget(stats_widget);
        if (electrical_widget->columnCount() < 3)
            electrical_widget->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        electrical_widget->setHorizontalHeaderItem(0, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        electrical_widget->setHorizontalHeaderItem(1, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        electrical_widget->setHorizontalHeaderItem(2, __qtablewidgetitem16);
        if (electrical_widget->rowCount() < 2)
            electrical_widget->setRowCount(2);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        electrical_widget->setVerticalHeaderItem(0, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        electrical_widget->setVerticalHeaderItem(1, __qtablewidgetitem18);
        QFont font;
        font.setItalic(false);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        __qtablewidgetitem19->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem19->setFont(font);
        __qtablewidgetitem19->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        electrical_widget->setItem(0, 0, __qtablewidgetitem19);
        QFont font1;
        font1.setKerning(true);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        __qtablewidgetitem20->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem20->setFont(font1);
        __qtablewidgetitem20->setFlags(Qt::ItemIsEnabled);
        electrical_widget->setItem(0, 1, __qtablewidgetitem20);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        __qtablewidgetitem21->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem21->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        electrical_widget->setItem(0, 2, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        __qtablewidgetitem22->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem22->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        electrical_widget->setItem(1, 0, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        __qtablewidgetitem23->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem23->setFlags(Qt::ItemIsEnabled);
        electrical_widget->setItem(1, 1, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        __qtablewidgetitem24->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem24->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        electrical_widget->setItem(1, 2, __qtablewidgetitem24);
        electrical_widget->setObjectName("electrical_widget");
        electrical_widget->setMinimumSize(QSize(310, 90));
        electrical_widget->setMaximumSize(QSize(310, 90));
        electrical_widget->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
        electrical_widget->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        electrical_widget->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        electrical_widget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        electrical_widget->setDragDropOverwriteMode(false);
        electrical_widget->setAlternatingRowColors(false);
        electrical_widget->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        electrical_widget->setShowGrid(true);
        electrical_widget->setGridStyle(Qt::PenStyle::SolidLine);
        electrical_widget->setSortingEnabled(false);
        electrical_widget->setCornerButtonEnabled(false);
        electrical_widget->setRowCount(2);
        electrical_widget->setSupportedDragActions(Qt::DropAction::IgnoreAction);
        electrical_widget->horizontalHeader()->setVisible(true);
        electrical_widget->horizontalHeader()->setDefaultSectionSize(89);
        electrical_widget->horizontalHeader()->setHighlightSections(true);
        electrical_widget->horizontalHeader()->setStretchLastSection(false);
        electrical_widget->verticalHeader()->setVisible(true);
        electrical_widget->verticalHeader()->setMinimumSectionSize(31);
        electrical_widget->verticalHeader()->setDefaultSectionSize(31);
        electrical_widget->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        electrical_widget->verticalHeader()->setStretchLastSection(false);

        gridLayout->addWidget(electrical_widget, 4, 0, 1, 1);

        accel_widget = new QTableWidget(stats_widget);
        if (accel_widget->columnCount() < 3)
            accel_widget->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        accel_widget->setHorizontalHeaderItem(0, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        accel_widget->setHorizontalHeaderItem(1, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        accel_widget->setHorizontalHeaderItem(2, __qtablewidgetitem27);
        if (accel_widget->rowCount() < 1)
            accel_widget->setRowCount(1);
        QTableWidgetItem *__qtablewidgetitem28 = new QTableWidgetItem();
        accel_widget->setVerticalHeaderItem(0, __qtablewidgetitem28);
        QTableWidgetItem *__qtablewidgetitem29 = new QTableWidgetItem();
        __qtablewidgetitem29->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem29->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        accel_widget->setItem(0, 0, __qtablewidgetitem29);
        QTableWidgetItem *__qtablewidgetitem30 = new QTableWidgetItem();
        __qtablewidgetitem30->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem30->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        accel_widget->setItem(0, 1, __qtablewidgetitem30);
        QTableWidgetItem *__qtablewidgetitem31 = new QTableWidgetItem();
        __qtablewidgetitem31->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem31->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        accel_widget->setItem(0, 2, __qtablewidgetitem31);
        accel_widget->setObjectName("accel_widget");
        accel_widget->setMinimumSize(QSize(310, 0));
        accel_widget->setMaximumSize(QSize(310, 70));
        accel_widget->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
        accel_widget->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        accel_widget->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        accel_widget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        accel_widget->setDragDropOverwriteMode(false);
        accel_widget->setAlternatingRowColors(false);
        accel_widget->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        accel_widget->setShowGrid(true);
        accel_widget->setGridStyle(Qt::PenStyle::SolidLine);
        accel_widget->setSortingEnabled(false);
        accel_widget->setCornerButtonEnabled(false);
        accel_widget->setSupportedDragActions(Qt::DropAction::IgnoreAction);
        accel_widget->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        accel_widget->verticalHeader()->setStretchLastSection(false);

        gridLayout->addWidget(accel_widget, 0, 0, 1, 1);

        speed_widget = new QTableWidget(stats_widget);
        if (speed_widget->columnCount() < 3)
            speed_widget->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem32 = new QTableWidgetItem();
        speed_widget->setHorizontalHeaderItem(0, __qtablewidgetitem32);
        QTableWidgetItem *__qtablewidgetitem33 = new QTableWidgetItem();
        speed_widget->setHorizontalHeaderItem(1, __qtablewidgetitem33);
        QTableWidgetItem *__qtablewidgetitem34 = new QTableWidgetItem();
        speed_widget->setHorizontalHeaderItem(2, __qtablewidgetitem34);
        if (speed_widget->rowCount() < 1)
            speed_widget->setRowCount(1);
        QTableWidgetItem *__qtablewidgetitem35 = new QTableWidgetItem();
        speed_widget->setVerticalHeaderItem(0, __qtablewidgetitem35);
        QTableWidgetItem *__qtablewidgetitem36 = new QTableWidgetItem();
        __qtablewidgetitem36->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem36->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        speed_widget->setItem(0, 0, __qtablewidgetitem36);
        QTableWidgetItem *__qtablewidgetitem37 = new QTableWidgetItem();
        __qtablewidgetitem37->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem37->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        speed_widget->setItem(0, 1, __qtablewidgetitem37);
        QTableWidgetItem *__qtablewidgetitem38 = new QTableWidgetItem();
        __qtablewidgetitem38->setTextAlignment(Qt::AlignCenter);
        __qtablewidgetitem38->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        speed_widget->setItem(0, 2, __qtablewidgetitem38);
        speed_widget->setObjectName("speed_widget");
        speed_widget->setMinimumSize(QSize(310, 0));
        speed_widget->setMaximumSize(QSize(310, 70));
        speed_widget->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
        speed_widget->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        speed_widget->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        speed_widget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        speed_widget->setDragDropOverwriteMode(false);
        speed_widget->setAlternatingRowColors(false);
        speed_widget->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        speed_widget->setShowGrid(true);
        speed_widget->setGridStyle(Qt::PenStyle::SolidLine);
        speed_widget->setSortingEnabled(false);
        speed_widget->setCornerButtonEnabled(false);
        speed_widget->setSupportedDragActions(Qt::DropAction::IgnoreAction);
        speed_widget->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        speed_widget->verticalHeader()->setStretchLastSection(false);

        gridLayout->addWidget(speed_widget, 1, 0, 1, 1);


        retranslateUi(stats_widget);

        QMetaObject::connectSlotsByName(stats_widget);
    } // setupUi

    void retranslateUi(QFrame *stats_widget)
    {
        stats_widget->setWindowTitle(QCoreApplication::translate("stats_widget", "Frame", nullptr));
        QTableWidgetItem *___qtablewidgetitem = gyro_widget->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("stats_widget", "Gyro X", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = gyro_widget->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("stats_widget", "Gyro Y", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = gyro_widget->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("stats_widget", "Gyro Z", nullptr));

        const bool __sortingEnabled = gyro_widget->isSortingEnabled();
        gyro_widget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem3 = gyro_widget->item(0, 0);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("stats_widget", "0 deg/s", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = gyro_widget->item(0, 1);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("stats_widget", "0 deg/s", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = gyro_widget->item(0, 2);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("stats_widget", "0 deg/s", nullptr));
        gyro_widget->setSortingEnabled(__sortingEnabled);

        QTableWidgetItem *___qtablewidgetitem6 = temp_widget->horizontalHeaderItem(0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("stats_widget", "Temperature", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = temp_widget->horizontalHeaderItem(1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("stats_widget", "Altitude", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = temp_widget->horizontalHeaderItem(2);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("stats_widget", "Pressure", nullptr));

        const bool __sortingEnabled1 = temp_widget->isSortingEnabled();
        temp_widget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem9 = temp_widget->item(0, 0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("stats_widget", "0C", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = temp_widget->item(0, 1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("stats_widget", "0m", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = temp_widget->item(0, 2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("stats_widget", "0bar", nullptr));
        temp_widget->setSortingEnabled(__sortingEnabled1);

        QTableWidgetItem *___qtablewidgetitem12 = electrical_widget->horizontalHeaderItem(0);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("stats_widget", "Voltage", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = electrical_widget->horizontalHeaderItem(1);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("stats_widget", "Current", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = electrical_widget->horizontalHeaderItem(2);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("stats_widget", "mAh / Joules", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = electrical_widget->verticalHeaderItem(0);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("stats_widget", "Bat", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = electrical_widget->verticalHeaderItem(1);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("stats_widget", "Solar", nullptr));

        const bool __sortingEnabled2 = electrical_widget->isSortingEnabled();
        electrical_widget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem17 = electrical_widget->item(0, 0);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("stats_widget", "0V", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = electrical_widget->item(0, 1);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("stats_widget", "0A", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = electrical_widget->item(1, 0);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("stats_widget", "0V", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = electrical_widget->item(1, 1);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("stats_widget", "0A", nullptr));
        electrical_widget->setSortingEnabled(__sortingEnabled2);

        QTableWidgetItem *___qtablewidgetitem21 = accel_widget->horizontalHeaderItem(0);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("stats_widget", "Acceleration X", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = accel_widget->horizontalHeaderItem(1);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("stats_widget", "Acceleration Y", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = accel_widget->horizontalHeaderItem(2);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("stats_widget", "Acceleration Z", nullptr));

        const bool __sortingEnabled3 = accel_widget->isSortingEnabled();
        accel_widget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem24 = accel_widget->item(0, 0);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("stats_widget", "0m/s2", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = accel_widget->item(0, 1);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("stats_widget", "0m/s2", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = accel_widget->item(0, 2);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("stats_widget", "0m/s2", nullptr));
        accel_widget->setSortingEnabled(__sortingEnabled3);

        QTableWidgetItem *___qtablewidgetitem27 = speed_widget->horizontalHeaderItem(0);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("stats_widget", "Speed X", nullptr));
        QTableWidgetItem *___qtablewidgetitem28 = speed_widget->horizontalHeaderItem(1);
        ___qtablewidgetitem28->setText(QCoreApplication::translate("stats_widget", "Speed Y", nullptr));
        QTableWidgetItem *___qtablewidgetitem29 = speed_widget->horizontalHeaderItem(2);
        ___qtablewidgetitem29->setText(QCoreApplication::translate("stats_widget", "Speed Z", nullptr));

        const bool __sortingEnabled4 = speed_widget->isSortingEnabled();
        speed_widget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem30 = speed_widget->item(0, 0);
        ___qtablewidgetitem30->setText(QCoreApplication::translate("stats_widget", "0m/s", nullptr));
        QTableWidgetItem *___qtablewidgetitem31 = speed_widget->item(0, 1);
        ___qtablewidgetitem31->setText(QCoreApplication::translate("stats_widget", "0m/s", nullptr));
        QTableWidgetItem *___qtablewidgetitem32 = speed_widget->item(0, 2);
        ___qtablewidgetitem32->setText(QCoreApplication::translate("stats_widget", "0m/s", nullptr));
        speed_widget->setSortingEnabled(__sortingEnabled4);

    } // retranslateUi

};

namespace Ui {
    class stats_widget: public Ui_stats_widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATS_WIDGET_H

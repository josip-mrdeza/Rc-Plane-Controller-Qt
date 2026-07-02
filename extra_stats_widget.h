#ifndef EXTRA_STATS_WIDGET_H
#define EXTRA_STATS_WIDGET_H

#include <QFrame>
#include <qlabel.h>

namespace Ui {
class extra_stats_widget;
}

class extra_stats_widget : public QFrame
{
    Q_OBJECT

public:
    explicit extra_stats_widget(QWidget *parent = nullptr);
    ~extra_stats_widget();
    QLabel* lastUpdateValueLabel;
    QLabel* staleTimeValueLabel;
    QLabel* averageLagValueLabel;
    QLabel* distanceTravelledValueLabel;
    QLabel* BatteryCapDrainedValueLabel;
    QLabel* SolarEnergyDrainedValueLabel;

    float distanceTravelled = 0;

private:
    Ui::extra_stats_widget *ui;
};

#endif // EXTRA_STATS_WIDGET_H

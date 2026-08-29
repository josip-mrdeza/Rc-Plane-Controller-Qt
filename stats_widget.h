#ifndef STATS_WIDGET_H
#define STATS_WIDGET_H

#include <QFrame>
#include "plane_packet.h"

namespace Ui {
class stats_widget;
}

class stats_widget : public QFrame
{
    Q_OBJECT

public:
    explicit stats_widget(QWidget *parent = nullptr);
    ~stats_widget();

    float capacity_spent_mAh_battery = 0;
    float capacity_spent_mAh_eq_solar = 0;
    float capacity_spent_Joules_battery = 0;
    float capacity_spent_Joules_eq_solar = 0;

    void setPlaneName(const QString &name);
    void setPhysicalData(const plane_packet_physical *part1);
    void setElectricalData(const plane_packet_electrical *part2);

private:
    Ui::stats_widget *ui;
};

#endif // STATS_WIDGET_H

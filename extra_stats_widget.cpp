#include "extra_stats_widget.h"
#include "ui_extra_stats_widget.h"

extra_stats_widget::extra_stats_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::extra_stats_widget)
{
    ui->setupUi(this);
    lastUpdateValueLabel = ui->last_update_value;
    staleTimeValueLabel = ui->stale_time_value;
    averageLagValueLabel = ui->average_lag_value;
    this->distanceTravelledValueLabel = ui->distance_value;
    this->BatteryCapDrainedValueLabel = ui->bat_cap_value;
    this->SolarEnergyDrainedValueLabel = ui->solar_energy_value;
}

extra_stats_widget::~extra_stats_widget()
{
    delete ui;
}

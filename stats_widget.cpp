#include "stats_widget.h"
#include "ui_stats_widget.h"

stats_widget::stats_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::stats_widget)
{
    ui->setupUi(this);
}

stats_widget::~stats_widget()
{
    delete ui;
}

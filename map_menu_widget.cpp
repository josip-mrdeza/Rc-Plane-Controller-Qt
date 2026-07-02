#include "map_menu_widget.h"
#include "helpers.h"
#include "ui_mainwindow.h"
#include "ui_map_menu_widget.h"
#include "mainwindow.h"

map_menu_widget::map_menu_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::map_menu_widget)
{
    ui->setupUi(this);
    this->close();
    connect(ui->pilot, &QPushButton::clicked, this, &map_menu_widget::pilot_clicked);
    connect(ui->waypoint, &QPushButton::clicked, this, &map_menu_widget::waypoint_clicked);
    connect(ui->placeholder1, &QPushButton::clicked, this, &map_menu_widget::placeholder1_clicked);
    connect(ui->placeholder2, &QPushButton::clicked, this, &map_menu_widget::placeholder2_clicked);
}

map_menu_widget::~map_menu_widget()
{
    delete ui;
}

void map_menu_widget::pilot_clicked()
{
    qDebug() << "Clicked pilot button! " << lastClickOnMap;
    close();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    mainWindowPtr->ui->console_text->setText("Pilot");
}

void map_menu_widget::waypoint_clicked()
{
    qDebug() << "Clicked waypoint button! " << lastClickOnMap;
    close();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    mainWindowPtr->ui->console_text->setText("Waypoint");
}

void map_menu_widget::placeholder1_clicked()
{
    qDebug() << "Clicked placeholder1 button! " << lastClickOnMap;
    close();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    mainWindowPtr->ui->console_text->setText("placeholder1");
}

void map_menu_widget::placeholder2_clicked()
{
    qDebug() << "Clicked placeholder2 button! " << lastClickOnMap;
    close();
    MainWindow* mainWindowPtr = FindParentInTree<QWidget, MainWindow>(this);
    mainWindowPtr->ui->console_text->setText("placeholder2");
}

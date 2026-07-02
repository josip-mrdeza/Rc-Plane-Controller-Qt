#ifndef MAP_MENU_WIDGET_H
#define MAP_MENU_WIDGET_H

#include <QFrame>

namespace Ui {
class map_menu_widget;
}

class map_menu_widget : public QFrame
{
    Q_OBJECT

public:
    explicit map_menu_widget(QWidget *parent = nullptr);
    ~map_menu_widget();
    QPointF lastClickOnMap;

private:
    Ui::map_menu_widget *ui;

private slots:
    void pilot_clicked();
    void waypoint_clicked();
    void placeholder1_clicked();
    void placeholder2_clicked();
};

#endif // MAP_MENU_WIDGET_H

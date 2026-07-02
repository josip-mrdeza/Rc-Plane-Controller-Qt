#ifndef MAP_WIDGET_H
#define MAP_WIDGET_H

#include <QFrame>
#include <qmenu.h>
#include <QMouseEvent>

namespace Ui {
class map_widget;
}

class map_widget : public QFrame
{
    Q_OBJECT

public:
    explicit map_widget(QWidget *parent = nullptr);
    ~map_widget();

private:
    Ui::map_widget *ui;

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
};

#endif // MAP_WIDGET_H

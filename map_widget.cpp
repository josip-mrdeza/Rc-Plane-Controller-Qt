#include "map_widget.h"
#include "ui_map_widget.h"

map_widget::map_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::map_widget)
{
    ui->setupUi(this);
    QGraphicsScene* scene = new QGraphicsScene(ui->graphicsView);
    QPixmap pix("C:\\Users\\joki\\Downloads\\geo_map.png");

    ui->graphicsView->setScene(scene);
    scene->addPixmap(pix);

    ui->graphicsView->viewport()->installEventFilter(this);
}

map_widget::~map_widget()
{
    delete ui;
}

bool map_widget::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == ui->graphicsView->viewport() &&
        event->type() == QEvent::MouseButtonPress)
    {
        auto* me = dynamic_cast<QMouseEvent*>(event);
        QPointF scenePos = ui->graphicsView->mapToScene(me->pos());
        auto mapMenuPtr = ui->map_menu;
        if(me->button() == Qt::MouseButton::RightButton)
        {
            QPoint parentPos = this->mapFromGlobal(me->globalPosition().toPoint());
            auto x = parentPos.x();
            auto y = parentPos.y();
            mapMenuPtr->move(x,y);
            mapMenuPtr->show();
            ui->map_menu->lastClickOnMap = parentPos;
        }
        else
        {
            mapMenuPtr->close();
        }

        qDebug() << "Frame got click at scene coords:" << scenePos;


        // handle click here
        return false; // stop event from going further
    }

    return QWidget::eventFilter(obj, event);
}

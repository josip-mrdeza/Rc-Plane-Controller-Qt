#include "plane_3d_widget.h"
#include "ui_plane_3d_widget.h"
#include <QVBoxLayout>
#include <QQmlContext>
#include <QQmlError>

plane_3d_widget::plane_3d_widget(QWidget *parent)
    : QFrame(parent)
    , ui(new Ui::plane_3d_widget)
    , m_rotation(0, 0, 0) // Initialize rotation at origin
{
    ui->setupUi(this);

    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    view = new QQuickView();
    view->setResizeMode(QQuickView::SizeRootObjectToView);

    // FIX 1: Set the context property directly on the view's context, NOT a temporary engine.
    // This exposes "this" widget instance under the QML name "planeBackend"
    view->rootContext()->setContextProperty("planeBackend", this);

    // FIX 2: Set the source of your QML file to the QQuickView
    view->setSource(QUrl::fromLocalFile(QStringLiteral("C:/QtProjects/PlaneController/plane_3d_object.qml")));

    // Debugging hooks to check for file syntax errors
    qDebug() << "QML status:" << view->status();
    if (view->status() == QQuickView::Error) {
        for (const auto &e : view->errors())
            qDebug() << "QML Error:" << e.toString();
    }

    QWidget *container = QWidget::createWindowContainer(view, this);
    container->setFocusPolicy(Qt::StrongFocus);
    layout->addWidget(container);
}

plane_3d_widget::~plane_3d_widget()
{
    delete ui;
}

void plane_3d_widget::setRotation(const QVector3D &rot)
{
    // FIX 3: Performance guard clause prevents unnecessary layout recalculations
    if (m_rotation == rot) return;

    m_rotation = rot;

    // FIX 4: This fires the change event natively over to the 3D scene engine
    emit rotationChanged();
}

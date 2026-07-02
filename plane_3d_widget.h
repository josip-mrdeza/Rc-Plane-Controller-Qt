#ifndef PLANE_3D_WIDGET_H
#define PLANE_3D_WIDGET_H

#include <QFrame>
#include <QQuickView>
#include <QVector3D>

QT_BEGIN_NAMESPACE
namespace Ui { class plane_3d_widget; }
QT_END_NAMESPACE

class plane_3d_widget : public QFrame
{
    Q_OBJECT
    // 1. This exposes the property natively to the QQuickView's context
    Q_PROPERTY(QVector3D planeRotation READ rotation WRITE setRotation NOTIFY rotationChanged)

public:
    explicit plane_3d_widget(QWidget *parent = nullptr);
    ~plane_3d_widget();

    QVector3D rotation() const { return m_rotation; }

    // 2. Writable setter method you call from your data loop
    void setRotation(const QVector3D &rot);
    QQuickView *view;

signals:
    // 3. The critical signal that tells QML to repaint the model frame
    void rotationChanged();

private:
    Ui::plane_3d_widget *ui;
    QVector3D m_rotation;
};

#endif // PLANE_3D_WIDGET_H

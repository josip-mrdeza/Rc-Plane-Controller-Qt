#include "mainwindow.h"
#include <QApplication>
#include <QSurfaceFormat>
#include <QtQuick3D/qquick3d.h>
#include <QQuickView>
int main(int argc, char *argv[])
{
    QSurfaceFormat::setDefaultFormat(QQuick3D::idealSurfaceFormat());
    qputenv("QSG_RHI_BACKEND", "d3d11");
    qputenv("QT_LOGGING_RULES", "qt.quick3d.*=true");
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}

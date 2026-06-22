#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QUrl>

#include "resourceimageprovider.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));
    qputenv("QSG_RHI_BACKEND", QByteArray("opengl"));
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);

    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Dashboard"));

    QQmlApplicationEngine engine;
    engine.addImageProvider(QStringLiteral("assets"), new ResourceImageProvider);
    engine.rootContext()->setContextProperty(
        QStringLiteral("ASSET_BASE"), QStringLiteral("qrc:/images/"));
    engine.load(QUrl(QStringLiteral("qrc:/Dashboard.qml")));
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}

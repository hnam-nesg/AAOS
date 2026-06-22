#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QUrl>

#ifndef AAOS_APP_NAME
#define AAOS_APP_NAME "NESG Drive Mode"
#endif

#ifndef AAOS_QML_ENTRY
#define AAOS_QML_ENTRY "qrc:/DriveMode.qml"
#endif

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));
    qputenv("QSG_RHI_BACKEND", QByteArray("opengl"));
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);

    QGuiApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral(AAOS_APP_NAME));

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        QStringLiteral("ASSET_BASE"),
        QStringLiteral("qrc:/images/"));

    engine.load(QUrl(QStringLiteral(AAOS_QML_ENTRY)));

    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;

    return app.exec();
}
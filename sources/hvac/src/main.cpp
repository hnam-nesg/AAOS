#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QUrl>

#include "hvacbackend.h"

#ifndef AAOS_APP_NAME
#define AAOS_APP_NAME "NESG HVAC"
#endif

#ifndef AAOS_QML_ENTRY
#define AAOS_QML_ENTRY "qrc:/HVAC.qml"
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

    VehicleDataBackend vehicleData;
    HvacBackend hvacBackend;
    HvacPageBridge pageBridge;

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty(QStringLiteral("vehicleData"), &vehicleData);
    engine.rootContext()->setContextProperty(QStringLiteral("hvac"), &hvacBackend);
    engine.rootContext()->setContextProperty(QStringLiteral("pageBridge"), &pageBridge);

    engine.load(QUrl(QStringLiteral(AAOS_QML_ENTRY)));

    if (engine.rootObjects().isEmpty())
        return EXIT_FAILURE;

    return app.exec();
}
#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#include "telephonybackend.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));

    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Phone"));

    TelephonyBackend telephonyBackend;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("telephony"), &telephonyBackend);
    engine.load(QUrl(QStringLiteral("qrc:/Phone.qml")));
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}

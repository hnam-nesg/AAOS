#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlEngine>
#include <QtQml/qqml.h>

#include "settingsqmlbackend.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));

    QGuiApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Settings"));

    qmlRegisterSingletonType<SettingsQmlBackend>(
        "Nesg.Settings", 1, 0, "SettingsBackend",
        [](QQmlEngine *engine, QJSEngine *) -> QObject * {
            return new SettingsQmlBackend(engine);
        });

    return app.exec();
}

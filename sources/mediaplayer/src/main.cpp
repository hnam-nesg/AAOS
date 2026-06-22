#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlEngine>
#include <QtQml/qqml.h>

#include "mediaqmlbackend.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));

    QGuiApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Media Player"));

    qmlRegisterSingletonType<MediaQmlBackend>(
        "Nesg.Media", 1, 0, "MediaBackend",
        [](QQmlEngine *engine, QJSEngine *) -> QObject * {
            return new MediaQmlBackend(engine);
        });

    return app.exec();
}

#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QSurfaceFormat>
#include <QUrl>

#include "assistantbackend.h"
#include "themebackend.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));

    QQuickWindow::setDefaultAlphaBuffer(true);
    QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    format.setAlphaBufferSize(8);
    QSurfaceFormat::setDefaultFormat(format);

    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Assistant"));

    AssistantBackend assistantBackend;
    AssistantUiSettings assistantUiSettings;
    ThemeBackend themeBackend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("wakeword"), &assistantBackend);
    engine.rootContext()->setContextProperty(
        QStringLiteral("assistantUiSettings"), &assistantUiSettings);
    engine.rootContext()->setContextProperty(QStringLiteral("themeSettings"), &themeBackend);
    engine.load(QUrl(QStringLiteral("qrc:/Assistant.qml")));
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}

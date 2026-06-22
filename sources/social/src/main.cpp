#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>
#include <QtWebView/QtWebView>

#include "socialbackend.h"
#include "themebackend.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));
    QLocale::setDefault(QLocale(QLocale::Vietnamese, QLocale::Vietnam));
    QtWebView::initialize();

    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Social"));

    SocialBackend socialBackend;
    ThemeBackend themeBackend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("socialBackend"), &socialBackend);
    engine.rootContext()->setContextProperty(QStringLiteral("themeSettings"), &themeBackend);
    engine.load(QUrl(QStringLiteral("qrc:/Social.qml")));
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}

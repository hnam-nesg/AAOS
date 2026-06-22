#include <QByteArray>
#include <QCoreApplication>
#include <QFile>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QProcessEnvironment>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QUrl>
#include <QtWebView/QtWebView>

#include "goongrestclient.h"
#include "navigationbridge.h"
#include "searchcontroller.h"
#include "themebackend.h"

namespace {

QByteArray readResource(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
}

QString prepareMapHtml()
{
    QByteArray html = readResource(QStringLiteral(":/goong-map.html"));
    QByteArray css = readResource(QStringLiteral(":/maplibre-gl.css"));
    QByteArray js = readResource(QStringLiteral(":/maplibre-gl.js"));
    if (html.isEmpty() || css.isEmpty() || js.isEmpty())
        return {};

    css.replace("</style", "<\\/style");
    js.replace("</script", "<\\/script");
    html.replace("<link rel=\"stylesheet\" href=\"qrc:/maplibre-gl.css\">",
                 QByteArrayLiteral("<style>\n") + css + QByteArrayLiteral("\n</style>"));
    html.replace("<script src=\"qrc:/maplibre-gl.js\"></script>",
                 QByteArrayLiteral("<script>\n") + js + QByteArrayLiteral("\n</script>"));
    return QString::fromUtf8(html);
}

} // namespace

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));
    qputenv("QSG_RHI_BACKEND", QByteArray("opengl"));
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QLocale::setDefault(QLocale(QLocale::Vietnamese, QLocale::Vietnam));
    QtWebView::initialize();

    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral("Navigation"));

    const QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    const QString restApiKey = environment.value(QStringLiteral("GOONG_REST_API_KEY"));
    const QString mapTilesKey = environment.value(QStringLiteral("GOONG_MAPTILES_KEY"));
    const QString styleUrl = environment.value(
        QStringLiteral("GOONG_STYLE_URL"),
        QStringLiteral("https://tiles.goong.io/assets/goong_map_web.json"));

    SearchController searchController;
    searchController.setGoongRestApiKey(restApiKey);
    GoongRestClient restClient;
    restClient.setApiKey(restApiKey);
    NavigationBridge navigationBridge;
    ThemeBackend themeBackend;

    QQmlApplicationEngine engine;
    QQmlContext *context = engine.rootContext();
    context->setContextProperty(QStringLiteral("SearchController"), &searchController);
    context->setContextProperty(QStringLiteral("GoongRestClient"), &restClient);
    context->setContextProperty(QStringLiteral("navigationBridge"), &navigationBridge);
    context->setContextProperty(QStringLiteral("themeSettings"), &themeBackend);
    context->setContextProperty(QStringLiteral("GoongRestApiKey"), restApiKey);
    context->setContextProperty(QStringLiteral("GoongMapTilesKey"), mapTilesKey);
    context->setContextProperty(QStringLiteral("GoongStyleUrl"), styleUrl);
    context->setContextProperty(QStringLiteral("MapRendererHtml"), prepareMapHtml());
    context->setContextProperty(
        QStringLiteral("MapRendererBaseUrl"), QStringLiteral("https://tiles.goong.io/"));

    engine.load(QUrl(QStringLiteral("qrc:/Navigation.qml")));
    return engine.rootObjects().isEmpty() ? EXIT_FAILURE : app.exec();
}

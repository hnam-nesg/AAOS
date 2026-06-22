#include <QByteArray>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QSurfaceFormat>

#ifndef AAOS_APP_NAME
#define AAOS_APP_NAME "AAOS application"
#endif

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", QByteArray("Basic"));
    qputenv("QSG_RHI_BACKEND", QByteArray("opengl"));

    // Giảm rủi ro render-thread khi QtQuickView chạy trong Service overlay.
    qputenv("QSG_RENDER_LOOP", QByteArray("basic"));

    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QQuickWindow::setDefaultAlphaBuffer(true);

    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGLES);
    format.setAlphaBufferSize(8);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    QSurfaceFormat::setDefaultFormat(format);

    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("NESG"));
    QCoreApplication::setApplicationName(QStringLiteral(AAOS_APP_NAME));

    return app.exec();
}
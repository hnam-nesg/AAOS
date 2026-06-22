#pragma once

#include <QImage>
#include <QQuickImageProvider>
#include <QStringList>

class ResourceImageProvider : public QQuickImageProvider
{
public:
    ResourceImageProvider()
        : QQuickImageProvider(QQuickImageProvider::Image)
    {
    }

    QImage requestImage(const QString &id,
                        QSize *size,
                        const QSize &requestedSize) override
    {
        QImage image;
        const QStringList suffixes = {
            QStringLiteral(".png"),
            QStringLiteral(".jpg"),
            QStringLiteral(".jpeg")
        };
        for (const QString &suffix : suffixes) {
            if (image.load(QStringLiteral(":/") + id + suffix))
                break;
        }

        if (requestedSize.isValid() && !image.isNull())
            image = image.scaled(requestedSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        if (size)
            *size = image.size();
        return image;
    }
};

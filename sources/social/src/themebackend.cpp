#include "themebackend.h"

#include <QColor>

ThemeBackend::ThemeBackend(QObject *parent)
    : QObject(parent)
{
}

QString ThemeBackend::rgba(const QVariant &value, double alpha) const
{
    QColor color(value.toString());
    if (!color.isValid())
        color = Qt::transparent;
    color.setAlphaF(qBound(0.0, alpha, 1.0));
    return color.name(QColor::HexArgb);
}

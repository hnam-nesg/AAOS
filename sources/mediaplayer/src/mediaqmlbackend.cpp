#include "mediaqmlbackend.h"

MediaQmlBackend::MediaQmlBackend(QObject *parent)
    : QObject(parent)
    , m_player(&m_bridge, this)
    , m_audio(&m_bridge, this)
{
    QObject::connect(
        &m_player,
        &MediaBackend::metadataChanged,
        this,
        [this](const QVariantMap &metadata) {
            m_audio.updateFromSnapshot(
                metadata.value(QStringLiteral("volume")).toDouble(),
                metadata.value(QStringLiteral("muted")).toBool());
        });
}

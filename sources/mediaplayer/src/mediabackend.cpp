#include "mediabackend.h"

#include "androidmediabridge.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QtGlobal>

MediaBackend::MediaBackend(AndroidMediaBridge *bridge, QObject *parent)
    : QObject(parent)
    , m_bridge(bridge)
{
    m_refreshTimer.setInterval(500);
    QObject::connect(
        &m_refreshTimer, &QTimer::timeout, this, &MediaBackend::refresh);
}

void MediaBackend::start()
{
    if (!m_refreshTimer.isActive())
        m_refreshTimer.start();
    refresh();
}

void MediaBackend::play()
{
    if (m_bridge) m_bridge->play();
    QTimer::singleShot(150, this, &MediaBackend::refresh);
}

void MediaBackend::pause()
{
    if (m_bridge) m_bridge->pause();
    QTimer::singleShot(150, this, &MediaBackend::refresh);
}

void MediaBackend::stop()
{
    if (m_bridge) m_bridge->stop();
    QTimer::singleShot(150, this, &MediaBackend::refresh);
}

void MediaBackend::previous()
{
    if (m_bridge) m_bridge->previous();
    QTimer::singleShot(250, this, &MediaBackend::refresh);
}

void MediaBackend::next()
{
    if (m_bridge) m_bridge->next();
    QTimer::singleShot(250, this, &MediaBackend::refresh);
}

void MediaBackend::seek(int milliseconds)
{
    if (m_bridge) m_bridge->seekTo(qMax(0, milliseconds));
    QTimer::singleShot(150, this, &MediaBackend::refresh);
}

void MediaBackend::refreshPosition()
{
    refresh();
}

void MediaBackend::fastforward(int milliseconds)
{
    seek(int(m_positionMs + qAbs(milliseconds)));
}

void MediaBackend::rewind(int milliseconds)
{
    seek(int(qMax<qint64>(0, m_positionMs - qAbs(milliseconds))));
}

void MediaBackend::loop(const QString &state)
{
    if (m_bridge) m_bridge->setRepeatMode(state);
}

void MediaBackend::shuffle(bool enabled)
{
    if (m_bridge) m_bridge->setShuffle(enabled);
}

void MediaBackend::refresh()
{
    if (!m_bridge || !m_bridge->isValid()) {
        setConnected(false);
        setErrorMessage(QStringLiteral("Không thể truy cập dịch vụ media Android"));
        return;
    }

    const QJsonDocument document =
        QJsonDocument::fromJson(m_bridge->snapshot().toUtf8());
    if (!document.isObject()) {
        setErrorMessage(QStringLiteral("Dữ liệu media Bluetooth không hợp lệ"));
        return;
    }

    const QJsonObject root = document.object();
    const QString status = root.value(QStringLiteral("status")).toString(
        QStringLiteral("stopped"));
    const QString title = root.value(QStringLiteral("title")).toString();
    const QString artist = root.value(QStringLiteral("artist")).toString();
    const QString album = root.value(QStringLiteral("album")).toString();
    const qint64 duration = root.value(QStringLiteral("duration")).toInteger();
    const QString artworkUrl = root.value(QStringLiteral("artworkUrl")).toString();
    const bool hasMedia = root.value(QStringLiteral("connected")).toBool()
        || root.value(QStringLiteral("sessionReady")).toBool()
        || !title.isEmpty()
        || !artist.isEmpty()
        || !album.isEmpty()
        || !artworkUrl.isEmpty()
        || duration > 0
        || status == QStringLiteral("playing")
        || status == QStringLiteral("paused");
    setConnected(hasMedia);
    setStatus(status);
    setArtworkUrl(artworkUrl);
    setErrorMessage(root.value(QStringLiteral("error")).toString());
    m_positionMs = root.value(QStringLiteral("position")).toInteger();

    QVariantMap track;
    track.insert(QStringLiteral("title"), title);
    track.insert(QStringLiteral("artist"), artist);
    track.insert(QStringLiteral("album"), album);
    track.insert(QStringLiteral("duration"), duration);
    track.insert(QStringLiteral("artworkUrl"), m_artworkUrl);

    QVariantMap metadata;
    metadata.insert(QStringLiteral("connected"), m_connected);
    metadata.insert(QStringLiteral("status"), m_status);
    metadata.insert(QStringLiteral("position"), m_positionMs);
    metadata.insert(
        QStringLiteral("repeatMode"),
        root.value(QStringLiteral("repeatMode")).toString());
    metadata.insert(
        QStringLiteral("shuffle"),
        root.value(QStringLiteral("shuffle")).toBool());
    metadata.insert(
        QStringLiteral("volume"),
        root.value(QStringLiteral("volume")).toDouble());
    metadata.insert(
        QStringLiteral("muted"),
        root.value(QStringLiteral("muted")).toBool());
    metadata.insert(QStringLiteral("track"), track);
    emit metadataChanged(metadata);
}

void MediaBackend::setConnected(bool connected)
{
    if (m_connected == connected)
        return;
    m_connected = connected;
    emit connectedChanged(m_connected);
}

void MediaBackend::setStatus(const QString &status)
{
    if (m_status == status)
        return;
    m_status = status;
    emit statusChanged(m_status);
}

void MediaBackend::setArtworkUrl(const QString &artworkUrl)
{
    if (m_artworkUrl == artworkUrl)
        return;
    m_artworkUrl = artworkUrl;
    emit artworkChanged();
}

void MediaBackend::setErrorMessage(const QString &message)
{
    if (m_errorMessage == message)
        return;
    m_errorMessage = message;
    emit errorMessageChanged();
}

AudioBackend::AudioBackend(AndroidMediaBridge *bridge, QObject *parent)
    : QObject(parent)
    , m_bridge(bridge)
{
}

void AudioBackend::setVolume(double value)
{
    const double bounded = qBound(0.0, value, 1.0);
    if (m_bridge)
        m_bridge->setVolume(bounded);
    updateFromSnapshot(bounded, m_muted);
}

void AudioBackend::setVolumeMute(bool value)
{
    if (m_bridge)
        m_bridge->setMuted(value);
    updateFromSnapshot(m_volume, value);
}

void AudioBackend::updateFromSnapshot(double volume, bool muted)
{
    const double bounded = qBound(0.0, volume, 1.0);
    if (!qFuzzyCompare(m_volume, bounded)) {
        m_volume = bounded;
        emit volumeChanged();
    }
    if (m_muted != muted) {
        m_muted = muted;
        emit mutedChanged();
    }
}

#include "androidmediabridge.h"

#ifdef Q_OS_ANDROID
#include <QCoreApplication>

AndroidMediaBridge::AndroidMediaBridge()
{
    const QJniObject context = QNativeInterface::QAndroidApplication::context();
    if (context.isValid()) {
        m_bridge = QJniObject(
            "com/nesg/aaos/mediaplayer/BluetoothMediaBridge",
            "(Landroid/content/Context;)V",
            context.object<jobject>());
    }
}

bool AndroidMediaBridge::isValid() const
{
    return m_bridge.isValid();
}

QString AndroidMediaBridge::snapshot() const
{
    return m_bridge.isValid()
        ? m_bridge.callObjectMethod(
              "getSnapshot", "()Ljava/lang/String;").toString()
        : QString();
}

void AndroidMediaBridge::play()
{
    if (m_bridge.isValid()) m_bridge.callMethod<void>("play");
}

void AndroidMediaBridge::pause()
{
    if (m_bridge.isValid()) m_bridge.callMethod<void>("pause");
}

void AndroidMediaBridge::stop()
{
    if (m_bridge.isValid()) m_bridge.callMethod<void>("stop");
}

void AndroidMediaBridge::next()
{
    if (m_bridge.isValid()) m_bridge.callMethod<void>("next");
}

void AndroidMediaBridge::previous()
{
    if (m_bridge.isValid()) m_bridge.callMethod<void>("previous");
}

void AndroidMediaBridge::seekTo(qint64 positionMs)
{
    if (m_bridge.isValid())
        m_bridge.callMethod<void>("seekTo", "(J)V", jlong(positionMs));
}

void AndroidMediaBridge::setRepeatMode(const QString &mode)
{
    if (!m_bridge.isValid())
        return;
    const QJniObject value = QJniObject::fromString(mode);
    m_bridge.callMethod<void>(
        "setRepeatMode", "(Ljava/lang/String;)V", value.object<jstring>());
}

void AndroidMediaBridge::setShuffle(bool enabled)
{
    if (m_bridge.isValid())
        m_bridge.callMethod<void>("setShuffle", "(Z)V", enabled);
}

void AndroidMediaBridge::setVolume(double volume)
{
    if (m_bridge.isValid())
        m_bridge.callMethod<void>("setVolume", "(D)V", jdouble(volume));
}

void AndroidMediaBridge::setMuted(bool muted)
{
    if (m_bridge.isValid())
        m_bridge.callMethod<void>("setMuted", "(Z)V", muted);
}

#else

AndroidMediaBridge::AndroidMediaBridge() = default;
bool AndroidMediaBridge::isValid() const { return false; }
QString AndroidMediaBridge::snapshot() const { return {}; }
void AndroidMediaBridge::play() {}
void AndroidMediaBridge::pause() {}
void AndroidMediaBridge::stop() {}
void AndroidMediaBridge::next() {}
void AndroidMediaBridge::previous() {}
void AndroidMediaBridge::seekTo(qint64) {}
void AndroidMediaBridge::setRepeatMode(const QString &) {}
void AndroidMediaBridge::setShuffle(bool) {}
void AndroidMediaBridge::setVolume(double) {}
void AndroidMediaBridge::setMuted(bool) {}

#endif

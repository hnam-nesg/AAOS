#pragma once

#include <QString>

#ifdef Q_OS_ANDROID
#include <QJniObject>
#endif

class AndroidMediaBridge
{
public:
    AndroidMediaBridge();

    bool isValid() const;
    QString snapshot() const;
    void play();
    void pause();
    void stop();
    void next();
    void previous();
    void seekTo(qint64 positionMs);
    void setRepeatMode(const QString &mode);
    void setShuffle(bool enabled);
    void setVolume(double volume);
    void setMuted(bool muted);

private:
#ifdef Q_OS_ANDROID
    QJniObject m_bridge;
#endif
};

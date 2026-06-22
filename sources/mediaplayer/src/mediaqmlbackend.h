#pragma once

#include <QObject>

#include "androidmediabridge.h"
#include "mediabackend.h"

class MediaQmlBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(MediaBackend *player READ player CONSTANT)
    Q_PROPERTY(AudioBackend *audio READ audio CONSTANT)

public:
    explicit MediaQmlBackend(QObject *parent = nullptr);

    MediaBackend *player() { return &m_player; }
    AudioBackend *audio() { return &m_audio; }

private:
    AndroidMediaBridge m_bridge;
    MediaBackend m_player;
    AudioBackend m_audio;
};

#include "socialbackend.h"

void SocialBackend::setYoutubePlaying(bool playing)
{
    if (m_youtubePlaying == playing)
        return;
    m_youtubePlaying = playing;
    emit youtubePlayingChanged();
}

void SocialBackend::search(const QString &type,
                           const QString &query,
                           bool autoClickFirst)
{
    emit searchRequested(type, query, autoClickFirst);
}

void SocialBackend::pause()
{
    emit pauseYoutubeRequested();
}

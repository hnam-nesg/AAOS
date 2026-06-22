#pragma once

#include <QObject>
#include <QString>

class SocialBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool youtubePlaying READ youtubePlaying NOTIFY youtubePlayingChanged)

public:
    explicit SocialBackend(QObject *parent = nullptr) : QObject(parent) {}

    bool youtubePlaying() const { return m_youtubePlaying; }

    Q_INVOKABLE void setYoutubePlaying(bool playing);
    Q_INVOKABLE void search(const QString &type,
                            const QString &query,
                            bool autoClickFirst = false);
    Q_INVOKABLE void pause();

signals:
    void youtubePlayingChanged();
    void searchRequested(const QString &type,
                         const QString &query,
                         bool autoClickFirst);
    void pauseYoutubeRequested();

private:
    bool m_youtubePlaying = false;
};

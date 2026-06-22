#pragma once

#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariantMap>

class AndroidMediaBridge;

class MediaBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString artworkUrl READ artworkUrl NOTIFY artworkChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    explicit MediaBackend(AndroidMediaBridge *bridge, QObject *parent = nullptr);

    bool connected() const { return m_connected; }
    QString status() const { return m_status; }
    QString artworkUrl() const { return m_artworkUrl; }
    QString errorMessage() const { return m_errorMessage; }

    Q_INVOKABLE void start();
    Q_INVOKABLE void connect() { start(); }
    Q_INVOKABLE void disconnect() {}
    Q_INVOKABLE void connectBluetooth() { start(); }
    Q_INVOKABLE void disconnectBluetooth() {}
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void next();
    Q_INVOKABLE void seek(int milliseconds);
    Q_INVOKABLE void refreshPosition();
    Q_INVOKABLE void fastforward(int milliseconds);
    Q_INVOKABLE void rewind(int milliseconds);
    Q_INVOKABLE void picktrack(int) {}
    Q_INVOKABLE void volume(int) {}
    Q_INVOKABLE void loop(const QString &state);
    Q_INVOKABLE void shuffle(bool enabled);

signals:
    void metadataChanged(const QVariantMap &metadata);
    void connectedChanged(bool connected);
    void statusChanged(const QString &status);
    void artworkChanged();
    void errorMessageChanged();

private:
    void refresh();
    void setConnected(bool connected);
    void setStatus(const QString &status);
    void setArtworkUrl(const QString &artworkUrl);
    void setErrorMessage(const QString &message);

    AndroidMediaBridge *m_bridge = nullptr;
    QTimer m_refreshTimer;
    bool m_connected = false;
    QString m_status = QStringLiteral("stopped");
    QString m_artworkUrl;
    QString m_errorMessage;
    qint64 m_positionMs = 0;
};

class AudioBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(bool muted READ muted WRITE setVolumeMute NOTIFY mutedChanged)

public:
    explicit AudioBackend(AndroidMediaBridge *bridge, QObject *parent = nullptr);

    double volume() const { return m_volume; }
    bool muted() const { return m_muted; }

    Q_INVOKABLE void setVolume(double value);
    Q_INVOKABLE void setVolumeMute(bool value);
    void updateFromSnapshot(double volume, bool muted);

signals:
    void volumeChanged();
    void mutedChanged();

private:
    AndroidMediaBridge *m_bridge = nullptr;
    double m_volume = 0.5;
    bool m_muted = false;
};

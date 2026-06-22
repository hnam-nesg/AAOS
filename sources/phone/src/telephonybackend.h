#pragma once

#include <QObject>
#include <QString>

class TelephonyBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(bool online READ online NOTIFY onlineChanged)
    Q_PROPERTY(QString callState READ callState NOTIFY callStateChanged)
    Q_PROPERTY(QString callClip READ callClip NOTIFY callClipChanged)
    Q_PROPERTY(QString callColp READ callColp NOTIFY callColpChanged)
    Q_PROPERTY(QString bluetoothAddress READ bluetoothAddress NOTIFY bluetoothAddressChanged)

public:
    explicit TelephonyBackend(QObject *parent = nullptr);

    bool connected() const { return m_connected; }
    bool online() const { return m_online; }
    QString callState() const { return m_callState; }
    QString callClip() const { return m_callClip; }
    QString callColp() const { return m_callColp; }
    QString bluetoothAddress() const { return {}; }

    Q_INVOKABLE bool autoSelectBluetoothDevice() { return true; }
    Q_INVOKABLE void setBluetoothDevice(const QString &) {}
    Q_INVOKABLE bool dial(const QString &number);
    Q_INVOKABLE void answer();
    Q_INVOKABLE void hangup();
    Q_INVOKABLE void simulateIncomingCall(const QString &number);

signals:
    void connectedChanged();
    void onlineChanged();
    void callStateChanged(const QString &state);
    void callClipChanged();
    void callColpChanged();
    void bluetoothAddressChanged();

private:
    void setCallState(const QString &state);

    bool m_connected = true;
    bool m_online = true;
    QString m_callState = QStringLiteral("incoming");
    QString m_callClip = QStringLiteral("090 123 4567");
    QString m_callColp;
};

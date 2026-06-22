#pragma once

#include <QObject>
#include <QString>

#ifdef Q_OS_ANDROID
#include <QJniObject>
#endif

class AndroidConnectivityBridge : public QObject
{
    Q_OBJECT

public:
    explicit AndroidConnectivityBridge(QObject *parent = nullptr);

    bool isValid() const;

    QString bluetoothSnapshot() const;
    bool setBluetoothEnabled(bool enabled);
    bool startBluetoothDiscovery();
    bool stopBluetoothDiscovery();
    bool setBluetoothDiscoverable(bool discoverable);
    bool pairBluetooth(const QString &address);
    bool connectBluetooth(const QString &address);
    bool disconnectBluetooth(const QString &address);
    bool removeBluetoothBond(const QString &address);

    QString wifiSnapshot() const;
    bool setWifiEnabled(bool enabled);
    bool startWifiScan();
    bool connectWifi(const QString &ssid, const QString &password, const QString &security);
    bool disconnectWifi();
    bool forgetWifi(const QString &ssid);

private:
#ifdef Q_OS_ANDROID
    bool callBoolean(const char *method, const char *signature) const;
    bool callBoolean(const char *method, const QString &argument) const;

    QJniObject m_bridge;
#endif
};

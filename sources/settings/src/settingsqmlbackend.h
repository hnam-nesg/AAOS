#pragma once

#include <QObject>

#include "androidconnectivitybridge.h"
#include "assistantsettingsmanager.h"
#include "bluetoothbackend.h"
#include "wifibackend.h"

class SettingsQmlBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(BluetoothBackend *bluetooth READ bluetooth CONSTANT)
    Q_PROPERTY(BluetoothDeviceModel *pairedModel READ pairedModel CONSTANT)
    Q_PROPERTY(BluetoothDeviceModel *discoveryModel READ discoveryModel CONSTANT)
    Q_PROPERTY(WifiBackend *wifi READ wifi CONSTANT)
    Q_PROPERTY(WifiNetworkModel *wifiNetworkModel READ wifiNetworkModel CONSTANT)
    Q_PROPERTY(AssistantSettingsManager *assistantSettings READ assistantSettings CONSTANT)

public:
    explicit SettingsQmlBackend(QObject *parent = nullptr);

    BluetoothBackend *bluetooth() { return &m_bluetooth; }
    BluetoothDeviceModel *pairedModel() { return &m_pairedModel; }
    BluetoothDeviceModel *discoveryModel() { return &m_discoveryModel; }
    WifiBackend *wifi() { return &m_wifi; }
    WifiNetworkModel *wifiNetworkModel() { return &m_wifiNetworkModel; }
    AssistantSettingsManager *assistantSettings() { return &m_assistantSettings; }

private:
    AndroidConnectivityBridge m_connectivityBridge;
    BluetoothDeviceModel m_pairedModel;
    BluetoothDeviceModel m_discoveryModel;
    BluetoothBackend m_bluetooth;
    WifiNetworkModel m_wifiNetworkModel;
    WifiBackend m_wifi;
    AssistantSettingsManager m_assistantSettings;
};

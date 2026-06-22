#include "settingsqmlbackend.h"

SettingsQmlBackend::SettingsQmlBackend(QObject *parent)
    : QObject(parent)
    , m_connectivityBridge(this)
    , m_pairedModel(this)
    , m_discoveryModel(this)
    , m_bluetooth(
          &m_pairedModel, &m_discoveryModel, &m_connectivityBridge, this)
    , m_wifiNetworkModel(this)
    , m_wifi(&m_wifiNetworkModel, &m_connectivityBridge, this)
    , m_assistantSettings(this)
{
}

#include "androidconnectivitybridge.h"

#ifdef Q_OS_ANDROID
#include <QCoreApplication>

AndroidConnectivityBridge::AndroidConnectivityBridge(QObject *parent)
    : QObject(parent)
{
    const QJniObject context = QNativeInterface::QAndroidApplication::context();
    if (context.isValid()) {
        m_bridge = QJniObject(
            "com/nesg/aaos/settings/ConnectivityBridge",
            "(Landroid/content/Context;)V",
            context.object<jobject>());
    }
}

bool AndroidConnectivityBridge::isValid() const
{
    return m_bridge.isValid();
}

QString AndroidConnectivityBridge::bluetoothSnapshot() const
{
    return m_bridge.isValid()
        ? m_bridge.callObjectMethod(
              "getBluetoothSnapshot", "()Ljava/lang/String;").toString()
        : QString();
}

bool AndroidConnectivityBridge::setBluetoothEnabled(bool enabled)
{
    return m_bridge.isValid()
        && m_bridge.callMethod<jboolean>("setBluetoothEnabled", "(Z)Z", enabled);
}

bool AndroidConnectivityBridge::startBluetoothDiscovery()
{
    return callBoolean("startBluetoothDiscovery", "()Z");
}

bool AndroidConnectivityBridge::stopBluetoothDiscovery()
{
    return callBoolean("stopBluetoothDiscovery", "()Z");
}

bool AndroidConnectivityBridge::setBluetoothDiscoverable(bool discoverable)
{
    return m_bridge.isValid()
        && m_bridge.callMethod<jboolean>(
               "setBluetoothDiscoverable", "(Z)Z", discoverable);
}

bool AndroidConnectivityBridge::pairBluetooth(const QString &address)
{
    return callBoolean("pairBluetooth", address);
}

bool AndroidConnectivityBridge::connectBluetooth(const QString &address)
{
    return callBoolean("connectBluetooth", address);
}

bool AndroidConnectivityBridge::disconnectBluetooth(const QString &address)
{
    return callBoolean("disconnectBluetooth", address);
}

bool AndroidConnectivityBridge::removeBluetoothBond(const QString &address)
{
    return callBoolean("removeBluetoothBond", address);
}

QString AndroidConnectivityBridge::wifiSnapshot() const
{
    return m_bridge.isValid()
        ? m_bridge.callObjectMethod(
              "getWifiSnapshot", "()Ljava/lang/String;").toString()
        : QString();
}

bool AndroidConnectivityBridge::setWifiEnabled(bool enabled)
{
    return m_bridge.isValid()
        && m_bridge.callMethod<jboolean>("setWifiEnabled", "(Z)Z", enabled);
}

bool AndroidConnectivityBridge::startWifiScan()
{
    return callBoolean("startWifiScan", "()Z");
}

bool AndroidConnectivityBridge::connectWifi(
    const QString &ssid, const QString &password, const QString &security)
{
    if (!m_bridge.isValid())
        return false;

    const QJniObject javaSsid = QJniObject::fromString(ssid);
    const QJniObject javaPassword = QJniObject::fromString(password);
    const QJniObject javaSecurity = QJniObject::fromString(security);
    return m_bridge.callMethod<jboolean>(
        "connectWifi",
        "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Z",
        javaSsid.object<jstring>(),
        javaPassword.object<jstring>(),
        javaSecurity.object<jstring>());
}

bool AndroidConnectivityBridge::disconnectWifi()
{
    return callBoolean("disconnectWifi", "()Z");
}

bool AndroidConnectivityBridge::forgetWifi(const QString &ssid)
{
    return callBoolean("forgetWifi", ssid);
}

bool AndroidConnectivityBridge::callBoolean(
    const char *method, const char *signature) const
{
    return m_bridge.isValid()
        && m_bridge.callMethod<jboolean>(method, signature);
}

bool AndroidConnectivityBridge::callBoolean(
    const char *method, const QString &argument) const
{
    if (!m_bridge.isValid())
        return false;

    const QJniObject javaArgument = QJniObject::fromString(argument);
    return m_bridge.callMethod<jboolean>(
        method, "(Ljava/lang/String;)Z", javaArgument.object<jstring>());
}

#else

AndroidConnectivityBridge::AndroidConnectivityBridge(QObject *parent)
    : QObject(parent)
{
}

bool AndroidConnectivityBridge::isValid() const { return false; }
QString AndroidConnectivityBridge::bluetoothSnapshot() const { return {}; }
bool AndroidConnectivityBridge::setBluetoothEnabled(bool) { return false; }
bool AndroidConnectivityBridge::startBluetoothDiscovery() { return false; }
bool AndroidConnectivityBridge::stopBluetoothDiscovery() { return false; }
bool AndroidConnectivityBridge::setBluetoothDiscoverable(bool) { return false; }
bool AndroidConnectivityBridge::pairBluetooth(const QString &) { return false; }
bool AndroidConnectivityBridge::connectBluetooth(const QString &) { return false; }
bool AndroidConnectivityBridge::disconnectBluetooth(const QString &) { return false; }
bool AndroidConnectivityBridge::removeBluetoothBond(const QString &) { return false; }
QString AndroidConnectivityBridge::wifiSnapshot() const { return {}; }
bool AndroidConnectivityBridge::setWifiEnabled(bool) { return false; }
bool AndroidConnectivityBridge::startWifiScan() { return false; }
bool AndroidConnectivityBridge::connectWifi(
    const QString &, const QString &, const QString &) { return false; }
bool AndroidConnectivityBridge::disconnectWifi() { return false; }
bool AndroidConnectivityBridge::forgetWifi(const QString &) { return false; }

#endif

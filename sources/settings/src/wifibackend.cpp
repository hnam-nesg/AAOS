#include "wifibackend.h"

#include "androidconnectivitybridge.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

WifiNetworkModel::WifiNetworkModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int WifiNetworkModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_networks.size();
}

QVariant WifiNetworkModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_networks.size())
        return {};

    const WifiNetwork &network = m_networks.at(index.row());
    switch (role) {
    case SsidRole: return network.ssid;
    case BssidRole: return network.bssid;
    case SecurityRole: return network.security;
    case LevelRole: return network.level;
    case FrequencyRole: return network.frequency;
    case SecuredRole: return network.secured;
    case KnownRole: return network.known;
    case ConnectedRole: return network.connected;
    default: return {};
    }
}

QHash<int, QByteArray> WifiNetworkModel::roleNames() const
{
    return {
        {SsidRole, "ssid"},
        {BssidRole, "bssid"},
        {SecurityRole, "security"},
        {LevelRole, "level"},
        {FrequencyRole, "frequency"},
        {SecuredRole, "secured"},
        {KnownRole, "known"},
        {ConnectedRole, "connected"}
    };
}

void WifiNetworkModel::setNetworks(QVector<WifiNetwork> networks)
{
    beginResetModel();
    m_networks = std::move(networks);
    endResetModel();
}

WifiBackend::WifiBackend(WifiNetworkModel *networkModel,
                         AndroidConnectivityBridge *bridge,
                         QObject *parent)
    : QObject(parent)
    , m_networkModel(networkModel)
    , m_bridge(bridge)
{
    m_refreshTimer.setInterval(1500);
    QObject::connect(
        &m_refreshTimer, &QTimer::timeout, this, &WifiBackend::refresh);
    m_refreshTimer.start();
    refresh();
}

void WifiBackend::refresh()
{
    if (!m_bridge || !m_bridge->isValid()) {
        if (m_ready) {
            m_ready = false;
            emit readyChanged();
        }
        setStatusMessage(QStringLiteral("Không thể truy cập dịch vụ Wi‑Fi Android"));
        return;
    }

    const QJsonDocument document =
        QJsonDocument::fromJson(m_bridge->wifiSnapshot().toUtf8());
    if (!document.isObject()) {
        setStatusMessage(QStringLiteral("Dữ liệu Wi‑Fi không hợp lệ"));
        return;
    }

    const QJsonObject root = document.object();
    const bool readyValue = root.value(QStringLiteral("ready")).toBool();
    const bool enabledValue = root.value(QStringLiteral("enabled")).toBool();
    const bool scanningValue = root.value(QStringLiteral("scanning")).toBool();

    if (m_ready != readyValue) {
        m_ready = readyValue;
        emit readyChanged();
    }
    if (m_enabled != enabledValue) {
        m_enabled = enabledValue;
        emit enabledChanged();
    }
    if (m_scanning != scanningValue) {
        m_scanning = scanningValue;
        emit scanningChanged();
    }

    const QString connectedSsid =
        root.value(QStringLiteral("connectedSsid")).toString();
    const QString connectedBssid =
        root.value(QStringLiteral("connectedBssid")).toString();
    const QString ipAddress =
        root.value(QStringLiteral("ipAddress")).toString();
    const int rssi = root.value(QStringLiteral("rssi")).toInt(-127);
    const int frequency = root.value(QStringLiteral("frequency")).toInt();
    const int linkSpeed = root.value(QStringLiteral("linkSpeed")).toInt();

    if (m_connectedSsid != connectedSsid
        || m_connectedBssid != connectedBssid
        || m_ipAddress != ipAddress
        || m_rssi != rssi
        || m_frequency != frequency
        || m_linkSpeed != linkSpeed) {
        m_connectedSsid = connectedSsid;
        m_connectedBssid = connectedBssid;
        m_ipAddress = ipAddress;
        m_rssi = rssi;
        m_frequency = frequency;
        m_linkSpeed = linkSpeed;
        emit connectionChanged();
    }

    if (m_networkModel) {
        m_networkModel->setNetworks(
            networksFromJson(root.value(QStringLiteral("networks")).toArray()));
    }
    setStatusMessage(root.value(QStringLiteral("error")).toString());
}

void WifiBackend::scan()
{
    if (!m_bridge || !m_enabled)
        return;

    if (!m_bridge->startWifiScan()) {
        refresh();
        emit errorOccurred(m_statusMessage);
        return;
    }
    setStatusMessage(QStringLiteral("Đang quét mạng Wi‑Fi..."));
    scheduleFastRefresh();
}

void WifiBackend::connectNetwork(
    const QString &ssid, const QString &password, const QString &security)
{
    if (!m_bridge || ssid.isEmpty())
        return;

    const bool accepted = m_bridge->connectWifi(ssid, password, security);
    setStatusMessage(accepted
        ? QStringLiteral("Đang kết nối %1...").arg(ssid)
        : QStringLiteral("Không thể kết nối %1").arg(ssid));
    scheduleFastRefresh();
}

void WifiBackend::disconnectNetwork()
{
    if (!m_bridge)
        return;
    const bool accepted = m_bridge->disconnectWifi();
    setStatusMessage(accepted
        ? QStringLiteral("Đang ngắt kết nối Wi‑Fi...")
        : QStringLiteral("Không thể ngắt kết nối Wi‑Fi"));
    scheduleFastRefresh();
}

void WifiBackend::forgetNetwork(const QString &ssid)
{
    if (!m_bridge || ssid.isEmpty())
        return;
    const bool accepted = m_bridge->forgetWifi(ssid);
    setStatusMessage(accepted
        ? QStringLiteral("Đã quên mạng %1").arg(ssid)
        : QStringLiteral("Không thể quên mạng %1").arg(ssid));
    scheduleFastRefresh();
}

void WifiBackend::setEnabled(bool enabled)
{
    if (!m_bridge || m_enabled == enabled)
        return;
    if (!m_bridge->setWifiEnabled(enabled)) {
        setStatusMessage(QStringLiteral("Không thể thay đổi trạng thái Wi‑Fi"));
        emit errorOccurred(m_statusMessage);
    }
    scheduleFastRefresh();
}

void WifiBackend::setStatusMessage(const QString &message)
{
    if (m_statusMessage == message)
        return;
    m_statusMessage = message;
    emit statusMessageChanged();
}

void WifiBackend::scheduleFastRefresh()
{
    QTimer::singleShot(300, this, &WifiBackend::refresh);
    QTimer::singleShot(1500, this, &WifiBackend::refresh);
    QTimer::singleShot(4000, this, &WifiBackend::refresh);
    QTimer::singleShot(8000, this, &WifiBackend::refresh);
}

QVector<WifiNetwork> WifiBackend::networksFromJson(const QJsonArray &array)
{
    QVector<WifiNetwork> networks;
    networks.reserve(array.size());
    for (const QJsonValue &value : array) {
        const QJsonObject item = value.toObject();
        WifiNetwork network;
        network.ssid = item.value(QStringLiteral("ssid")).toString();
        network.bssid = item.value(QStringLiteral("bssid")).toString();
        network.security = item.value(QStringLiteral("security")).toString();
        network.level = item.value(QStringLiteral("level")).toInt(-127);
        network.frequency = item.value(QStringLiteral("frequency")).toInt();
        network.secured = item.value(QStringLiteral("secured")).toBool();
        network.known = item.value(QStringLiteral("known")).toBool();
        network.connected = item.value(QStringLiteral("connected")).toBool();
        networks.append(std::move(network));
    }
    return networks;
}

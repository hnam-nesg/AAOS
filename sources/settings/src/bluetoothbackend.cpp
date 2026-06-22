#include "bluetoothbackend.h"

#include "androidconnectivitybridge.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

BluetoothDeviceModel::BluetoothDeviceModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int BluetoothDeviceModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_devices.size();
}

QVariant BluetoothDeviceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_devices.size())
        return {};

    const BluetoothDevice &device = m_devices.at(index.row());
    switch (role) {
    case IdRole: return device.id;
    case NameRole: return device.name;
    case AddressRole: return device.address;
    case PairedRole: return device.paired;
    case ConnectedRole: return device.connected;
    case RssiRole: return device.rssi;
    default: return {};
    }
}

QHash<int, QByteArray> BluetoothDeviceModel::roleNames() const
{
    return {
        {IdRole, "id"},
        {NameRole, "name"},
        {AddressRole, "address"},
        {PairedRole, "paired"},
        {ConnectedRole, "connected"},
        {RssiRole, "rssi"}
    };
}

void BluetoothDeviceModel::setDevices(QVector<BluetoothDevice> devices)
{
    beginResetModel();
    m_devices = std::move(devices);
    endResetModel();
}

BluetoothBackend::BluetoothBackend(BluetoothDeviceModel *pairedModel,
                                   BluetoothDeviceModel *discoveryModel,
                                   AndroidConnectivityBridge *bridge,
                                   QObject *parent)
    : QObject(parent)
    , m_pairedModel(pairedModel)
    , m_discoveryModel(discoveryModel)
    , m_bridge(bridge)
{
    m_refreshTimer.setInterval(1200);
    QObject::connect(&m_refreshTimer, &QTimer::timeout,
                     this, &BluetoothBackend::refresh_devices);
    m_refreshTimer.start();
    refresh_devices();
}

void BluetoothBackend::refresh_devices()
{
    if (!m_bridge || !m_bridge->isValid()) {
        if (m_ready) {
            m_ready = false;
            emit readyChanged();
        }
        setStatusMessage(QStringLiteral("Không thể truy cập dịch vụ Bluetooth Android"));
        return;
    }

    const QJsonDocument document =
        QJsonDocument::fromJson(m_bridge->bluetoothSnapshot().toUtf8());
    if (!document.isObject()) {
        setStatusMessage(QStringLiteral("Dữ liệu Bluetooth không hợp lệ"));
        return;
    }

    const QJsonObject root = document.object();
    const bool readyValue = root.value(QStringLiteral("ready")).toBool();
    const bool powerValue = root.value(QStringLiteral("enabled")).toBool();
    const bool discoveringValue = root.value(QStringLiteral("discovering")).toBool();
    const bool discoverableValue = root.value(QStringLiteral("discoverable")).toBool();

    if (m_ready != readyValue) {
        m_ready = readyValue;
        emit readyChanged();
    }
    if (m_power != powerValue) {
        m_power = powerValue;
        emit powerChanged(m_power);
    }
    if (m_discovering != discoveringValue) {
        m_discovering = discoveringValue;
        emit discoveringChanged();
    }
    if (m_discoverable != discoverableValue) {
        m_discoverable = discoverableValue;
        emit discoverableChanged(m_discoverable);
    }

    if (m_pairedModel) {
        m_pairedModel->setDevices(
            devicesFromJson(root.value(QStringLiteral("paired")).toArray()));
    }
    if (m_discoveryModel) {
        m_discoveryModel->setDevices(
            devicesFromJson(root.value(QStringLiteral("available")).toArray()));
    }

    setStatusMessage(root.value(QStringLiteral("error")).toString());
}

void BluetoothBackend::start_discovery()
{
    if (!m_bridge || !m_power)
        return;

    if (!m_bridge->startBluetoothDiscovery()) {
        refresh_devices();
        emit errorOccurred(m_statusMessage);
        return;
    }
    setStatusMessage(QStringLiteral("Đang quét thiết bị Bluetooth..."));
    scheduleFastRefresh();
}

void BluetoothBackend::stop_discovery()
{
    if (!m_bridge)
        return;
    m_bridge->stopBluetoothDiscovery();
    scheduleFastRefresh();
}

void BluetoothBackend::pair(const QString &id)
{
    if (!m_bridge || id.isEmpty())
        return;
    const bool accepted = m_bridge->pairBluetooth(id);
    setStatusMessage(accepted
        ? QStringLiteral("Đã gửi yêu cầu ghép đôi")
        : QStringLiteral("Không thể ghép đôi thiết bị"));
    scheduleFastRefresh();
}

void BluetoothBackend::connect(const QString &id)
{
    if (!m_bridge || id.isEmpty())
        return;
    const bool accepted = m_bridge->connectBluetooth(id);
    setStatusMessage(accepted
        ? QStringLiteral("Đang kết nối thiết bị Bluetooth...")
        : QStringLiteral("Không thể gửi yêu cầu kết nối"));
    scheduleFastRefresh();
}

void BluetoothBackend::disconnect(const QString &id)
{
    if (!m_bridge || id.isEmpty())
        return;
    const bool accepted = m_bridge->disconnectBluetooth(id);
    setStatusMessage(accepted
        ? QStringLiteral("Đang ngắt kết nối Bluetooth...")
        : QStringLiteral("Không thể ngắt kết nối"));
    scheduleFastRefresh();
}

void BluetoothBackend::remove(const QString &id)
{
    if (!m_bridge || id.isEmpty())
        return;
    const bool accepted = m_bridge->removeBluetoothBond(id);
    setStatusMessage(accepted
        ? QStringLiteral("Đã yêu cầu quên thiết bị")
        : QStringLiteral("Không thể quên thiết bị"));
    scheduleFastRefresh();
}

void BluetoothBackend::setPower(bool state)
{
    if (!m_bridge || m_power == state)
        return;
    if (!m_bridge->setBluetoothEnabled(state)) {
        setStatusMessage(QStringLiteral("Không thể thay đổi trạng thái Bluetooth"));
        emit errorOccurred(m_statusMessage);
    }
    scheduleFastRefresh();
}

void BluetoothBackend::setDiscoverable(bool state)
{
    if (!m_bridge || m_discoverable == state)
        return;
    if (!m_bridge->setBluetoothDiscoverable(state)) {
        setStatusMessage(QStringLiteral("Không thể đổi chế độ hiển thị Bluetooth"));
    }
    scheduleFastRefresh();
}

void BluetoothBackend::setStatusMessage(const QString &message)
{
    if (m_statusMessage == message)
        return;
    m_statusMessage = message;
    emit statusMessageChanged();
}

void BluetoothBackend::scheduleFastRefresh()
{
    QTimer::singleShot(250, this, &BluetoothBackend::refresh_devices);
    QTimer::singleShot(1200, this, &BluetoothBackend::refresh_devices);
    QTimer::singleShot(3000, this, &BluetoothBackend::refresh_devices);
}

QVector<BluetoothDevice> BluetoothBackend::devicesFromJson(const QJsonArray &array)
{
    QVector<BluetoothDevice> devices;
    devices.reserve(array.size());
    for (const QJsonValue &value : array) {
        const QJsonObject item = value.toObject();
        BluetoothDevice device;
        device.id = item.value(QStringLiteral("id")).toString();
        device.name = item.value(QStringLiteral("name")).toString();
        device.address = item.value(QStringLiteral("address")).toString();
        device.paired = item.value(QStringLiteral("paired")).toBool();
        device.connected = item.value(QStringLiteral("connected")).toBool();
        device.rssi = item.value(QStringLiteral("rssi")).toInt();
        devices.append(std::move(device));
    }
    return devices;
}

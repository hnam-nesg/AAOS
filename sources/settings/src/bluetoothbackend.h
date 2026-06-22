#pragma once

#include <QAbstractListModel>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVector>

class AndroidConnectivityBridge;
class QJsonArray;

struct BluetoothDevice
{
    QString id;
    QString name;
    QString address;
    bool paired = false;
    bool connected = false;
    int rssi = 0;
};

class BluetoothDeviceModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Role {
        IdRole = Qt::UserRole + 1,
        NameRole,
        AddressRole,
        PairedRole,
        ConnectedRole,
        RssiRole
    };

    explicit BluetoothDeviceModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setDevices(QVector<BluetoothDevice> devices);

private:
    QVector<BluetoothDevice> m_devices;
};

class BluetoothBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool discovering READ discovering NOTIFY discoveringChanged)
    Q_PROPERTY(bool power READ power WRITE setPower NOTIFY powerChanged)
    Q_PROPERTY(bool discoverable READ discoverable WRITE setDiscoverable NOTIFY discoverableChanged)
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    BluetoothBackend(BluetoothDeviceModel *pairedModel,
                     BluetoothDeviceModel *discoveryModel,
                     AndroidConnectivityBridge *bridge,
                     QObject *parent = nullptr);

    bool discovering() const { return m_discovering; }
    bool power() const { return m_power; }
    bool discoverable() const { return m_discoverable; }
    bool ready() const { return m_ready; }
    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE void start() { refresh_devices(); }
    Q_INVOKABLE void refresh_devices();
    Q_INVOKABLE void start_discovery();
    Q_INVOKABLE void stop_discovery();
    Q_INVOKABLE void pair(const QString &id);
    Q_INVOKABLE void connect(const QString &id);
    Q_INVOKABLE void disconnect(const QString &id);
    Q_INVOKABLE void remove(const QString &id);
    Q_INVOKABLE void setPower(bool state);
    Q_INVOKABLE void setDiscoverable(bool state);
    Q_INVOKABLE void send_confirmation(int) {}

signals:
    void discoveringChanged();
    void powerChanged(bool state);
    void discoverableChanged(bool state);
    void readyChanged();
    void statusMessageChanged();
    void requestConfirmationEvent(int pincode);
    void errorOccurred(const QString &message);

private:
    void setStatusMessage(const QString &message);
    void scheduleFastRefresh();
    static QVector<BluetoothDevice> devicesFromJson(const QJsonArray &array);

    BluetoothDeviceModel *m_pairedModel = nullptr;
    BluetoothDeviceModel *m_discoveryModel = nullptr;
    AndroidConnectivityBridge *m_bridge = nullptr;
    QTimer m_refreshTimer;
    bool m_discovering = false;
    bool m_power = false;
    bool m_discoverable = false;
    bool m_ready = false;
    QString m_statusMessage;
};

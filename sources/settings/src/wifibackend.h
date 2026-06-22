#pragma once

#include <QAbstractListModel>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVector>

class AndroidConnectivityBridge;
class QJsonArray;

struct WifiNetwork
{
    QString ssid;
    QString bssid;
    QString security;
    int level = -127;
    int frequency = 0;
    bool secured = false;
    bool known = false;
    bool connected = false;
};

class WifiNetworkModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Role {
        SsidRole = Qt::UserRole + 1,
        BssidRole,
        SecurityRole,
        LevelRole,
        FrequencyRole,
        SecuredRole,
        KnownRole,
        ConnectedRole
    };

    explicit WifiNetworkModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setNetworks(QVector<WifiNetwork> networks);

private:
    QVector<WifiNetwork> m_networks;
};

class WifiBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(QString connectedSsid READ connectedSsid NOTIFY connectionChanged)
    Q_PROPERTY(QString connectedBssid READ connectedBssid NOTIFY connectionChanged)
    Q_PROPERTY(QString ipAddress READ ipAddress NOTIFY connectionChanged)
    Q_PROPERTY(int rssi READ rssi NOTIFY connectionChanged)
    Q_PROPERTY(int frequency READ frequency NOTIFY connectionChanged)
    Q_PROPERTY(int linkSpeed READ linkSpeed NOTIFY connectionChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    WifiBackend(WifiNetworkModel *networkModel,
                AndroidConnectivityBridge *bridge,
                QObject *parent = nullptr);

    bool enabled() const { return m_enabled; }
    bool scanning() const { return m_scanning; }
    bool ready() const { return m_ready; }
    QString connectedSsid() const { return m_connectedSsid; }
    QString connectedBssid() const { return m_connectedBssid; }
    QString ipAddress() const { return m_ipAddress; }
    int rssi() const { return m_rssi; }
    int frequency() const { return m_frequency; }
    int linkSpeed() const { return m_linkSpeed; }
    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void scan();
    Q_INVOKABLE void connectNetwork(
        const QString &ssid, const QString &password, const QString &security);
    Q_INVOKABLE void disconnectNetwork();
    Q_INVOKABLE void forgetNetwork(const QString &ssid);
    Q_INVOKABLE void setEnabled(bool enabled);

signals:
    void enabledChanged();
    void scanningChanged();
    void readyChanged();
    void connectionChanged();
    void statusMessageChanged();
    void errorOccurred(const QString &message);

private:
    void setStatusMessage(const QString &message);
    void scheduleFastRefresh();
    static QVector<WifiNetwork> networksFromJson(const QJsonArray &array);

    WifiNetworkModel *m_networkModel = nullptr;
    AndroidConnectivityBridge *m_bridge = nullptr;
    QTimer m_refreshTimer;
    bool m_enabled = false;
    bool m_scanning = false;
    bool m_ready = false;
    QString m_connectedSsid;
    QString m_connectedBssid;
    QString m_ipAddress;
    int m_rssi = -127;
    int m_frequency = 0;
    int m_linkSpeed = 0;
    QString m_statusMessage;
};

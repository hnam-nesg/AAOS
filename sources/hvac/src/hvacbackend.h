#pragma once

#include <QObject>
#include <QString>

class VehicleDataBackend : public QObject
{
    Q_OBJECT

public:
    explicit VehicleDataBackend(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE void authorize() {}
    Q_INVOKABLE void subscribe(const QString &, bool) {}
    Q_INVOKABLE void connect() {}

signals:
    void signalNotification(const QString &path, const QVariant &value, qint64 timestamp);
};

class HvacBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int seatDriver READ seatDriver WRITE setSeatDriver NOTIFY stateChanged)
    Q_PROPERTY(int seatPassenger READ seatPassenger WRITE setSeatPassenger NOTIFY stateChanged)
    Q_PROPERTY(int seatBehindDriver READ seatBehindDriver WRITE setSeatBehindDriver NOTIFY stateChanged)
    Q_PROPERTY(int seatBehindPassenger READ seatBehindPassenger WRITE setSeatBehindPassenger NOTIFY stateChanged)
    Q_PROPERTY(int fanSpeed READ fanSpeed WRITE setFanSpeed NOTIFY stateChanged)
    Q_PROPERTY(bool airAuto READ airAuto WRITE setAirAuto NOTIFY stateChanged)
    Q_PROPERTY(bool airCondition READ airCondition WRITE setAirCondition NOTIFY stateChanged)
    Q_PROPERTY(bool airRecir READ airRecir WRITE setAirRecir NOTIFY stateChanged)
    Q_PROPERTY(bool syncTemp READ syncTemp WRITE setSyncTemp NOTIFY stateChanged)
    Q_PROPERTY(QString airDistribution READ airDistribution WRITE setAirDistribution NOTIFY stateChanged)

public:
    explicit HvacBackend(QObject *parent = nullptr) : QObject(parent) {}

    int seatDriver() const { return m_seatDriver; }
    int seatPassenger() const { return m_seatPassenger; }
    int seatBehindDriver() const { return m_seatBehindDriver; }
    int seatBehindPassenger() const { return m_seatBehindPassenger; }
    int fanSpeed() const { return m_fanSpeed; }
    bool airAuto() const { return m_airAuto; }
    bool airCondition() const { return m_airCondition; }
    bool airRecir() const { return m_airRecir; }
    bool syncTemp() const { return m_syncTemp; }
    QString airDistribution() const { return m_airDistribution; }

    void setSeatDriver(int value);
    void setSeatPassenger(int value);
    void setSeatBehindDriver(int value);
    void setSeatBehindPassenger(int value);
    void setFanSpeed(int value);
    void setAirAuto(bool value);
    void setAirCondition(bool value);
    void setAirRecir(bool value);
    void setSyncTemp(bool value);
    void setAirDistribution(const QString &value);

signals:
    void stateChanged();

private:
    int m_seatDriver = 0;
    int m_seatPassenger = 0;
    int m_seatBehindDriver = 0;
    int m_seatBehindPassenger = 0;
    int m_fanSpeed = 0;
    bool m_airAuto = false;
    bool m_airCondition = false;
    bool m_airRecir = false;
    bool m_syncTemp = false;
    QString m_airDistribution = QStringLiteral("MIDDLE");
};

class HvacPageBridge : public QObject
{
    Q_OBJECT

public:
    explicit HvacPageBridge(QObject *parent = nullptr) : QObject(parent) {}
    Q_INVOKABLE void showPage(int pageIndex) { emit pageRequested(pageIndex); }

signals:
    void pageRequested(int pageIndex);
};

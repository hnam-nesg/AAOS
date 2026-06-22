#pragma once

#include <QObject>
#include <QString>

class NavigationBridge : public QObject
{
    Q_OBJECT

public:
    explicit NavigationBridge(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE bool navigateTo(const QString &destination);
    Q_INVOKABLE void publishRouteState(bool active,
                                       double currentLatitude,
                                       double currentLongitude,
                                       double startLatitude,
                                       double startLongitude,
                                       double destinationLatitude,
                                       double destinationLongitude,
                                       double heading,
                                       const QString &instruction,
                                       const QString &nextInstruction,
                                       const QString &distanceText,
                                       const QString &timeText,
                                       const QString &routePathJson,
                                       const QString &destinationName);

signals:
    void destinationRequested(const QString &destination);
    void routeStateChanged(bool active,
                           double currentLatitude,
                           double currentLongitude,
                           double startLatitude,
                           double startLongitude,
                           double destinationLatitude,
                           double destinationLongitude,
                           double heading,
                           const QString &instruction,
                           const QString &nextInstruction,
                           const QString &distanceText,
                           const QString &timeText,
                           const QString &routePathJson,
                           const QString &destinationName);
};

#pragma once

#include <QObject>
#include <QString>

class LauncherBackend : public QObject
{
    Q_OBJECT

public:
    explicit LauncherBackend(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE bool startApplication(const QString &appId);

signals:
    void applicationRequested(const QString &appId);
    void launchFailed(const QString &appId);
};

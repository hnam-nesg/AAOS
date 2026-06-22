#include "launcherbackend.h"

#include <QDebug>
#include <QHash>

#ifdef Q_OS_ANDROID
#include <QCoreApplication>
#include <QJniObject>
#endif

bool LauncherBackend::startApplication(const QString &appId)
{
    static const QHash<QString, QString> packages = {
        {QStringLiteral("homescreen"), QStringLiteral("com.nesg.aaos.homescreen")},
        {QStringLiteral("mediaplayer"), QStringLiteral("com.nesg.aaos.mediaplayer")},
        {QStringLiteral("navigation"), QStringLiteral("com.nesg.aaos.navigation")},
        {QStringLiteral("social"), QStringLiteral("com.nesg.aaos.social")},
        {QStringLiteral("settings"), QStringLiteral("com.nesg.aaos.settings")},
        {QStringLiteral("phone"), QStringLiteral("com.nesg.aaos.phone")},
        {QStringLiteral("drivemode"), QStringLiteral("com.nesg.aaos.drivemode")},
        {QStringLiteral("hvac"), QStringLiteral("com.nesg.aaos.hvac")},
        {QStringLiteral("light"), QStringLiteral("com.nesg.aaos.light")},
        {QStringLiteral("mirror"), QStringLiteral("com.nesg.aaos.mirror")},
        {QStringLiteral("steering"), QStringLiteral("com.nesg.aaos.steering")},
        {QStringLiteral("androidauto"), QStringLiteral("com.openautolink.app")}
    };

    emit applicationRequested(appId);
    const QString packageName = packages.value(appId);
    if (packageName.isEmpty()) {
        emit launchFailed(appId);
        return false;
    }

#ifdef Q_OS_ANDROID
    const QJniObject context(QNativeInterface::QAndroidApplication::context());
    const QJniObject packageManager =
        context.callObjectMethod("getPackageManager", "()Landroid/content/pm/PackageManager;");
    const QJniObject intent = packageManager.callObjectMethod(
        "getLaunchIntentForPackage",
        "(Ljava/lang/String;)Landroid/content/Intent;",
        QJniObject::fromString(packageName).object<jstring>());
    if (!intent.isValid()) {
        emit launchFailed(appId);
        return false;
    }

    constexpr jint flagActivityNewTask = 0x10000000;
    intent.callObjectMethod(
        "addFlags",
        "(I)Landroid/content/Intent;",
        flagActivityNewTask);
    context.callMethod<void>("startActivity", "(Landroid/content/Intent;)V", intent.object());
    return true;
#else
    qInfo() << "Requested Android package" << packageName;
    return true;
#endif
}

#include "navigationbridge.h"

bool NavigationBridge::navigateTo(const QString &destination)
{
    const QString normalized = destination.trimmed();
    if (normalized.isEmpty())
        return false;
    emit destinationRequested(normalized);
    return true;
}

void NavigationBridge::publishRouteState(bool active,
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
                                         const QString &destinationName)
{
    emit routeStateChanged(active,
                           currentLatitude,
                           currentLongitude,
                           startLatitude,
                           startLongitude,
                           destinationLatitude,
                           destinationLongitude,
                           heading,
                           instruction,
                           nextInstruction,
                           distanceText,
                           timeText,
                           routePathJson,
                           destinationName);
}

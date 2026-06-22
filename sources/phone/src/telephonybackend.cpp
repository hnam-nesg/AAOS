#include "telephonybackend.h"

TelephonyBackend::TelephonyBackend(QObject *parent)
    : QObject(parent)
{
}

bool TelephonyBackend::dial(const QString &number)
{
    const QString normalized = number.trimmed();
    if (normalized.isEmpty())
        return false;
    m_callClip = normalized;
    emit callClipChanged();
    setCallState(QStringLiteral("dialing"));
    return true;
}

void TelephonyBackend::answer()
{
    setCallState(QStringLiteral("active"));
}

void TelephonyBackend::hangup()
{
    setCallState(QStringLiteral("disconnected"));
}

void TelephonyBackend::simulateIncomingCall(const QString &number)
{
    m_callClip = number.trimmed().isEmpty()
            ? QStringLiteral("Unknown")
            : number.trimmed();
    emit callClipChanged();
    setCallState(QStringLiteral("incoming"));
}

void TelephonyBackend::setCallState(const QString &state)
{
    if (m_callState == state)
        return;
    m_callState = state;
    emit callStateChanged(m_callState);
}

#include "hvacbackend.h"

#include <QtGlobal>

namespace {

template<typename T>
bool updateValue(T &storage, const T &value)
{
    if (storage == value)
        return false;
    storage = value;
    return true;
}

} // namespace

void HvacBackend::setSeatDriver(int value)
{
    if (updateValue(m_seatDriver, qBound(-3, value, 3)))
        emit stateChanged();
}

void HvacBackend::setSeatPassenger(int value)
{
    if (updateValue(m_seatPassenger, qBound(-3, value, 3)))
        emit stateChanged();
}

void HvacBackend::setSeatBehindDriver(int value)
{
    if (updateValue(m_seatBehindDriver, qBound(-3, value, 3)))
        emit stateChanged();
}

void HvacBackend::setSeatBehindPassenger(int value)
{
    if (updateValue(m_seatBehindPassenger, qBound(-3, value, 3)))
        emit stateChanged();
}

void HvacBackend::setFanSpeed(int value)
{
    if (updateValue(m_fanSpeed, qBound(0, value, 8)))
        emit stateChanged();
}

void HvacBackend::setAirAuto(bool value)
{
    if (updateValue(m_airAuto, value))
        emit stateChanged();
}

void HvacBackend::setAirCondition(bool value)
{
    if (updateValue(m_airCondition, value))
        emit stateChanged();
}

void HvacBackend::setAirRecir(bool value)
{
    if (updateValue(m_airRecir, value))
        emit stateChanged();
}

void HvacBackend::setSyncTemp(bool value)
{
    if (updateValue(m_syncTemp, value))
        emit stateChanged();
}

void HvacBackend::setAirDistribution(const QString &value)
{
    const QString normalized = value.trimmed().toUpper();
    if (updateValue(m_airDistribution, normalized))
        emit stateChanged();
}

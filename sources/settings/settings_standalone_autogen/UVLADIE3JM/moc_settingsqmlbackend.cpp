/****************************************************************************
** Meta object code from reading C++ file 'settingsqmlbackend.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/settingsqmlbackend.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'settingsqmlbackend.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN18SettingsQmlBackendE_t {};
} // unnamed namespace

template <> constexpr inline auto SettingsQmlBackend::qt_create_metaobjectdata<qt_meta_tag_ZN18SettingsQmlBackendE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "SettingsQmlBackend",
        "bluetooth",
        "BluetoothBackend*",
        "pairedModel",
        "BluetoothDeviceModel*",
        "discoveryModel",
        "wifi",
        "WifiBackend*",
        "wifiNetworkModel",
        "WifiNetworkModel*",
        "assistantSettings",
        "AssistantSettingsManager*"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
        // property 'bluetooth'
        QtMocHelpers::PropertyData<BluetoothBackend*>(1, 0x80000000 | 2, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'pairedModel'
        QtMocHelpers::PropertyData<BluetoothDeviceModel*>(3, 0x80000000 | 4, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'discoveryModel'
        QtMocHelpers::PropertyData<BluetoothDeviceModel*>(5, 0x80000000 | 4, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'wifi'
        QtMocHelpers::PropertyData<WifiBackend*>(6, 0x80000000 | 7, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'wifiNetworkModel'
        QtMocHelpers::PropertyData<WifiNetworkModel*>(8, 0x80000000 | 9, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'assistantSettings'
        QtMocHelpers::PropertyData<AssistantSettingsManager*>(10, 0x80000000 | 11, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<SettingsQmlBackend, qt_meta_tag_ZN18SettingsQmlBackendE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject SettingsQmlBackend::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18SettingsQmlBackendE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18SettingsQmlBackendE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN18SettingsQmlBackendE_t>.metaTypes,
    nullptr
} };

void SettingsQmlBackend::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SettingsQmlBackend *>(_o);
    if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 5:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< AssistantSettingsManager* >(); break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< BluetoothBackend* >(); break;
        case 2:
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< BluetoothDeviceModel* >(); break;
        case 3:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< WifiBackend* >(); break;
        case 4:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< WifiNetworkModel* >(); break;
        }
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<BluetoothBackend**>(_v) = _t->bluetooth(); break;
        case 1: *reinterpret_cast<BluetoothDeviceModel**>(_v) = _t->pairedModel(); break;
        case 2: *reinterpret_cast<BluetoothDeviceModel**>(_v) = _t->discoveryModel(); break;
        case 3: *reinterpret_cast<WifiBackend**>(_v) = _t->wifi(); break;
        case 4: *reinterpret_cast<WifiNetworkModel**>(_v) = _t->wifiNetworkModel(); break;
        case 5: *reinterpret_cast<AssistantSettingsManager**>(_v) = _t->assistantSettings(); break;
        default: break;
        }
    }
}

const QMetaObject *SettingsQmlBackend::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SettingsQmlBackend::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18SettingsQmlBackendE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int SettingsQmlBackend::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP

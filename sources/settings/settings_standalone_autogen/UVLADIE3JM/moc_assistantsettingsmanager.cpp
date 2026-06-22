/****************************************************************************
** Meta object code from reading C++ file 'assistantsettingsmanager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../src/assistantsettingsmanager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'assistantsettingsmanager.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN24AssistantSettingsManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto AssistantSettingsManager::qt_create_metaobjectdata<qt_meta_tag_ZN24AssistantSettingsManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AssistantSettingsManager",
        "settingsChanged",
        "",
        "voicesChanged",
        "voiceDisplayName",
        "voice",
        "reload",
        "engine",
        "speed",
        "volume",
        "lineWidth",
        "alphaCenter",
        "alphaEdge",
        "fragThickness",
        "fragGlow",
        "brightness",
        "normalOffset",
        "shaderColor1",
        "shaderColor2",
        "shaderColor3",
        "voices",
        "settingsPath"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'settingsChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'voicesChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'voiceDisplayName'
        QtMocHelpers::MethodData<QString(const QString &) const>(4, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 5 },
        }}),
        // Method 'reload'
        QtMocHelpers::MethodData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'engine'
        QtMocHelpers::PropertyData<QString>(7, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'speed'
        QtMocHelpers::PropertyData<double>(8, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'volume'
        QtMocHelpers::PropertyData<int>(9, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'voice'
        QtMocHelpers::PropertyData<QString>(5, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'lineWidth'
        QtMocHelpers::PropertyData<double>(10, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'alphaCenter'
        QtMocHelpers::PropertyData<double>(11, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'alphaEdge'
        QtMocHelpers::PropertyData<double>(12, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'fragThickness'
        QtMocHelpers::PropertyData<double>(13, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'fragGlow'
        QtMocHelpers::PropertyData<double>(14, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'brightness'
        QtMocHelpers::PropertyData<double>(15, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'normalOffset'
        QtMocHelpers::PropertyData<double>(16, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'shaderColor1'
        QtMocHelpers::PropertyData<QString>(17, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'shaderColor2'
        QtMocHelpers::PropertyData<QString>(18, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'shaderColor3'
        QtMocHelpers::PropertyData<QString>(19, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'voices'
        QtMocHelpers::PropertyData<QStringList>(20, QMetaType::QStringList, QMC::DefaultPropertyFlags, 1),
        // property 'settingsPath'
        QtMocHelpers::PropertyData<QString>(21, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AssistantSettingsManager, qt_meta_tag_ZN24AssistantSettingsManagerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AssistantSettingsManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN24AssistantSettingsManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN24AssistantSettingsManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN24AssistantSettingsManagerE_t>.metaTypes,
    nullptr
} };

void AssistantSettingsManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AssistantSettingsManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->settingsChanged(); break;
        case 1: _t->voicesChanged(); break;
        case 2: { QString _r = _t->voiceDisplayName((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 3: _t->reload(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (AssistantSettingsManager::*)()>(_a, &AssistantSettingsManager::settingsChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (AssistantSettingsManager::*)()>(_a, &AssistantSettingsManager::voicesChanged, 1))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->engine(); break;
        case 1: *reinterpret_cast<double*>(_v) = _t->speed(); break;
        case 2: *reinterpret_cast<int*>(_v) = _t->volume(); break;
        case 3: *reinterpret_cast<QString*>(_v) = _t->voice(); break;
        case 4: *reinterpret_cast<double*>(_v) = _t->lineWidth(); break;
        case 5: *reinterpret_cast<double*>(_v) = _t->alphaCenter(); break;
        case 6: *reinterpret_cast<double*>(_v) = _t->alphaEdge(); break;
        case 7: *reinterpret_cast<double*>(_v) = _t->fragThickness(); break;
        case 8: *reinterpret_cast<double*>(_v) = _t->fragGlow(); break;
        case 9: *reinterpret_cast<double*>(_v) = _t->brightness(); break;
        case 10: *reinterpret_cast<double*>(_v) = _t->normalOffset(); break;
        case 11: *reinterpret_cast<QString*>(_v) = _t->shaderColor1(); break;
        case 12: *reinterpret_cast<QString*>(_v) = _t->shaderColor2(); break;
        case 13: *reinterpret_cast<QString*>(_v) = _t->shaderColor3(); break;
        case 14: *reinterpret_cast<QStringList*>(_v) = _t->voices(); break;
        case 15: *reinterpret_cast<QString*>(_v) = _t->settingsPath(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setEngine(*reinterpret_cast<QString*>(_v)); break;
        case 1: _t->setSpeed(*reinterpret_cast<double*>(_v)); break;
        case 2: _t->setVolume(*reinterpret_cast<int*>(_v)); break;
        case 3: _t->setVoice(*reinterpret_cast<QString*>(_v)); break;
        case 4: _t->setLineWidth(*reinterpret_cast<double*>(_v)); break;
        case 5: _t->setAlphaCenter(*reinterpret_cast<double*>(_v)); break;
        case 6: _t->setAlphaEdge(*reinterpret_cast<double*>(_v)); break;
        case 7: _t->setFragThickness(*reinterpret_cast<double*>(_v)); break;
        case 8: _t->setFragGlow(*reinterpret_cast<double*>(_v)); break;
        case 9: _t->setBrightness(*reinterpret_cast<double*>(_v)); break;
        case 10: _t->setNormalOffset(*reinterpret_cast<double*>(_v)); break;
        case 11: _t->setShaderColor1(*reinterpret_cast<QString*>(_v)); break;
        case 12: _t->setShaderColor2(*reinterpret_cast<QString*>(_v)); break;
        case 13: _t->setShaderColor3(*reinterpret_cast<QString*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *AssistantSettingsManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AssistantSettingsManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN24AssistantSettingsManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AssistantSettingsManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void AssistantSettingsManager::settingsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AssistantSettingsManager::voicesChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP

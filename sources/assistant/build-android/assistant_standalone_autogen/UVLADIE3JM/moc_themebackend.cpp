/****************************************************************************
** Meta object code from reading C++ file 'themebackend.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/themebackend.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'themebackend.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN12ThemeBackendE_t {};
} // unnamed namespace

template <> constexpr inline auto ThemeBackend::qt_create_metaobjectdata<qt_meta_tag_ZN12ThemeBackendE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ThemeBackend",
        "rgba",
        "",
        "QVariant",
        "color",
        "alpha",
        "shellColor",
        "panelColor",
        "highlightColor",
        "baseColor0",
        "baseColor1",
        "baseColor2",
        "baseColor3",
        "glowColor0",
        "glowColor1",
        "glowColor2",
        "glowAlpha0",
        "glowAlpha1",
        "glowAlpha2",
        "sweepColor0",
        "sweepColor1",
        "sweepColor2",
        "sweepColor3",
        "sweepAlpha0",
        "sweepAlpha1",
        "sweepAlpha2",
        "sweepAlpha3"
    };

    QtMocHelpers::UintData qt_methods {
        // Method 'rgba'
        QtMocHelpers::MethodData<QString(const QVariant &, double) const>(1, 2, QMC::AccessPublic, QMetaType::QString, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Double, 5 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'shellColor'
        QtMocHelpers::PropertyData<QString>(6, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'panelColor'
        QtMocHelpers::PropertyData<QString>(7, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'highlightColor'
        QtMocHelpers::PropertyData<QString>(8, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'baseColor0'
        QtMocHelpers::PropertyData<QString>(9, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'baseColor1'
        QtMocHelpers::PropertyData<QString>(10, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'baseColor2'
        QtMocHelpers::PropertyData<QString>(11, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'baseColor3'
        QtMocHelpers::PropertyData<QString>(12, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowColor0'
        QtMocHelpers::PropertyData<QString>(13, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowColor1'
        QtMocHelpers::PropertyData<QString>(14, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowColor2'
        QtMocHelpers::PropertyData<QString>(15, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowAlpha0'
        QtMocHelpers::PropertyData<double>(16, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowAlpha1'
        QtMocHelpers::PropertyData<double>(17, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'glowAlpha2'
        QtMocHelpers::PropertyData<double>(18, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepColor0'
        QtMocHelpers::PropertyData<QString>(19, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepColor1'
        QtMocHelpers::PropertyData<QString>(20, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepColor2'
        QtMocHelpers::PropertyData<QString>(21, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepColor3'
        QtMocHelpers::PropertyData<QString>(22, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepAlpha0'
        QtMocHelpers::PropertyData<double>(23, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepAlpha1'
        QtMocHelpers::PropertyData<double>(24, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepAlpha2'
        QtMocHelpers::PropertyData<double>(25, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'sweepAlpha3'
        QtMocHelpers::PropertyData<double>(26, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ThemeBackend, qt_meta_tag_ZN12ThemeBackendE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ThemeBackend::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ThemeBackendE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ThemeBackendE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12ThemeBackendE_t>.metaTypes,
    nullptr
} };

void ThemeBackend::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ThemeBackend *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { QString _r = _t->rgba((*reinterpret_cast<std::add_pointer_t<QVariant>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->shellColor(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->panelColor(); break;
        case 2: *reinterpret_cast<QString*>(_v) = _t->highlightColor(); break;
        case 3: *reinterpret_cast<QString*>(_v) = _t->baseColor0(); break;
        case 4: *reinterpret_cast<QString*>(_v) = _t->baseColor1(); break;
        case 5: *reinterpret_cast<QString*>(_v) = _t->baseColor2(); break;
        case 6: *reinterpret_cast<QString*>(_v) = _t->baseColor3(); break;
        case 7: *reinterpret_cast<QString*>(_v) = _t->glowColor0(); break;
        case 8: *reinterpret_cast<QString*>(_v) = _t->glowColor1(); break;
        case 9: *reinterpret_cast<QString*>(_v) = _t->glowColor2(); break;
        case 10: *reinterpret_cast<double*>(_v) = _t->glowAlpha0(); break;
        case 11: *reinterpret_cast<double*>(_v) = _t->glowAlpha1(); break;
        case 12: *reinterpret_cast<double*>(_v) = _t->glowAlpha2(); break;
        case 13: *reinterpret_cast<QString*>(_v) = _t->sweepColor0(); break;
        case 14: *reinterpret_cast<QString*>(_v) = _t->sweepColor1(); break;
        case 15: *reinterpret_cast<QString*>(_v) = _t->sweepColor2(); break;
        case 16: *reinterpret_cast<QString*>(_v) = _t->sweepColor3(); break;
        case 17: *reinterpret_cast<double*>(_v) = _t->sweepAlpha0(); break;
        case 18: *reinterpret_cast<double*>(_v) = _t->sweepAlpha1(); break;
        case 19: *reinterpret_cast<double*>(_v) = _t->sweepAlpha2(); break;
        case 20: *reinterpret_cast<double*>(_v) = _t->sweepAlpha3(); break;
        default: break;
        }
    }
}

const QMetaObject *ThemeBackend::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ThemeBackend::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ThemeBackendE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ThemeBackend::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 1;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    }
    return _id;
}
QT_WARNING_POP

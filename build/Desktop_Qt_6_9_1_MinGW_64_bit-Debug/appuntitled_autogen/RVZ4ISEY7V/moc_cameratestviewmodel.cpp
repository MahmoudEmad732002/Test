/****************************************************************************
** Meta object code from reading C++ file 'cameratestviewmodel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.9.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../viewmodels/cameratestviewmodel.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'cameratestviewmodel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.9.1. It"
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
struct qt_meta_tag_ZN19CameraTestViewModelE_t {};
} // unnamed namespace

template <> constexpr inline auto CameraTestViewModel::qt_create_metaobjectdata<qt_meta_tag_ZN19CameraTestViewModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "CameraTestViewModel",
        "targetIPChanged",
        "",
        "targetPortChanged",
        "fpsChanged",
        "sendingChanged",
        "framesSentChanged",
        "testStatusChanged",
        "thermalTargetIPChanged",
        "thermalTargetPortChanged",
        "thermalFpsChanged",
        "thermalSendingChanged",
        "thermalFramesSentChanged",
        "thermalTestStatusChanged",
        "frameSizeChanged",
        "qualityChanged",
        "onSendingStatusChanged",
        "sending",
        "onFramesSentChanged",
        "count",
        "onTestError",
        "error",
        "onStatusMessageChanged",
        "message",
        "onThermalSendingStatusChanged",
        "onThermalFramesSentChanged",
        "onThermalTestError",
        "onThermalStatusMessageChanged",
        "toggleSending",
        "startSending",
        "stopSending",
        "toggleThermalSending",
        "startThermalSending",
        "stopThermalSending",
        "targetIP",
        "targetPort",
        "fps",
        "sendButtonText",
        "sendButtonColor",
        "framesSent",
        "testStatus",
        "thermalTargetIP",
        "thermalTargetPort",
        "thermalFps",
        "thermalSending",
        "thermalSendButtonText",
        "thermalSendButtonColor",
        "thermalFramesSent",
        "thermalTestStatus",
        "frameWidth",
        "frameHeight",
        "quality"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'targetIPChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'targetPortChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'fpsChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sendingChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'framesSentChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'testStatusChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalTargetIPChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalTargetPortChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalFpsChanged'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalSendingChanged'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalFramesSentChanged'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'thermalTestStatusChanged'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'frameSizeChanged'
        QtMocHelpers::SignalData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'qualityChanged'
        QtMocHelpers::SignalData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onSendingStatusChanged'
        QtMocHelpers::SlotData<void(bool)>(16, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Slot 'onFramesSentChanged'
        QtMocHelpers::SlotData<void(int)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 19 },
        }}),
        // Slot 'onTestError'
        QtMocHelpers::SlotData<void(const QString &)>(20, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 21 },
        }}),
        // Slot 'onStatusMessageChanged'
        QtMocHelpers::SlotData<void(const QString &)>(22, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 23 },
        }}),
        // Slot 'onThermalSendingStatusChanged'
        QtMocHelpers::SlotData<void(bool)>(24, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Slot 'onThermalFramesSentChanged'
        QtMocHelpers::SlotData<void(int)>(25, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 19 },
        }}),
        // Slot 'onThermalTestError'
        QtMocHelpers::SlotData<void(const QString &)>(26, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 21 },
        }}),
        // Slot 'onThermalStatusMessageChanged'
        QtMocHelpers::SlotData<void(const QString &)>(27, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 23 },
        }}),
        // Method 'toggleSending'
        QtMocHelpers::MethodData<void()>(28, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'startSending'
        QtMocHelpers::MethodData<void()>(29, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'stopSending'
        QtMocHelpers::MethodData<void()>(30, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'toggleThermalSending'
        QtMocHelpers::MethodData<void()>(31, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'startThermalSending'
        QtMocHelpers::MethodData<void()>(32, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'stopThermalSending'
        QtMocHelpers::MethodData<void()>(33, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'targetIP'
        QtMocHelpers::PropertyData<QString>(34, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'targetPort'
        QtMocHelpers::PropertyData<int>(35, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'fps'
        QtMocHelpers::PropertyData<int>(36, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'sending'
        QtMocHelpers::PropertyData<bool>(17, QMetaType::Bool, QMC::DefaultPropertyFlags, 3),
        // property 'sendButtonText'
        QtMocHelpers::PropertyData<QString>(37, QMetaType::QString, QMC::DefaultPropertyFlags, 3),
        // property 'sendButtonColor'
        QtMocHelpers::PropertyData<QString>(38, QMetaType::QString, QMC::DefaultPropertyFlags, 3),
        // property 'framesSent'
        QtMocHelpers::PropertyData<int>(39, QMetaType::Int, QMC::DefaultPropertyFlags, 4),
        // property 'testStatus'
        QtMocHelpers::PropertyData<QString>(40, QMetaType::QString, QMC::DefaultPropertyFlags, 5),
        // property 'thermalTargetIP'
        QtMocHelpers::PropertyData<QString>(41, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'thermalTargetPort'
        QtMocHelpers::PropertyData<int>(42, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 7),
        // property 'thermalFps'
        QtMocHelpers::PropertyData<int>(43, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 8),
        // property 'thermalSending'
        QtMocHelpers::PropertyData<bool>(44, QMetaType::Bool, QMC::DefaultPropertyFlags, 9),
        // property 'thermalSendButtonText'
        QtMocHelpers::PropertyData<QString>(45, QMetaType::QString, QMC::DefaultPropertyFlags, 9),
        // property 'thermalSendButtonColor'
        QtMocHelpers::PropertyData<QString>(46, QMetaType::QString, QMC::DefaultPropertyFlags, 9),
        // property 'thermalFramesSent'
        QtMocHelpers::PropertyData<int>(47, QMetaType::Int, QMC::DefaultPropertyFlags, 10),
        // property 'thermalTestStatus'
        QtMocHelpers::PropertyData<QString>(48, QMetaType::QString, QMC::DefaultPropertyFlags, 11),
        // property 'frameWidth'
        QtMocHelpers::PropertyData<int>(49, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 12),
        // property 'frameHeight'
        QtMocHelpers::PropertyData<int>(50, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 12),
        // property 'quality'
        QtMocHelpers::PropertyData<int>(51, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 13),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<CameraTestViewModel, qt_meta_tag_ZN19CameraTestViewModelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject CameraTestViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19CameraTestViewModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19CameraTestViewModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN19CameraTestViewModelE_t>.metaTypes,
    nullptr
} };

void CameraTestViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<CameraTestViewModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->targetIPChanged(); break;
        case 1: _t->targetPortChanged(); break;
        case 2: _t->fpsChanged(); break;
        case 3: _t->sendingChanged(); break;
        case 4: _t->framesSentChanged(); break;
        case 5: _t->testStatusChanged(); break;
        case 6: _t->thermalTargetIPChanged(); break;
        case 7: _t->thermalTargetPortChanged(); break;
        case 8: _t->thermalFpsChanged(); break;
        case 9: _t->thermalSendingChanged(); break;
        case 10: _t->thermalFramesSentChanged(); break;
        case 11: _t->thermalTestStatusChanged(); break;
        case 12: _t->frameSizeChanged(); break;
        case 13: _t->qualityChanged(); break;
        case 14: _t->onSendingStatusChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 15: _t->onFramesSentChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->onTestError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 17: _t->onStatusMessageChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 18: _t->onThermalSendingStatusChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 19: _t->onThermalFramesSentChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->onThermalTestError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 21: _t->onThermalStatusMessageChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 22: _t->toggleSending(); break;
        case 23: _t->startSending(); break;
        case 24: _t->stopSending(); break;
        case 25: _t->toggleThermalSending(); break;
        case 26: _t->startThermalSending(); break;
        case 27: _t->stopThermalSending(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::targetIPChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::targetPortChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::fpsChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::sendingChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::framesSentChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::testStatusChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalTargetIPChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalTargetPortChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalFpsChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalSendingChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalFramesSentChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::thermalTestStatusChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::frameSizeChanged, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (CameraTestViewModel::*)()>(_a, &CameraTestViewModel::qualityChanged, 13))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->targetIP(); break;
        case 1: *reinterpret_cast<int*>(_v) = _t->targetPort(); break;
        case 2: *reinterpret_cast<int*>(_v) = _t->fps(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->sending(); break;
        case 4: *reinterpret_cast<QString*>(_v) = _t->sendButtonText(); break;
        case 5: *reinterpret_cast<QString*>(_v) = _t->sendButtonColor(); break;
        case 6: *reinterpret_cast<int*>(_v) = _t->framesSent(); break;
        case 7: *reinterpret_cast<QString*>(_v) = _t->testStatus(); break;
        case 8: *reinterpret_cast<QString*>(_v) = _t->thermalTargetIP(); break;
        case 9: *reinterpret_cast<int*>(_v) = _t->thermalTargetPort(); break;
        case 10: *reinterpret_cast<int*>(_v) = _t->thermalFps(); break;
        case 11: *reinterpret_cast<bool*>(_v) = _t->thermalSending(); break;
        case 12: *reinterpret_cast<QString*>(_v) = _t->thermalSendButtonText(); break;
        case 13: *reinterpret_cast<QString*>(_v) = _t->thermalSendButtonColor(); break;
        case 14: *reinterpret_cast<int*>(_v) = _t->thermalFramesSent(); break;
        case 15: *reinterpret_cast<QString*>(_v) = _t->thermalTestStatus(); break;
        case 16: *reinterpret_cast<int*>(_v) = _t->frameWidth(); break;
        case 17: *reinterpret_cast<int*>(_v) = _t->frameHeight(); break;
        case 18: *reinterpret_cast<int*>(_v) = _t->quality(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setTargetIP(*reinterpret_cast<QString*>(_v)); break;
        case 1: _t->setTargetPort(*reinterpret_cast<int*>(_v)); break;
        case 2: _t->setFps(*reinterpret_cast<int*>(_v)); break;
        case 8: _t->setThermalTargetIP(*reinterpret_cast<QString*>(_v)); break;
        case 9: _t->setThermalTargetPort(*reinterpret_cast<int*>(_v)); break;
        case 10: _t->setThermalFps(*reinterpret_cast<int*>(_v)); break;
        case 16: _t->setFrameWidth(*reinterpret_cast<int*>(_v)); break;
        case 17: _t->setFrameHeight(*reinterpret_cast<int*>(_v)); break;
        case 18: _t->setQuality(*reinterpret_cast<int*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *CameraTestViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CameraTestViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19CameraTestViewModelE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CameraTestViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 28)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 28)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 28;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void CameraTestViewModel::targetIPChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CameraTestViewModel::targetPortChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CameraTestViewModel::fpsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void CameraTestViewModel::sendingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void CameraTestViewModel::framesSentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void CameraTestViewModel::testStatusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void CameraTestViewModel::thermalTargetIPChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void CameraTestViewModel::thermalTargetPortChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void CameraTestViewModel::thermalFpsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void CameraTestViewModel::thermalSendingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void CameraTestViewModel::thermalFramesSentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void CameraTestViewModel::thermalTestStatusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void CameraTestViewModel::frameSizeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void CameraTestViewModel::qualityChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}
QT_WARNING_POP

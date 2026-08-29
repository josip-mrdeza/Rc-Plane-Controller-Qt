/****************************************************************************
** Meta object code from reading C++ file 'uart_mcu_comms.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../uart_mcu_comms.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'uart_mcu_comms.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.3. It"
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
struct qt_meta_tag_ZN14uart_mcu_commsE_t {};
} // unnamed namespace

template <> constexpr inline auto uart_mcu_comms::qt_create_metaobjectdata<qt_meta_tag_ZN14uart_mcu_commsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "uart_mcu_comms",
        "planeNameReceived",
        "",
        "name",
        "planeGpsReceived",
        "lat",
        "lon",
        "alt",
        "controllerGpsReceived",
        "controllerMetricsReceived",
        "rssi",
        "snr",
        "radioMetricsReceived",
        "telemetryPacketReceived",
        "rawLineReceived",
        "line",
        "connectionStatusChanged",
        "connected",
        "portName",
        "onDataReceived"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'planeNameReceived'
        QtMocHelpers::SignalData<void(const QString &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'planeGpsReceived'
        QtMocHelpers::SignalData<void(double, double, double)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 5 }, { QMetaType::Double, 6 }, { QMetaType::Double, 7 },
        }}),
        // Signal 'controllerGpsReceived'
        QtMocHelpers::SignalData<void(double, double, double)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 5 }, { QMetaType::Double, 6 }, { QMetaType::Double, 7 },
        }}),
        // Signal 'controllerMetricsReceived'
        QtMocHelpers::SignalData<void(float, float)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Float, 10 }, { QMetaType::Float, 11 },
        }}),
        // Signal 'radioMetricsReceived'
        QtMocHelpers::SignalData<void(float, float)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Float, 10 }, { QMetaType::Float, 11 },
        }}),
        // Signal 'telemetryPacketReceived'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'rawLineReceived'
        QtMocHelpers::SignalData<void(const QString &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 15 },
        }}),
        // Signal 'connectionStatusChanged'
        QtMocHelpers::SignalData<void(bool, const QString &)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 17 }, { QMetaType::QString, 18 },
        }}),
        // Slot 'onDataReceived'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<uart_mcu_comms, qt_meta_tag_ZN14uart_mcu_commsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject uart_mcu_comms::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14uart_mcu_commsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14uart_mcu_commsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14uart_mcu_commsE_t>.metaTypes,
    nullptr
} };

void uart_mcu_comms::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<uart_mcu_comms *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->planeNameReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 1: _t->planeGpsReceived((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[3]))); break;
        case 2: _t->controllerGpsReceived((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[3]))); break;
        case 3: _t->controllerMetricsReceived((*reinterpret_cast<std::add_pointer_t<float>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<float>>(_a[2]))); break;
        case 4: _t->radioMetricsReceived((*reinterpret_cast<std::add_pointer_t<float>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<float>>(_a[2]))); break;
        case 5: _t->telemetryPacketReceived(); break;
        case 6: _t->rawLineReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->connectionStatusChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 8: _t->onDataReceived(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(const QString & )>(_a, &uart_mcu_comms::planeNameReceived, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(double , double , double )>(_a, &uart_mcu_comms::planeGpsReceived, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(double , double , double )>(_a, &uart_mcu_comms::controllerGpsReceived, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(float , float )>(_a, &uart_mcu_comms::controllerMetricsReceived, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(float , float )>(_a, &uart_mcu_comms::radioMetricsReceived, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)()>(_a, &uart_mcu_comms::telemetryPacketReceived, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(const QString & )>(_a, &uart_mcu_comms::rawLineReceived, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (uart_mcu_comms::*)(bool , const QString & )>(_a, &uart_mcu_comms::connectionStatusChanged, 7))
            return;
    }
}

const QMetaObject *uart_mcu_comms::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *uart_mcu_comms::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14uart_mcu_commsE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int uart_mcu_comms::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void uart_mcu_comms::planeNameReceived(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void uart_mcu_comms::planeGpsReceived(double _t1, double _t2, double _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2, _t3);
}

// SIGNAL 2
void uart_mcu_comms::controllerGpsReceived(double _t1, double _t2, double _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2, _t3);
}

// SIGNAL 3
void uart_mcu_comms::controllerMetricsReceived(float _t1, float _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void uart_mcu_comms::radioMetricsReceived(float _t1, float _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}

// SIGNAL 5
void uart_mcu_comms::telemetryPacketReceived()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void uart_mcu_comms::rawLineReceived(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void uart_mcu_comms::connectionStatusChanged(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1, _t2);
}
QT_WARNING_POP

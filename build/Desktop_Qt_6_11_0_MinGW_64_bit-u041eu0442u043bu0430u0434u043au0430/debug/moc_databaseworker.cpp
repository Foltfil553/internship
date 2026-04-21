/****************************************************************************
** Meta object code from reading C++ file 'databaseworker.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../databaseworker.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'databaseworker.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.0. It"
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
struct qt_meta_tag_ZN14DatabaseWorkerE_t {};
} // unnamed namespace

template <> constexpr inline auto DatabaseWorker::qt_create_metaobjectdata<qt_meta_tag_ZN14DatabaseWorkerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "DatabaseWorker",
        "recordsLoaded",
        "",
        "QList<Record>",
        "records",
        "recordsInserted",
        "count",
        "recordDeleted",
        "id",
        "recordUpdated",
        "Record",
        "record",
        "errorOccurred",
        "message",
        "initializeDatabase",
        "fetchAllRecords",
        "insertRecords",
        "deleteRecord",
        "updateRecord",
        "deleteAllRecords"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'recordsLoaded'
        QtMocHelpers::SignalData<void(const QList<Record> &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'recordsInserted'
        QtMocHelpers::SignalData<void(int)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Signal 'recordDeleted'
        QtMocHelpers::SignalData<void(int)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 8 },
        }}),
        // Signal 'recordUpdated'
        QtMocHelpers::SignalData<void(const Record &)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 13 },
        }}),
        // Slot 'initializeDatabase'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'fetchAllRecords'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'insertRecords'
        QtMocHelpers::SlotData<void(const QList<Record> &)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Slot 'deleteRecord'
        QtMocHelpers::SlotData<void(int)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 8 },
        }}),
        // Slot 'updateRecord'
        QtMocHelpers::SlotData<void(const Record &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Slot 'deleteAllRecords'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<DatabaseWorker, qt_meta_tag_ZN14DatabaseWorkerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject DatabaseWorker::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14DatabaseWorkerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14DatabaseWorkerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14DatabaseWorkerE_t>.metaTypes,
    nullptr
} };

void DatabaseWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<DatabaseWorker *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->recordsLoaded((*reinterpret_cast<std::add_pointer_t<QList<Record>>>(_a[1]))); break;
        case 1: _t->recordsInserted((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->recordDeleted((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->recordUpdated((*reinterpret_cast<std::add_pointer_t<Record>>(_a[1]))); break;
        case 4: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->initializeDatabase(); break;
        case 6: _t->fetchAllRecords(); break;
        case 7: _t->insertRecords((*reinterpret_cast<std::add_pointer_t<QList<Record>>>(_a[1]))); break;
        case 8: _t->deleteRecord((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->updateRecord((*reinterpret_cast<std::add_pointer_t<Record>>(_a[1]))); break;
        case 10: _t->deleteAllRecords(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (DatabaseWorker::*)(const QList<Record> & )>(_a, &DatabaseWorker::recordsLoaded, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (DatabaseWorker::*)(int )>(_a, &DatabaseWorker::recordsInserted, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (DatabaseWorker::*)(int )>(_a, &DatabaseWorker::recordDeleted, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (DatabaseWorker::*)(const Record & )>(_a, &DatabaseWorker::recordUpdated, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (DatabaseWorker::*)(const QString & )>(_a, &DatabaseWorker::errorOccurred, 4))
            return;
    }
}

const QMetaObject *DatabaseWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DatabaseWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14DatabaseWorkerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int DatabaseWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void DatabaseWorker::recordsLoaded(const QList<Record> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void DatabaseWorker::recordsInserted(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void DatabaseWorker::recordDeleted(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void DatabaseWorker::recordUpdated(const Record & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void DatabaseWorker::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}
QT_WARNING_POP

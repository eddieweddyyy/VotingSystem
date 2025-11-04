/****************************************************************************
** Meta object code from reading C++ file 'Interface.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../Project1/src/Interface.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Interface.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_Interface_t {
    uint offsetsAndSizes[30];
    char stringdata0[10];
    char stringdata1[15];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[16];
    char stringdata5[11];
    char stringdata6[13];
    char stringdata7[12];
    char stringdata8[12];
    char stringdata9[5];
    char stringdata10[6];
    char stringdata11[25];
    char stringdata12[12];
    char stringdata13[15];
    char stringdata14[19];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Interface_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Interface_t qt_meta_stringdata_Interface = {
    {
        QT_MOC_LITERAL(0, 9),  // "Interface"
        QT_MOC_LITERAL(10, 14),  // "finishedVoting"
        QT_MOC_LITERAL(25, 0),  // ""
        QT_MOC_LITERAL(26, 14),  // "goToMainWindow"
        QT_MOC_LITERAL(41, 15),  // "goToResultsPage"
        QT_MOC_LITERAL(57, 10),  // "goToVoting"
        QT_MOC_LITERAL(68, 12),  // "goToHelpPage"
        QT_MOC_LITERAL(81, 11),  // "beginVoting"
        QT_MOC_LITERAL(93, 11),  // "std::string"
        QT_MOC_LITERAL(105, 4),  // "type"
        QT_MOC_LITERAL(110, 5),  // "seats"
        QT_MOC_LITERAL(116, 24),  // "std::vector<std::string>"
        QT_MOC_LITERAL(141, 11),  // "ballotFiles"
        QT_MOC_LITERAL(153, 14),  // "shuffleEnabled"
        QT_MOC_LITERAL(168, 18)   // "returnFromHelpPage"
    },
    "Interface",
    "finishedVoting",
    "",
    "goToMainWindow",
    "goToResultsPage",
    "goToVoting",
    "goToHelpPage",
    "beginVoting",
    "std::string",
    "type",
    "seats",
    "std::vector<std::string>",
    "ballotFiles",
    "shuffleEnabled",
    "returnFromHelpPage"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Interface[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   56,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   57,    2, 0x0a,    2 /* Public */,
       4,    0,   58,    2, 0x0a,    3 /* Public */,
       5,    0,   59,    2, 0x0a,    4 /* Public */,
       6,    0,   60,    2, 0x0a,    5 /* Public */,
       7,    4,   61,    2, 0x0a,    6 /* Public */,
      14,    0,   70,    2, 0x0a,   11 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 8, QMetaType::Int, 0x80000000 | 11, QMetaType::Bool,    9,   10,   12,   13,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject Interface::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_Interface.offsetsAndSizes,
    qt_meta_data_Interface,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Interface_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Interface, std::true_type>,
        // method 'finishedVoting'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'goToMainWindow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'goToResultsPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'goToVoting'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'goToHelpPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'beginVoting'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<std::string, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<std::vector<std::string>, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'returnFromHelpPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Interface::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Interface *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->finishedVoting(); break;
        case 1: _t->goToMainWindow(); break;
        case 2: _t->goToResultsPage(); break;
        case 3: _t->goToVoting(); break;
        case 4: _t->goToHelpPage(); break;
        case 5: _t->beginVoting((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<std::vector<std::string>>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[4]))); break;
        case 6: _t->returnFromHelpPage(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Interface::*)();
            if (_t _q_method = &Interface::finishedVoting; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject *Interface::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Interface::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Interface.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int Interface::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void Interface::finishedVoting()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

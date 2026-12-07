QT += core
QT +=  sql
CONFIG += c++17

INCLUDEPATH += $$PWD

HEADERS += \
    $$PWD/prepare_data.h \
    $$PWD/sql_db.h

SOURCES += \
    $$PWD/prepare_data.cpp \
    $$PWD/sql_db.cpp


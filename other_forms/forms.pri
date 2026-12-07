QT += core

CONFIG += c++17

INCLUDEPATH += $$PWD

FORMS += \
    $$PWD/index_form.ui \
    $$PWD/insert_from.ui \
    $$PWD/sql_request.ui \
    $$PWD/update_form.ui

HEADERS += \
    $$PWD/index_form.h \
    $$PWD/insert_from.h \
    $$PWD/sql_request.h \
    $$PWD/update_form.h

SOURCES += \
    $$PWD/index_form.cpp \
    $$PWD/insert_from.cpp \
    $$PWD/sql_request.cpp \
    $$PWD/update_form.cpp

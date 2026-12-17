QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle
CONFIG += c++17

TEMPLATE = app

HEADERS += \
    tst_testascotacommand.h \
    tst_testascotamodel.h \
    ../AscotaEmu/model.h \
    ../AscotaEmu/modelpointer.h \
    ../AscotaEmu/modeldelay.h \
    ../AscotaEmu/command.h

SOURCES +=  \
    main.cpp \
    tst_testascotacommand.cpp \
    tst_testascotamodel.cpp \
    ../AscotaEmu/model.cpp \
    ../AscotaEmu/modelpointer.cpp \
    ../AscotaEmu/modeldelay.cpp \
    ../AscotaEmu/command.cpp \

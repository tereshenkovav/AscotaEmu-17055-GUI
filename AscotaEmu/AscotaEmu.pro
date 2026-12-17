#-------------------------------------------------
#
# Project created by QtCreator 2019-12-16T15:38:07
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = AscotaEmu
TEMPLATE = app
CONFIG += c++17

DESTDIR = ..\bin

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += ../QtPythonExecutor/source
include(../QtPythonExecutor/source/QtPythonExecutor.pri)

INCLUDEPATH += ../TAVQtLib/source
include(../TAVQtLib/source/TAVQtUtils.pri)
include(../TAVQtLib/source/TAVQtGUI.pri)

SOURCES += \
    ascotaterminal.cpp \
    command.cpp \
    logger.cpp \
        main.cpp \
        mainwindow.cpp \
    dialogedit.cpp \
    model.cpp \
    modeldelay.cpp \
    modelexport.cpp \
    modelpointer.cpp \
    qcallbackpythonbutton.cpp \
    registry.cpp

HEADERS += \
    AscotaPyBind.h \
    ascotaterminal.h \
    command.h \
    logger.h \
        mainwindow.h \
    dialogedit.h \
    model.h \
    modeldelay.h \
    modelexport.h \
    modelpointer.h \
    qcallbackpythonbutton.h \
    registry.h

FORMS += \
        mainwindow.ui \
    dialogedit.ui

win32 {
        RC_FILE += main.rc
        OTHER_FILES += main.rc
}

include(version.pri)

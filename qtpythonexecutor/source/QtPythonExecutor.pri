INCLUDEPATH += $$PWD/include
LIBS += -L$$PWD\lib -lpython3 -lpython38

SOURCES += \
    $$PWD/qpythonexecutor.cpp

HEADERS += \
    $$PWD/qpythonexecutor.h

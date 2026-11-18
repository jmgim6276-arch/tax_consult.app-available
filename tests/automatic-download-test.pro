QT = core
CONFIG += c++11 console
TEMPLATE = app
TARGET = automatic-download-test
SOURCES += automatic-download-test.cpp
INCLUDEPATH += ../app
win32:LIBS += -lwinhttp -lversion

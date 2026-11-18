QT += core
QT -= gui
TEMPLATE = app
TARGET = release-protocol-test
CONFIG += console c++11
CONFIG -= app_bundle
SOURCES += manual-updates-test.cpp
INCLUDEPATH += ../app
win32: LIBS += -lwinhttp -lversion
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

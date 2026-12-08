QT += core
QT -= gui
TEMPLATE = app
TARGET = bridge-lifecycle
CONFIG += console c++11 release
VERSION=2.0.0.1210
QMAKE_TARGET_PRODUCT = Caishui Bridge QA
SOURCES += bridge-lifecycle.cpp
INCLUDEPATH += ../app
LIBS += -lversion -lwinhttp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

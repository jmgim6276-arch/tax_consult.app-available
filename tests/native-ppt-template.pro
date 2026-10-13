QT += core gui
TEMPLATE = app
TARGET = native-ppt-template
CONFIG += console c++11 release
INCLUDEPATH += ../app
include(../app/nativepresentationtemplate.pri)
SOURCES += native-ppt-template.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

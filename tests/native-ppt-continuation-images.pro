QT += core gui
TEMPLATE = app
TARGET = native-ppt-continuation-images
CONFIG += console c++11 release
INCLUDEPATH += ../app
include(../app/nativepresentationtemplate.pri)
SOURCES += native-ppt-continuation-images.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

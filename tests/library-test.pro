QT += core gui widgets testlib
TEMPLATE = app
TARGET = library-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += library-test.cpp
include(../app/library.pri)
RESOURCES += ../app/resources.qrc
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

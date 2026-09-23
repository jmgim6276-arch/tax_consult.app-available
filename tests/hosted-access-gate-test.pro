QT += core testlib
CONFIG += console c++11 testcase
CONFIG -= app_bundle
TEMPLATE = app
TARGET = hosted-access-gate-test
INCLUDEPATH += ../app
SOURCES += hosted-access-gate-test.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

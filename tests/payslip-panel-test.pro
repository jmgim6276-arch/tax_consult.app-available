QT += core gui widgets testlib
TEMPLATE = app
TARGET = payslip-panel-test
CONFIG += console c++11
INCLUDEPATH += ../app
SOURCES += payslip-panel-test.cpp
include(../app/payslip.pri)
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core gui widgets testlib
TEMPLATE = app
TARGET = invoice-processing-panel-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += invoice-processing-panel-test.cpp
HEADERS += ../app/invoiceprocessingpanel.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

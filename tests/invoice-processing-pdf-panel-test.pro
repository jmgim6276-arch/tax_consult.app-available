QT += core gui widgets testlib
TEMPLATE = app
TARGET = invoice-processing-pdf-panel-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += invoice-processing-pdf-panel-test.cpp
RESOURCES += ../app/invoicebatch.qrc
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

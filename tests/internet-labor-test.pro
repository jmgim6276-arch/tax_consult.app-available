QT += core gui widgets testlib
TEMPLATE = app
TARGET = internet-labor-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app

include(smart-tax-test.pro)
TARGET = internet-labor-test
SOURCES -= smart-tax-test.cpp
SOURCES += internet-labor-test.cpp
HEADERS += ../app/internetlaborpanel.h

win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

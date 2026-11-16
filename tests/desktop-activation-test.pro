QT += core gui widgets testlib
CONFIG += c++11 console release
TARGET = desktop-activation-test
INCLUDEPATH += ../app
SOURCES += desktop-activation-test.cpp
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core gui widgets testlib
CONFIG += console c++11 testcase
CONFIG -= app_bundle
TEMPLATE = app
TARGET = social-actual-bases-test
INCLUDEPATH += ../app
SOURCES += social-actual-bases-test.cpp ../app/socialcontribution.cpp ../app/dialogs/socialcontributiondialog.cpp
HEADERS += ../app/dialogs/socialcontributiondialog.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

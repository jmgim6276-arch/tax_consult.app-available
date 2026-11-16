QT += core gui widgets
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = social-modal-lifecycle-test
INCLUDEPATH += ../app
SOURCES += social-modal-lifecycle-test.cpp ../app/dialogs/socialcontributiondialog.cpp ../app/socialcontribution.cpp
HEADERS += ../app/dialogs/socialcontributiondialog.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

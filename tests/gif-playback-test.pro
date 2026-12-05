QT += widgets testlib
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = gif-playback-test
DESTDIR = .
INCLUDEPATH += ../app
HEADERS += ../app/dialogs/sourceinfodialog.h
SOURCES += gif-playback-test.cpp ../app/dialogs/originalhelp.cpp ../app/dialogs/sourceinfodialog.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

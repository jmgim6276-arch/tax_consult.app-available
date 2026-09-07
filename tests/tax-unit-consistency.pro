QT += core gui widgets
TEMPLATE = app
TARGET = tax-unit-consistency
CONFIG += console c++11 release
CONFIG -= app_bundle
INCLUDEPATH += .. ../app
SOURCES += tax-unit-consistency.cpp ../swtjzb.cpp ../cwtjbase.cpp ../cwtjms.cpp ../analysishelpers.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

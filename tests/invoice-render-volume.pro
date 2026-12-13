QT += core gui widgets
TEMPLATE = app
CONFIG += console c++11 release
TARGET = invoice-render-volume
INCLUDEPATH += ../app ..
SOURCES += invoice-render-volume.cpp ../app/historicalinvoicesource.cpp ../cwtjbase.cpp ../analysishelpers.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

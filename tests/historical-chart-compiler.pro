QT += core
QT -= gui
CONFIG += console c++11
TEMPLATE = app
TARGET = historical-chart-compiler
INCLUDEPATH += ..
SOURCES += historical-chart-compiler.cpp ../app/historicalchartcompiler.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

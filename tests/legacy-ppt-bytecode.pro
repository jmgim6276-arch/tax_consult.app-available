QT += core
QT -= gui
TEMPLATE = app
TARGET = legacy-ppt-bytecode-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app/legacy-ppt ..
SOURCES += legacy-ppt-bytecode.cpp ../app/legacy-ppt/legacypptruntime.cpp ../analysishelpers.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

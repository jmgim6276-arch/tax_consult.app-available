QT += core
TEMPLATE = app
TARGET = pdf-segment-parts-test
CONFIG += console c++11 release
SOURCES += pdf-segment-parts-test.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

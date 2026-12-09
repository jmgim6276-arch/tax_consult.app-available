QT += core

TEMPLATE = app
TARGET = pdf-parser
CONFIG += console c++11
CONFIG -= app_bundle

SOURCES += main.cpp extractor.cpp
HEADERS += extractor.h
include(../packaging/windows/helper.pri)

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

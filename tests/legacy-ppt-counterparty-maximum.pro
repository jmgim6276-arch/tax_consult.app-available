QT += core gui widgets
TEMPLATE = app
TARGET = legacy-ppt-counterparty-maximum
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
SOURCES += legacy-ppt-counterparty-maximum.cpp ../swtjzb.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

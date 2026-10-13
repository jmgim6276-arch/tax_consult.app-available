QT += core gui widgets
TEMPLATE = app
TARGET = legacy-ppt-tax-rate-charts
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
SOURCES += legacy-ppt-tax-rate-charts.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp ../swtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

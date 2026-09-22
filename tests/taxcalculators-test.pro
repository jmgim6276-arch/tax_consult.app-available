QT = core testlib
TEMPLATE = app
TARGET = taxcalculators-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += taxcalculators-test.cpp ../app/historicaltaxcalculations.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 -ffloat-store

include(../app/taxcalculators.pri)

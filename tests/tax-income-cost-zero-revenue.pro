QT += core gui widgets
TEMPLATE = app
TARGET = tax-income-cost-zero-revenue
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
!exists($$OUT_PWD/oracle-swtjzb.cpp):error(Run tests/prepare-tax-rate-oracle.py first)
SOURCES += tax-income-cost-zero-revenue.cpp $$OUT_PWD/oracle-swtjzb.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

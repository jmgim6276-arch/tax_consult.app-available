QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-tax-assets-chart
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/nativepresentationtemplate.pri)
include(../app/historicaltaxpresentationsections.pri)
include(../app/historicaltaxassetschapter.pri)
include(../app/historicaltaxassetschart.pri)
!exists($$OUT_PWD/oracle-swtjzb.cpp):error(Run tests/prepare-tax-rate-oracle.py first)
SOURCES += native-ppt-tax-assets-chart.cpp $$OUT_PWD/oracle-swtjzb.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

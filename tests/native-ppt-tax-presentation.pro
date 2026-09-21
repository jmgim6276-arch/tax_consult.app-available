QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-tax-presentation
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/historicaltaxpresentation.pri)
!exists($$OUT_PWD/oracle-swtjzb.cpp):error(Run tests/prepare-tax-profit-oracle.py first)
SOURCES += native-ppt-tax-presentation.cpp $$OUT_PWD/oracle-swtjzb.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-narrative
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/nativepresentationtemplate.pri)
include(../app/historicalpresentationnarrative.pri)
include(../app/historicalpresentationcharts.pri)
!exists($$OUT_PWD/oracle-cwtjms.cpp):error(Run tests/prepare-ppt-narrative-oracle.py with this build directory first)
SOURCES += native-ppt-narrative.cpp $$OUT_PWD/oracle-cwtjms.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjzb.cpp ../swtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

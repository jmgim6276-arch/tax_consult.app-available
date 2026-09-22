QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-financial-assets
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/nativepresentationtemplate.pri)
include(../app/historicalpresentationsections.pri)
include(../app/historicalfinancialassetschapter.pri)
!exists($$OUT_PWD/oracle-cwtjms.cpp):error(Run prepare-financial-assets-oracle.py first)
SOURCES += native-ppt-financial-assets.cpp $$OUT_PWD/oracle-cwtjms.cpp ../analysishelpers.cpp ../cwtjbase.cpp $$OUT_PWD/oracle-cwtjzb.cpp ../swtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-tax-summary
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/nativepresentationtemplate.pri)
include(../app/historicaltaxpresentationsections.pri)
include(../app/historicaltaxpresentationcharts.pri)
SOURCES += native-ppt-tax-summary.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp ../swtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

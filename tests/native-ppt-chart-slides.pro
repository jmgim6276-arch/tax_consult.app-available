QT += core gui widgets
TEMPLATE = app
TARGET = native-ppt-chart-slides
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)
include(../app/historicalpresentationcharts.pri)
include(../app/nativepresentationtemplate.pri)
SOURCES += native-ppt-chart-slides.cpp ../analysishelpers.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp ../swtjzb.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

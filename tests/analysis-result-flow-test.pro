QT += core gui widgets testlib
include(../app/reading.pri)
TEMPLATE = app
TARGET = analysis-result-flow-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += analysis-result-flow-test.cpp ../app/analysisparameters.cpp ../app/analysisparameterswidget.cpp ../app/analysisworkspace.cpp ../app/analysisresultwidget.cpp ../app/fileslotwidget.cpp ../app/stepindicator.cpp
HEADERS += ../app/analysisparameters.h ../app/analysisreview.h ../app/analysisparameterswidget.h ../app/analysisworkspace.h ../app/analysisresultwidget.h ../app/fileslotwidget.h ../app/moduledefinition.h ../app/stepindicator.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

SOURCES += ../app/inlinepreviewwidget.cpp
HEADERS += ../app/inlinepreviewwidget.h
RESOURCES += ../app/resources.qrc

QT += core gui widgets testlib
TEMPLATE = app
TARGET = reading-view-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
include(../app/reading.pri)
SOURCES += reading-view-test.cpp ../app/analysisresultwidget.cpp ../app/analysisworkspace.cpp ../app/analysisparameters.cpp ../app/analysisparameterswidget.cpp ../app/fileslotwidget.cpp ../app/stepindicator.cpp
HEADERS += ../app/analysisresultwidget.h ../app/analysisreview.h ../app/analysisworkspace.h ../app/analysisparameters.h ../app/analysisparameterswidget.h ../app/fileslotwidget.h ../app/stepindicator.h
RESOURCES += ../app/resources.qrc
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

SOURCES += ../app/inlinepreviewwidget.cpp
HEADERS += ../app/inlinepreviewwidget.h

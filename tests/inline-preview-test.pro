QT += core gui widgets testlib
include(../app/reading.pri)
TEMPLATE = app
TARGET = inline-preview-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += inline-preview-test.cpp ../app/inlinepreviewwidget.cpp ../app/analysisworkspace.cpp ../app/analysisresultwidget.cpp ../app/analysisparameters.cpp ../app/analysisparameterswidget.cpp ../app/fileslotwidget.cpp ../app/stepindicator.cpp
HEADERS += ../app/inlinepreviewwidget.h ../app/analysisworkspace.h ../app/analysisresultwidget.h ../app/analysisparameterswidget.h ../app/fileslotwidget.h ../app/stepindicator.h
RESOURCES += ../app/resources.qrc
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

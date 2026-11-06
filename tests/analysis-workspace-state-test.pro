QT += core gui widgets
include(../app/reading.pri)

TEMPLATE = app
TARGET = analysis-workspace-state-test
CONFIG += console c++11
CONFIG -= app_bundle

INCLUDEPATH += ../app

SOURCES += \
    analysis-workspace-state-test.cpp \
    ../app/analysisparameters.cpp \
    ../app/analysisparameterswidget.cpp \
    ../app/analysisworkspace.cpp \
    ../app/analysisresultwidget.cpp \
    ../app/fileslotwidget.cpp \
    ../app/stepindicator.cpp

HEADERS += \
    ../app/analysisparameters.h \
    ../app/analysisparameterswidget.h \
    ../app/analysisworkspace.h \
    ../app/analysisresultwidget.h \
    ../app/analysisreview.h \
    ../app/fileslotwidget.h \
    ../app/moduledefinition.h \
    ../app/stepindicator.h

SOURCES += ../app/inlinepreviewwidget.cpp
HEADERS += ../app/inlinepreviewwidget.h

include(../app/payslip.pri)

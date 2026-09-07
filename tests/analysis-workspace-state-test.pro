QT += core gui widgets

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
    ../app/fileslotwidget.cpp \
    ../app/stepindicator.cpp

HEADERS += \
    ../app/analysisparameters.h \
    ../app/analysisparameterswidget.h \
    ../app/analysisworkspace.h \
    ../app/fileslotwidget.h \
    ../app/moduledefinition.h \
    ../app/stepindicator.h

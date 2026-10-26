QT += core gui
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = report-word-cli
INCLUDEPATH += ../app
SOURCES += report-word-cli.cpp
include(../app/reportword.pri)
RESOURCES += ../app/reportcenter.qrc

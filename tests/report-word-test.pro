QT += core gui testlib
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = report-word-test
INCLUDEPATH += ../app
SOURCES += report-word-test.cpp
include(../app/reportword.pri)
RESOURCES += ../app/reportcenter.qrc

QT += core gui testlib
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = word-export-worker-test
INCLUDEPATH += ../app
SOURCES += word-export-worker-test.cpp
include(../app/reportword.pri)
RESOURCES += ../app/reportcenter.qrc

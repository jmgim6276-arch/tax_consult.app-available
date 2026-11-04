QT += core gui testlib
CONFIG += console testcase c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = report-center-presentation-test
INCLUDEPATH += ../app
SOURCES += report-center-presentation-test.cpp
RESOURCES += ../app/reportcenter.qrc

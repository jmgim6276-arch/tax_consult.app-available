QT += core
QT -= gui
CONFIG += console c++11 release
CONFIG -= app_bundle
TEMPLATE = app
TARGET = local-session-authorization-test
INCLUDEPATH += ../app
SOURCES += local-session-authorization-test.cpp

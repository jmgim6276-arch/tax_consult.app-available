QT += core gui gui-private widgets testlib
CONFIG += console testcase c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = contentcatalog-test
SOURCES += contentcatalog_test.cpp
SOURCES += ../../app/socialcontribution.cpp ../../app/deductionitems.cpp ../../app/taxparametercatalog.cpp
SOURCES += ../../app/contracttemplate.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core gui widgets
TEMPLATE = app
CONFIG += console c++11 release
TARGET = report-batch-import-probe
INCLUDEPATH += ../app
SOURCES += report-batch-import-probe.cpp
HEADERS += ../app/reportbatchimport.h ../app/wordrenderjob.h
RESOURCES += ../app/reportcenter.qrc
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

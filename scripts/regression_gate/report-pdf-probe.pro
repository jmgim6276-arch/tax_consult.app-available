QT += core gui widgets
TEMPLATE = app
CONFIG += console c++11 release
TARGET = report-pdf-probe
ROOT = $$PWD/../..
INCLUDEPATH += $$ROOT $$ROOT/app
SOURCES += $$PWD/report-pdf-probe.cpp $$ROOT/parsecwtj.cpp $$ROOT/cwtjbase.cpp $$ROOT/analysishelpers.cpp \
           $$ROOT/app/financialworkbook.cpp $$ROOT/app/businessworkbookreader.cpp \
           $$ROOT/app/calamineprocessworkbookreader.cpp $$ROOT/app/pdfiumfinancialworkbookreader.cpp
HEADERS += $$ROOT/app/calamineprocessworkbookreader.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

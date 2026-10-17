QT += core gui widgets
TEMPLATE = app
TARGET = invoice-processing-reuse-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += invoice-processing-reuse-test.cpp \
    ../app/financialworkbook.cpp \
    ../app/calamineprocessworkbookreader.cpp \
    ../app/pdfiumfinancialworkbookreader.cpp
HEADERS += ../app/financialworkbook.h \
    ../app/calamineprocessworkbookreader.h \
    ../app/pdfiumfinancialworkbookreader.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

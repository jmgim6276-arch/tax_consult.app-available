QT += core
QT -= gui
TEMPLATE = app
TARGET = invoice-processing-pdf-worker
CONFIG += console c++11
CONFIG -= app_bundle
SOURCES += ../app/invoiceprocessingpdfworker.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

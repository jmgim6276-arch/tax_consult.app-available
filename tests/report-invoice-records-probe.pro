QT += core
QT -= gui
TEMPLATE = app
CONFIG += console c++11 release
TARGET = report-invoice-records-probe
INCLUDEPATH += ../app
SOURCES += report-invoice-records-probe.cpp ../app/invoiceimportcontroller.cpp ../app/calamineprocessworkbookreader.cpp ../app/financialworkbook.cpp
HEADERS += ../app/invoiceimportcontroller.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core
QT -= gui
TEMPLATE = app
CONFIG += console c++11 release
TARGET = invoice-sheet-policy-probe
INCLUDEPATH += ../app
SOURCES += invoice-sheet-policy-probe.cpp ../app/invoiceimportcontroller.cpp ../app/calamineprocessworkbookreader.cpp ../app/financialworkbook.cpp
HEADERS += ../app/invoiceimportcontroller.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

DEFINES += INVOICE_POLICY_AVAILABLE
RESOURCES += ../app/reportcenter.qrc

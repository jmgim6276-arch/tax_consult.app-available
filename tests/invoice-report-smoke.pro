QT += core gui widgets
TEMPLATE = app
TARGET = invoice-report-smoke
CONFIG += console c++11 release
CONFIG -= app_bundle
INCLUDEPATH += ../app ..
SOURCES += invoice-report-smoke.cpp ../app/invoicereportrenderer.cpp ../app/nativepresentationwriter.cpp ../app/invoiceimportcontroller.cpp ../app/financialworkbook.cpp ../app/calamineprocessworkbookreader.cpp
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

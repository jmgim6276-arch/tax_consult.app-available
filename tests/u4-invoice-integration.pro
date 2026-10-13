QT += core gui widgets printsupport
TEMPLATE = app
TARGET = u4-invoice-integration
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app ..
SOURCES += u4-invoice-integration.cpp \
    ../app/invoiceimportcontroller.cpp \
    ../app/invoicereportrenderer.cpp \
    ../app/calamineprocessworkbookreader.cpp \
    ../app/financialworkbook.cpp \
    ../app/nativepresentationwriter.cpp
HEADERS += ../app/invoiceimportcontroller.h \
    ../app/invoicereportrenderer.h \
    ../app/calamineprocessworkbookreader.h \
    ../app/financialworkbook.h \
    ../app/nativepresentationwriter.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

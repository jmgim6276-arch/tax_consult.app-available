QT += core gui widgets printsupport

TEMPLATE = app
TARGET = input-business-smoke
CONFIG += console c++11
CONFIG -= app_bundle

INCLUDEPATH += ../app ..

SOURCES += \
    input-business-smoke.cpp \
    ../app/businessworkbookreader.cpp \
    ../app/calamineprocessworkbookreader.cpp \
    ../app/pdfiumfinancialworkbookreader.cpp \
    ../app/financialworkbook.cpp \
    ../app/invoiceimportcontroller.cpp \
    ../app/invoicereportrenderer.cpp \
    ../analysishelpers.cpp \
    ../cwtjbase.cpp \
    ../parsecwtj.cpp

HEADERS += \
    ../app/businessworkbookreader.h \
    ../app/calamineprocessworkbookreader.h \
    ../app/pdfiumfinancialworkbookreader.h \
    ../app/financialworkbook.h \
    ../app/invoiceimportcontroller.h \
    ../app/invoicereportrenderer.h \
    ../analysishelpers.h \
    ../cwtjbase.h \
    ../parsecwtj.h

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}
SOURCES += ../app/nativepresentationwriter.cpp

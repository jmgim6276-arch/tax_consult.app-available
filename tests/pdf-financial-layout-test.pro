QT += core gui widgets
TEMPLATE = app
TARGET = pdf-financial-layout-test
CONFIG += console c++11 release
INCLUDEPATH += ../app ..
SOURCES += pdf-financial-layout-test.cpp ../parsecwtj.cpp ../cwtjbase.cpp ../analysishelpers.cpp ../app/financialworkbook.cpp ../app/businessworkbookreader.cpp ../app/calamineprocessworkbookreader.cpp ../app/pdfiumfinancialworkbookreader.cpp
HEADERS += ../app/calamineprocessworkbookreader.h
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

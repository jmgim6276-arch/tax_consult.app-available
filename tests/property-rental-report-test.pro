QT += core gui widgets testlib
TEMPLATE = app
TARGET = property-rental-report-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += property-rental-report-test.cpp ../app/historicalsmarttaxsupport.cpp
HEADERS += ../app/propertyrentalpanel.h ../app/propertyrentalreport.h
contains(CONFIG, rental_source_oracle) { DEFINES += PROPERTY_RENTAL_SOURCE_ORACLE }
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

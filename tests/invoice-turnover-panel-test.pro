QT += widgets testlib
CONFIG += testcase console c++11
CONFIG -= app_bundle
TARGET = invoice-turnover-panel-test
INCLUDEPATH += ../app
SOURCES += invoice-turnover-panel-test.cpp
HEADERS += ../app/invoiceturnoverpanel.h ../app/workauthorization.h

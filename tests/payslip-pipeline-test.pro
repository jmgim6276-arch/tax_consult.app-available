QT += core gui widgets testlib
TEMPLATE = app
TARGET = payslip-pipeline-test
CONFIG += console c++11
INCLUDEPATH += ../app
SOURCES += payslip-pipeline-test.cpp ../app/accountclient.cpp ../app/accounttransport.cpp ../app/accountstore.cpp
HEADERS += ../app/accountclient.h ../app/accounttransport.h ../app/accountstore.h
include(../app/payslipaccount.pri)
include(../app/payslip.pri)
LIBS += -lwinhttp -lcrypt32 -lbcrypt
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

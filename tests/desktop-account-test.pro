QT += core gui widgets testlib
TEMPLATE = app
TARGET = desktop-account-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += desktop-account-test.cpp ../app/accountclient.cpp ../app/accounttransport.cpp ../app/accountstore.cpp ../app/accountwidget.cpp ../app/accountlogindialog.cpp
include(../app/payslipaccount.pri)
HEADERS += ../app/accountclient.h ../app/accounttransport.h ../app/accountstore.h ../app/accountwidget.h ../app/accountlogindialog.h ../app/accountpresentation.h ../app/workauthorization.h
RESOURCES += ../app/resources.qrc ../app/account.qrc
LIBS += -lwinhttp -lcrypt32 -lbcrypt
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

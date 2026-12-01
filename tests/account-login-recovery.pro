QT += core gui widgets testlib
TEMPLATE = app
CONFIG += console c++11 release
TARGET = account-login-recovery
INCLUDEPATH += ../app
SOURCES += account-login-recovery.cpp ../app/accountclient.cpp ../app/accounttransport.cpp ../app/accountstore.cpp ../app/accountwidget.cpp ../app/accountlogindialog.cpp ../app/payslipmailtransport.cpp
HEADERS += ../app/accountclient.h ../app/accountwidget.h ../app/accountlogindialog.h ../app/payslipmailtransport.h
RESOURCES += ../app/account.qrc
LIBS += -lwinhttp -lcrypt32 -lbcrypt
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core gui widgets printsupport xml
TEMPLATE = app
CONFIG += console c++11
TARGET = payslip-http-driver
DEFINES += CAISHUI_ACCOUNT_CLIENT CAISHUI_ACCOUNT_LOCAL_REHEARSAL CAISHUI_BUSINESS_ENGINE
INCLUDEPATH += $$APP_DIR $$PRODUCTION_BUILD
SOURCES += $$PWD/payslip-http-driver.cpp
isEmpty(PRODUCTION_OBJECT_RESPONSE): error(Supply the fixed production objects response file)
LIBS += @$$PRODUCTION_OBJECT_RESPONSE -lshell32 -lversion -lwinhttp -lcrypt32 -lbcrypt
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

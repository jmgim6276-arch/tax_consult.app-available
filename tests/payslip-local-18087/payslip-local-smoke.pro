QT += core gui widgets printsupport xml
TEMPLATE = app
CONFIG += console c++11
TARGET = payslip-local-smoke
DEFINES += CAISHUI_ACCOUNT_CLIENT CAISHUI_ACCOUNT_LOCAL_REHEARSAL CAISHUI_BUSINESS_ENGINE
INCLUDEPATH += $$APP_DIR $$PRODUCTION_BUILD
SOURCES += $$PWD/payslip-local-smoke.cpp
isEmpty(PRODUCTION_OBJECT_RESPONSE): error(Supply fixed production objects)
LIBS += @$$PRODUCTION_OBJECT_RESPONSE -lshell32 -lversion -lwinhttp -lcrypt32 -lbcrypt
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

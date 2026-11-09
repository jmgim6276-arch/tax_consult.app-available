QT += core gui widgets printsupport xml testlib
TEMPLATE = app
CONFIG += console c++11
TARGET = payslip-v2-visual-helper
DEFINES += CAISHUI_ACCOUNT_CLIENT CAISHUI_ACCOUNT_LOCAL_REHEARSAL CAISHUI_BUSINESS_ENGINE
APP_DIR = $$clean_path($$PWD/../app)
INCLUDEPATH += $$APP_DIR $$PRODUCTION_BUILD
SOURCES += $$PWD/payslip-v2-visual-helper.cpp
isEmpty(PRODUCTION_OBJECT_RESPONSE): error(Supply the fixed production objects response file)
LIBS += @$$PRODUCTION_OBJECT_RESPONSE -lshell32 -lversion -lwinhttp -lcrypt32 -lbcrypt
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += core network
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = hosted-live-session-test
INCLUDEPATH += ../app
isEmpty(CAISHUI_HOSTED_ACCOUNT_URL): error(CAISHUI_HOSTED_ACCOUNT_URL is required)
HOSTED_ACCOUNT_HEADER_CONTENT = "static const char CAISHUI_ACCOUNT_API_ORIGIN[] = \"$$CAISHUI_HOSTED_ACCOUNT_URL\";"
write_file($$OUT_PWD/hostedaccountorigin.h, HOSTED_ACCOUNT_HEADER_CONTENT)
INCLUDEPATH += $$OUT_PWD
SOURCES += hosted-live-session-test.cpp ../app/hostedaccountclient.cpp
win32: LIBS += -lwinhttp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

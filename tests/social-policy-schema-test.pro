QT += core gui widgets testlib
CONFIG += c++11 console release
TARGET = social-policy-schema-test
INCLUDEPATH += ../app
SOURCES += social-policy-schema-test.cpp ../app/socialcontribution.cpp
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

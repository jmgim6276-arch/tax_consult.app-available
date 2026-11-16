QT += core gui widgets testlib
CONFIG += c++11 console release
TARGET = report-upload-guidance-test
INCLUDEPATH += ../app
SOURCES += report-upload-guidance-test.cpp
RESOURCES += ../app/reportcenter.qrc
QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

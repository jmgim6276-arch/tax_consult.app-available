include(smart-tax-test.pro)
TARGET = report-center-test
SOURCES -= smart-tax-test.cpp
SOURCES += report-center-test.cpp
RESOURCES += ../app/reportcenter.qrc
include(../app/reportword.pri)

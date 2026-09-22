QT = core testlib
TEMPLATE = app
TARGET = monthly-payroll-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += monthly-payroll-test.cpp ../app/monthlypayroll.cpp
include(../app/taxcalculators.pri)

QT += core gui widgets gui-private testlib
TEMPLATE = app
TARGET = monthly-employee-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += monthly-employee-test.cpp ../app/monthlyemployeepayroll.cpp ../app/monthlyemployeeio.cpp ../app/monthlypayrollpanel.cpp ../app/financialworkbook.cpp ../app/calamineprocessworkbookreader.cpp
HEADERS += ../app/monthlypayrollpanel.h
include(../app/taxcalculators.pri)

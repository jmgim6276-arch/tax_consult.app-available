QT += core gui widgets testlib
TEMPLATE = app
TARGET = salary-measurement-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
SOURCES += salary-measurement-test.cpp \
    ../app/taxcalculators.cpp ../app/historicaltaxcalculations.cpp \
    ../app/monthlypayroll.cpp ../app/socialcontribution.cpp ../app/deductionitems.cpp \
    ../app/dialogs/socialcontributiondialog.cpp ../app/dialogs/deductionitemsdialog.cpp
HEADERS += ../app/dialogs/socialcontributiondialog.h ../app/dialogs/deductionitemsdialog.h
RESOURCES += ../app/resources.qrc
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

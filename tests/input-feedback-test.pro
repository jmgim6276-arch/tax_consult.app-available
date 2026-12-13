include(analysis-workspace-state-test.pro)
QT += testlib gui-private
TARGET = input-feedback-test
SOURCES -= analysis-workspace-state-test.cpp
SOURCES += input-feedback-test.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
SOURCES += ../app/monthlyemployeepayroll.cpp ../app/monthlyemployeeio.cpp ../app/monthlypayrollpanel.cpp ../app/financialworkbook.cpp ../app/calamineprocessworkbookreader.cpp
HEADERS += ../app/monthlypayrollpanel.h ../app/inputfeedback.h
include(../app/taxcalculators.pri)

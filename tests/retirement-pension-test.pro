include(smart-tax-test.pro)
TARGET = retirement-pension-test
SOURCES -= smart-tax-test.cpp
SOURCES += retirement-pension-test.cpp
HEADERS += ../app/retirementpensionpanel.h ../app/retirementregions.h
HEADERS += ../app/retirementpensiondata.h ../app/pensiondatatransport.h
win32: LIBS += -lwinhttp

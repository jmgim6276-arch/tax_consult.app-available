include(../../tests/report-center-business-test.pro)
SOURCES -= $$absolute_path(../../tests/report-center-test.cpp, $$PWD)
SOURCES += $$PWD/report-ui-error.cpp
TARGET = report-ui-error

include(analysis-workspace-state-test.pro)
QT += testlib
TARGET = invoice-report-auto-open-test
SOURCES -= analysis-workspace-state-test.cpp
SOURCES += invoice-report-auto-open-test.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

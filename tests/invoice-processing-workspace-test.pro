include(analysis-workspace-state-test.pro)
TARGET = invoice-processing-workspace-test
SOURCES -= analysis-workspace-state-test.cpp
SOURCES += invoice-processing-workspace-test.cpp
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

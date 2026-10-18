include(invoiceprocessingtest.pro)
TARGET = invoice-restoration-test
SOURCES -= ../tests/invoice-processing-main-test.cpp
SOURCES += ../tests/invoice-restoration-test.cpp
OBJECTS_DIR = ../invoice-processing-main/release

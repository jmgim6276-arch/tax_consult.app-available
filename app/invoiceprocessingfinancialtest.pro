include(invoiceprocessingtest.pro)
TARGET = invoice-processing-financial-flow-test
SOURCES -= ../tests/invoice-processing-main-test.cpp
SOURCES += ../tests/financial-controller-flow-test.cpp
# Same source and compile flags as private full-main test; reuse its objects.
OBJECTS_DIR = ../invoice-processing-main/release

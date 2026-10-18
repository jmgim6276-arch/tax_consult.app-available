include(u4-invoice-integration.pro)
TARGET = invoice-processing-data-test
SOURCES -= u4-invoice-integration.cpp
SOURCES += invoice-processing-data-test.cpp
HEADERS += ../app/invoiceprocessingpreview.h

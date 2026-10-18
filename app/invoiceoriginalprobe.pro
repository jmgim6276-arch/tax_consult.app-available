include(invoicerestorationtest.pro)
TARGET = invoice-original-probe
SOURCES -= ../tests/invoice-restoration-test.cpp
SOURCES += ../tests/invoice-original-probe.cpp historicalinvoicesource.cpp historicalinvoicerenderer.cpp
SOURCES = $$unique(SOURCES)

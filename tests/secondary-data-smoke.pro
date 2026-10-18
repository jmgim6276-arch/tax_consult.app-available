include(financial-business-smoke.pro)
TARGET = secondary-data-smoke
SOURCES -= financial-business-smoke.cpp
SOURCES += secondary-data-smoke.cpp \
    ../app/legacybusinessanalysisadapter.cpp \
    ../app/analysisparameters.cpp \
    ../app/invoiceimportcontroller.cpp \
    ../app/invoicereportrenderer.cpp
HEADERS += ../app/legacybusinessanalysisadapter.h \
    ../app/analysisreview.h \
    ../app/invoiceimportcontroller.h

SOURCES += ../app/historicalinvoicesource.cpp ../app/historicalinvoicerenderer.cpp
SOURCES = $$unique(SOURCES)

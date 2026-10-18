include(financial-business-smoke.pro)
TARGET = analysis-review-integration
SOURCES -= financial-business-smoke.cpp
SOURCES += analysis-review-integration.cpp ../app/legacybusinessanalysisadapter.cpp ../app/analysisparameters.cpp ../app/invoiceimportcontroller.cpp ../app/invoicereportrenderer.cpp
HEADERS += ../app/analysisreview.h ../app/businessanalysisadapter.h ../app/legacybusinessanalysisadapter.h

SOURCES += ../app/historicalinvoicesource.cpp ../app/historicalinvoicerenderer.cpp
SOURCES = $$unique(SOURCES)

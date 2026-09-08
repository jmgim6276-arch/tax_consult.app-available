QT += core gui widgets

TEMPLATE = app
TARGET = caishui-ui-shell
CONFIG += c++11

VERSION = 0.1.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    analysisparameters.cpp \
    analysisparameterswidget.cpp \
    businessanalysisadapter.cpp \
    businessanalysiscontroller.cpp \
    modulecatalog.cpp \
    smarttaxengine.cpp \
    historicaltaxcalculations.cpp \
    smarttaxworkspace.cpp \
    analysisworkspace.cpp \
    fileslotwidget.cpp \
    stepindicator.cpp

HEADERS += \
    mainwindow.h \
    analysisparameters.h \
    analysisparameterswidget.h \
    businessanalysisadapter.h \
    businessanalysiscontroller.h \
    moduledefinition.h \
    modulecatalog.h \
    smarttaxengine.h \
    historicaltaxcalculations.h \
    smarttaxworkspace.h \
    analysisworkspace.h \
    fileslotwidget.h \
    stepindicator.h

RESOURCES += resources.qrc

contains(CONFIG, business_engine) {
    RESOURCES += historical-report-resources.qrc
    QT += printsupport
    DEFINES += CAISHUI_BUSINESS_ENGINE

    INCLUDEPATH += $$PWD/..

    SOURCES += \
        legacybusinessanalysisadapter.cpp \
        legacyfinancialanalysisengine.cpp \
        businessworkbookreader.cpp \
        calamineprocessworkbookreader.cpp \
        pdfiumfinancialworkbookreader.cpp \
        financialworkbook.cpp \
        invoiceimportcontroller.cpp \
        invoicereportrenderer.cpp \
        analysisreportcomposer.cpp \
        nativereportrenderer.cpp \
        historicalfinancialrenderer.cpp \
        historicalhtmlrenderer.cpp \
        historicaltaxrenderer.cpp \
        historicaltaxsource.cpp \
        historicalfinancialsource.cpp \
        historicalchartcompiler.cpp \
        nativepresentationwriter.cpp \
        ../analysishelpers.cpp \
        ../cwtjbase.cpp \
        ../cwtjms.cpp \
        ../cwtjzb.cpp \
        ../parsecwtj.cpp \
        ../swtjzb.cpp

    HEADERS += \
        legacybusinessanalysisadapter.h \
        legacyfinancialanalysisengine.h \
        businessworkbookreader.h \
        calamineprocessworkbookreader.h \
        pdfiumfinancialworkbookreader.h \
        financialworkbook.h \
        invoiceimportcontroller.h \
        invoicereportrenderer.h \
        analysisreportcomposer.h \
        nativereportrenderer.h \
        historicalfinancialrenderer.h \
        historicalhtmlrenderer.h \
        historicaltaxrenderer.h \
        historicaltaxsource.h \
        historicalfinancialsource.h \
        historicalchartcompiler.h \
        ../analysishelpers.h \
        ../cwtjbase.h \
        ../cwtjms.h \
        ../cwtjzb.h \
        ../parsecwtj.h \
        ../swtjzb.h
}

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

win32 {
    QMAKE_TARGET_PRODUCT = 财税分析工具 UI 壳
    QMAKE_TARGET_DESCRIPTION = 财务报表与进销项发票分析桌面应用壳
    QMAKE_TARGET_COMPANY = Caishui Analysis
    QMAKE_TARGET_COPYRIGHT = Copyright 2026
}

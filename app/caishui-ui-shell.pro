QT += core gui widgets

TEMPLATE = app
TARGET = caishui-ui-shell
CONFIG += c++11

isEmpty(CAISHUI_APP_VERSION): CAISHUI_APP_VERSION = 0.2.0.914
VERSION = $$CAISHUI_APP_VERSION
VERSION_HEADER_CONTENT = "static const char CAISHUI_VERSION[] = \"$$VERSION\";"
write_file($$OUT_PWD/caishui-version.h, VERSION_HEADER_CONTENT)
INCLUDEPATH += $$OUT_PWD
HEADERS += $$OUT_PWD/caishui-version.h

SOURCES += \
    main.cpp \
    updateclient.cpp \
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
    inlinepreviewwidget.cpp \
    analysisresultwidget.cpp \
    fileslotwidget.cpp \
    stepindicator.cpp

HEADERS += \
    startupappearance.h \
    updateclient.h \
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
    inlinepreviewwidget.h \
    analysisresultwidget.h \
    analysisreview.h \
    fileslotwidget.h \
    stepindicator.h

RESOURCES += resources.qrc
include(smarttaxreports.pri)
include(library.pri)
include(reading.pri)
contains(CONFIG, account_client) {
    !win32: error(Account client requires Windows)
    isEmpty(CAISHUI_ACCOUNT_URL): error(CAISHUI_ACCOUNT_URL is required)
    DEFINES += CAISHUI_ACCOUNT_CLIENT
    contains(CONFIG, account_local_rehearsal): DEFINES += CAISHUI_ACCOUNT_LOCAL_REHEARSAL
    ACCOUNT_HEADER_CONTENT = "static const char CAISHUI_ACCOUNT_ORIGIN[] = \"$$CAISHUI_ACCOUNT_URL\";"
    write_file($$OUT_PWD/account-endpoint.h, ACCOUNT_HEADER_CONTENT)
    SOURCES += accountclient.cpp accounttransport.cpp accountstore.cpp accountwidget.cpp
    HEADERS += accountclient.h accounttransport.h accountstore.h accountwidget.h workauthorization.h $$OUT_PWD/account-endpoint.h
    LIBS += -lwinhttp -lcrypt32 -lbcrypt
}

contains(CONFIG, hosted_account_client) {
    contains(CONFIG, account_client): error(Choose one account service)
    !win32: error(Hosted account client requires Windows)
    isEmpty(CAISHUI_HOSTED_ACCOUNT_URL): error(CAISHUI_HOSTED_ACCOUNT_URL is required)
    DEFINES += CAISHUI_HOSTED_ACCOUNT_CLIENT
    HOSTED_ACCOUNT_HEADER_CONTENT = "static const char CAISHUI_ACCOUNT_API_ORIGIN[] = \"$$CAISHUI_HOSTED_ACCOUNT_URL\";"
    write_file($$OUT_PWD/hostedaccountorigin.h, HOSTED_ACCOUNT_HEADER_CONTENT)
    SOURCES += hostedaccountclient.cpp hostedlogindialog.cpp hostedauthorizedadapter.cpp
    HEADERS += hostedaccountclient.h hostedlogindialog.h hostedauthorizedadapter.h workauthorization.h $$OUT_PWD/hostedaccountorigin.h
    LIBS += -lwinhttp
}

contains(CONFIG, business_engine) {
    include(legacy-ppt.pri)
    include(historicaltaxpresentation.pri)
    QT += printsupport
    DEFINES += CAISHUI_BUSINESS_ENGINE
    SOURCES += installverification.cpp
    HEADERS += installverification.h

    INCLUDEPATH += $$PWD/..

    SOURCES += \
        legacybusinessanalysisadapter.cpp \
        legacyfinancialanalysisengine.cpp \
        invoiceimportcontroller.cpp \
        invoicereportrenderer.cpp \
        analysisreportcomposer.cpp \
        nativereportrenderer.cpp \
        historicalfinancialrenderer.cpp \
        historicaltaxrenderer.cpp \
        historicaltaxsource.cpp \
        historicalfinancialsource.cpp \
        nativepresentationwriter.cpp \
        ../cwtjms.cpp \
        ../cwtjzb.cpp \
        ../parsecwtj.cpp \
        ../swtjzb.cpp

    HEADERS += \
        legacybusinessanalysisadapter.h \
        legacyfinancialanalysisengine.h \
        calamineprocessworkbookreader.h \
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
        equityreportsection.h \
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

# Test-only executable: the customer entry has no verification command or
# environment-variable bypass for paid work.
contains(CONFIG, account_verification) {
    !contains(CONFIG, account_client): error(Account verification requires account_client)
    QT += testlib
    CONFIG += console
    TARGET = desktop-account-window-test
    SOURCES -= main.cpp
    SOURCES += $$PWD/../tests/desktop-account-test.cpp
}

include(taxcalculators.pri)

include(dialogs/dialogs.pri)

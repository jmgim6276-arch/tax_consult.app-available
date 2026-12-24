QT += core gui widgets printsupport

TEMPLATE = app
HEADERS += propertyrentalpanel.h propertyrentalreport.h
HEADERS += invoiceturnoverpanel.h
HEADERS += contentcatalog.h contentsync.h
HEADERS += adaptivewindow.h desktopdisplaypolicy.h customerpromptstyle.h
HEADERS += displaydiagnostics.h nativedisplayprobe.h
HEADERS += windowreadability.h desktopactivation.h
HEADERS += manualupdates.h manualupdatefetch.h
HEADERS += automaticupdate.h
win32-g++: QMAKE_LFLAGS += -Wl,--large-address-aware -Wl,--dynamicbase -Wl,--nxcompat
win32:LIBS += -lversion
TARGET = caishui-ui-shell
contains(CONFIG, report_test_entry) {
    !contains(CONFIG, business_engine): error(Report test entry requires business_engine)
    contains(CONFIG, account_client): error(Report test entry is an independent internal test build)
    TARGET = caishui-report-test
    DEFINES += CAISHUI_REPORT_TEST_ENTRY
    SOURCES += reporttestentry.cpp
    HEADERS += reporttestentry.h
}
CONFIG += c++11

include(product-version.pri)
!isEmpty(CAISHUI_BUILD_CHANNEL) {
    !equals(CAISHUI_BUILD_CHANNEL, stable):!equals(CAISHUI_BUILD_CHANNEL, test): error(Invalid managed build channel)
    CAISHUI_RELEASE_CHANNEL = $$CAISHUI_BUILD_CHANNEL
}
isEmpty(CAISHUI_APP_VERSION): CAISHUI_APP_VERSION = $$CAISHUI_RELEASE_VERSION
VERSION = $$CAISHUI_APP_VERSION
VERSION_HEADER_CONTENT = "static const char CAISHUI_VERSION[] = \"$$VERSION\";"
VERSION_HEADER_CONTENT += "static const char CAISHUI_CHANNEL[] = \"$$CAISHUI_RELEASE_CHANNEL\";"
write_file($$OUT_PWD/caishui-version.h, VERSION_HEADER_CONTENT)
INCLUDEPATH += $$OUT_PWD
HEADERS += $$OUT_PWD/caishui-version.h

SOURCES += \
    ../pdf-parser/extractor.cpp \
    main.cpp \
    updateclient.cpp bridgeupdate.cpp desktopcrash.cpp \
    mainwindow.cpp \
    analysisparameters.cpp \
    analysisparameterswidget.cpp \
    businessanalysisadapter.cpp \
    businessanalysiscontroller.cpp \
    modulecatalog.cpp \
    smarttaxengine.cpp \
    historicaltaxcalculations.cpp \
    smarttaxworkspace.cpp \
    sourcehover.cpp \
    analysisworkspace.cpp \
    inlinepreviewwidget.cpp \
    analysisresultwidget.cpp \
    fileslotwidget.cpp \
    stepindicator.cpp

HEADERS += \
    individualcompanypanel.h \
    startupappearance.h \
    updateclient.h bridgeupdate.h bridgeverify.h desktopcrash.h \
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
    individualtaxpanel.h \
    retirementpensionpanel.h retirementregions.h retirementpensiondata.h pensiondatatransport.h \
    capitalassessmentpanel.h \
    vehicletradepanel.h \
    vehicletradetext.h \
    analysisworkspace.h \
    invoicenotice.h \
    financialimportfeedback.h \
    inlinepreviewwidget.h \
    analysisresultwidget.h \
    analysisreview.h \
    financialmetriccard.h \
    financialmetriclayout.h \
    reportmotion.h \
    fileslotwidget.h \
    stepindicator.h

RESOURCES += resources.qrc
win32: LIBS += -lwinhttp
include(smarttaxreports.pri)
include(payslip.pri)
include(library.pri)
include(reading.pri)
include(reportword.pri)
contains(CONFIG, account_client) {
    !win32: error(Account client requires Windows)
    isEmpty(CAISHUI_ACCOUNT_URL): error(CAISHUI_ACCOUNT_URL is required)
    DEFINES += CAISHUI_ACCOUNT_CLIENT
    contains(CONFIG, account_local_rehearsal): DEFINES += CAISHUI_ACCOUNT_LOCAL_REHEARSAL
    ACCOUNT_HEADER_CONTENT = "static const char CAISHUI_ACCOUNT_ORIGIN[] = \"$$CAISHUI_ACCOUNT_URL\";"
    write_file($$OUT_PWD/account-endpoint.h, ACCOUNT_HEADER_CONTENT)
    SOURCES += accountclient.cpp accounttransport.cpp accountstore.cpp accountwidget.cpp accountlogindialog.cpp accountsessionflow.cpp
    include(payslipaccount.pri)
    HEADERS += publiccontentrefresh.h winhttpconnections.h trialfingerprint.h accountclient.h accounttransport.h accountstore.h accountwidget.h accountlogindialog.h accountsessionflow.h accountpresentation.h workauthorization.h $$OUT_PWD/account-endpoint.h
    RESOURCES += account.qrc
    LIBS += -lwinhttp -lcrypt32 -lbcrypt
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
        historicalinvoicesource.cpp \
        historicalinvoicerenderer.cpp \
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
        historicalinvoicesource.h \
        historicalinvoicerenderer.h \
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
    DESKTOP_MANIFEST_RC = $$PWD/desktop-manifest.rc
    desktop_manifest.input = DESKTOP_MANIFEST_RC
    desktop_manifest.output = ${QMAKE_VAR_OBJECTS_DIR}/desktop-manifest.o
    desktop_manifest.depends = $$PWD/desktop.manifest
    desktop_manifest.commands = $$QMAKE_RC -I $$shell_quote($$PWD) -i ${QMAKE_FILE_IN} -o ${QMAKE_FILE_OUT} -O coff
    desktop_manifest.variable_out = OBJECTS
    QMAKE_EXTRA_COMPILERS += desktop_manifest
}

win32 {
    QMAKE_TARGET_PRODUCT = 税参谋2.0
    QMAKE_TARGET_DESCRIPTION = 财税分析与智能算税桌面应用
    QMAKE_TARGET_COMPANY = Caishui Analysis
    QMAKE_TARGET_COPYRIGHT = Copyright 2026
    RC_ICONS = assets/caishui.ico
    win32-g++: QMAKE_RC += --codepage=65001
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

# Issue 69: property-sale presentation dependency.
HEADERS += propertysalepanel.h
HEADERS += procurementpanel.h

HEADERS += reportcenterpage.h
HEADERS += integratedreportdocument.h integratedreportgenerator.h integratedreportpage.h
HEADERS += reportbatchimport.h reportbatchpanel.h reportchoicecombo.h reportinvoicebatch.h
RESOURCES += reportcenter.qrc

HEADERS += integratedreportblocks.h historicalreportblocks.h

# Issue118: private invoice batch processing resources.
HEADERS += invoicebatchcompletion.h invoicebatchtasks.h invoicebatchdialogs.h
RESOURCES += invoicebatch.qrc

# qmake's generated .rc rule tracks the text file, but windres also reads the referenced ICO.
win32-g++ {
    application_icon_resource.target = $(OBJECTS_DIR)/$${TARGET}_resource_res.o
    application_icon_resource.depends = $$PWD/assets/caishui.ico
    QMAKE_EXTRA_TARGETS += application_icon_resource
}

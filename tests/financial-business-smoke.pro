QT += core gui widgets printsupport

TEMPLATE = app
include(../app/legacy-ppt.pri)
TARGET = financial-business-smoke
CONFIG += console c++11
CONFIG -= app_bundle

INCLUDEPATH += ../app ..

SOURCES += \
    financial-business-smoke.cpp \
    ../app/businessworkbookreader.cpp \
    ../app/calamineprocessworkbookreader.cpp \
    ../app/pdfiumfinancialworkbookreader.cpp \
    ../app/financialworkbook.cpp \
    ../app/legacyfinancialanalysisengine.cpp \
    ../app/analysisreportcomposer.cpp \
    ../app/nativereportrenderer.cpp \
    ../app/historicalfinancialrenderer.cpp \
    ../app/historicalfinancialsource.cpp \
    ../app/historicalchartcompiler.cpp \
    ../app/nativepresentationwriter.cpp \
    ../analysishelpers.cpp \
    ../cwtjbase.cpp \
    ../cwtjms.cpp \
    ../cwtjzb.cpp \
    ../parsecwtj.cpp \
    ../swtjzb.cpp

HEADERS += \
    ../app/calamineprocessworkbookreader.h \
    ../app/businessworkbookreader.h \
    ../app/pdfiumfinancialworkbookreader.h \
    ../app/financialworkbook.h \
    ../app/legacyfinancialanalysisengine.h \
    ../app/analysisreportcomposer.h \
    ../app/nativereportrenderer.h \
    ../analysishelpers.h \
    ../cwtjbase.h \
    ../cwtjms.h \
    ../cwtjzb.h \
    ../parsecwtj.h \
    ../swtjzb.h

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

RESOURCES += ../app/historical-report-resources.qrc

SOURCES += ../app/historicalhtmlrenderer.cpp ../app/historicaltaxrenderer.cpp ../app/historicaltaxsource.cpp

include(../app/historicaltaxpresentation.pri)

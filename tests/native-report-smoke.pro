QT += core gui widgets printsupport

TEMPLATE = app
TARGET = native-report-smoke
CONFIG += console c++11
CONFIG -= app_bundle

INCLUDEPATH += ../app ..
include(../app/legacy-ppt.pri)

SOURCES += \
    native-report-smoke.cpp \
    ../app/nativereportrenderer.cpp \
    ../app/historicalfinancialrenderer.cpp \
    ../app/historicalfinancialsource.cpp \
    ../app/historicalchartcompiler.cpp \
    ../app/nativepresentationwriter.cpp \
    ../app/analysisreportcomposer.cpp \
    ../analysishelpers.cpp \
    ../cwtjbase.cpp \
    ../cwtjms.cpp \
    ../cwtjzb.cpp

HEADERS += \
    ../app/nativereportrenderer.h \
    ../app/analysisreportcomposer.h \
    ../cwtjbase.h

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

RESOURCES += ../app/historical-report-resources.qrc

SOURCES += ../app/historicalhtmlrenderer.cpp ../app/historicaltaxrenderer.cpp ../app/historicaltaxsource.cpp
SOURCES += ../swtjzb.cpp

include(../app/historicaltaxpresentation.pri)

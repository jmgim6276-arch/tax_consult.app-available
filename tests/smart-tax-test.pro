QT += core gui widgets testlib printsupport
TEMPLATE = app
TARGET = smart-tax-test
CONFIG += console c++11
CONFIG -= app_bundle
INCLUDEPATH += ../app
win32: LIBS += -lwinhttp
HEADERS += ../app/retirementpensionpanel.h ../app/retirementregions.h \
    ../app/retirementpensiondata.h ../app/pensiondatatransport.h
SOURCES += smart-tax-test.cpp \
    ../app/historicaltaxcalculations.cpp \
    ../app/smarttaxengine.cpp \
    ../app/smarttaxworkspace.cpp \
    ../app/sourcehover.cpp \
    ../app/mainwindow.cpp \
    ../app/modulecatalog.cpp \
    ../app/analysisparameters.cpp \
    ../app/analysisparameterswidget.cpp \
    ../app/analysisworkspace.cpp \
    ../app/fileslotwidget.cpp \
    ../app/stepindicator.cpp
HEADERS += ../app/smarttaxworkspace.h \
    ../app/mainwindow.h \
    ../app/analysisparameterswidget.h \
    ../app/analysisworkspace.h \
    ../app/fileslotwidget.h \
    ../app/stepindicator.h
RESOURCES += ../app/resources.qrc
include(../app/smarttaxreports.pri)
include(../app/library.pri)
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

include(../app/taxcalculators.pri)
# Keep the historical integration test target aligned with the current result UI.
SOURCES += ../app/analysisresultwidget.cpp
HEADERS += ../app/analysisresultwidget.h
include(../app/reading.pri)
include(../app/dialogs/dialogs.pri)

# MainWindow includes the report-center Word path in the combined product.
include(../app/reportword.pri)

SOURCES += ../app/inlinepreviewwidget.cpp
HEADERS += ../app/inlinepreviewwidget.h

# Issue 69: property-sale presentation dependency.
HEADERS += ../app/propertysalepanel.h

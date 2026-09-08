# Shared by the UI-only shell, full business build and Smart Tax tests.
INCLUDEPATH += $$PWD $$PWD/..
SOURCES += $$PWD/historicalequitysource.cpp \
    $$PWD/historicalclosuresource.cpp \
    $$PWD/historicalsmarttaxsupport.cpp \
    $$PWD/smarttaxreports.cpp \
    $$PWD/historicalhtmlrenderer.cpp \
    $$PWD/historicalchartcompiler.cpp \
    $$PWD/../cwtjbase.cpp \
    $$PWD/../analysishelpers.cpp
HEADERS += $$PWD/historicalequitysource.h \
    $$PWD/historicalclosuresource.h \
    $$PWD/historicalsmarttaxsupport.h \
    $$PWD/smarttaxreports.h \
    $$PWD/historicalhtmlrenderer.h \
    $$PWD/historicalchartcompiler.h
RESOURCES += $$PWD/historical-report-resources.qrc

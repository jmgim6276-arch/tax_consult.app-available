# Shared by the UI-only shell, full business build and Smart Tax tests.
INCLUDEPATH += $$PWD $$PWD/..
SOURCES += $$PWD/monthlypayroll.cpp $$PWD/monthlypayrolladapter.cpp
HEADERS += $$PWD/monthlypayroll.h $$PWD/monthlypayrolladapter.h
SOURCES += $$PWD/historicalequitysource.cpp \
    $$PWD/smarttaxtabulario.cpp \
    $$PWD/financialworkbook.cpp \
    $$PWD/calamineprocessworkbookreader.cpp \
    $$PWD/historicalsmarttaxdialogs.cpp \
    $$PWD/historicalsmarttaxflows.cpp \
    $$PWD/historicalsmarttaxworkers.cpp \
    $$PWD/historicalsmarttaxpayroll.cpp \
    $$PWD/smarttaxrestoration.cpp \
    $$PWD/historicalclosuresource.cpp \
    $$PWD/historicalsmarttaxsupport.cpp \
    $$PWD/smarttaxreports.cpp \
    $$PWD/historicalhtmlrenderer.cpp \
    $$PWD/historicalchartcompiler.cpp \
    $$PWD/../cwtjbase.cpp \
    $$PWD/../analysishelpers.cpp
HEADERS += $$PWD/historicalequitysource.h \
    $$PWD/smarttaxtabulario.h \
    $$PWD/historicalsmarttaxdialogs.h \
    $$PWD/historicalsmarttaxflows.h \
    $$PWD/historicalsmarttaxworkers.h \
    $$PWD/historicalsmarttaxpayroll.h \
    $$PWD/smarttaxrestoration.h \
    $$PWD/historicalclosuresource.h \
    $$PWD/historicalsmarttaxsupport.h \
    $$PWD/smarttaxreports.h \
    $$PWD/historicalhtmlrenderer.h \
    $$PWD/historicalchartcompiler.h
RESOURCES += $$PWD/historical-report-resources.qrc
RESOURCES += $$PWD/smarttaxrestoration.qrc

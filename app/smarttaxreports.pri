# Shared by the UI-only shell, full business build and Smart Tax tests.
QT += svg
HEADERS += $$PWD/vehiclerentalpanel.h
INCLUDEPATH += $$PWD $$PWD/..
SOURCES += $$PWD/monthlypayroll.cpp $$PWD/monthlypayrolladapter.cpp
HEADERS += $$PWD/monthlypayroll.h $$PWD/monthlypayrolladapter.h
SOURCES += $$PWD/monthlyemployeepayroll.cpp $$PWD/monthlyemployeeio.cpp $$PWD/monthlypayrollpanel.cpp
HEADERS += $$PWD/monthlyemployeepayroll.h $$PWD/monthlyemployeeio.h $$PWD/monthlypayrollpanel.h
SOURCES += $$PWD/socialcontribution.cpp
HEADERS += $$PWD/socialcontribution.h
SOURCES += $$PWD/deductionitems.cpp
HEADERS += $$PWD/deductionitems.h
SOURCES += $$PWD/batchplanningtable.cpp $$PWD/batchplanningworkbook.cpp
HEADERS += $$PWD/batchplanningtable.h $$PWD/batchplanningworkbook.h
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

SOURCES += $$PWD/capitalreductionpanel.cpp
HEADERS += $$PWD/capitalreductionpanel.h
RESOURCES += $$PWD/historical-report-resources.qrc
RESOURCES += $$PWD/smarttaxrestoration.qrc

win32-g++:contains(CONFIG, business_engine) {
    HISTORICAL_CLOSURE_SOURCE = $$PWD/historicalclosuresource.cpp
    SOURCES -= $$HISTORICAL_CLOSURE_SOURCE
    historical_closure_compiler.commands = $$QMAKE_CXX -c $(CXXFLAGS) -fno-float-store $(INCPATH) ${QMAKE_FILE_IN} -o ${QMAKE_FILE_OUT}
    historical_closure_compiler.dependency_type = TYPE_C
    historical_closure_compiler.output = ${QMAKE_VAR_OBJECTS_DIR}${QMAKE_FILE_BASE}$${first(QMAKE_EXT_OBJ)}
    historical_closure_compiler.input = HISTORICAL_CLOSURE_SOURCE
    historical_closure_compiler.variable_out = OBJECTS
    QMAKE_EXTRA_COMPILERS += historical_closure_compiler
}

include(analysis-review-integration.pro)
QT += testlib
CONFIG += business_engine
DEFINES += CAISHUI_BUSINESS_ENGINE
TARGET = integrated-report-test
SOURCES -= analysis-review-integration.cpp
SOURCES += integrated-report-test.cpp ../app/smarttaxengine.cpp ../app/historicaltaxcalculations.cpp ../app/closurebalanceimport.cpp
include(../app/smarttaxreports.pri)
include(../app/taxcalculators.pri)
include(../app/reportword.pri)
RESOURCES += ../app/reportcenter.qrc
# Included historical projects use both relative and absolute paths.
RESOLVED_SOURCES =
for(source, SOURCES): RESOLVED_SOURCES += $$absolute_path($$source, $$PWD)
SOURCES = $$unique(RESOLVED_SOURCES)
RESOLVED_RESOURCES =
for(resource, RESOURCES): RESOLVED_RESOURCES += $$absolute_path($$resource, $$PWD)
RESOURCES = $$unique(RESOLVED_RESOURCES)
contains(CONFIG, integrated_oracle) {
    DEFINES += INTEGRATED_REPORT_ORACLE
    TARGET = integrated-report-oracle
    SOURCES -= $$absolute_path(../cwtjbase.cpp, $$PWD) $$absolute_path(../cwtjms.cpp, $$PWD)
    SOURCES -= $$absolute_path(../cwtjzb.cpp, $$PWD) $$absolute_path(../swtjzb.cpp, $$PWD)
    SOURCES -= $$absolute_path(../app/historicalfinancialsource.cpp, $$PWD) $$absolute_path(../app/historicaltaxsource.cpp, $$PWD)
    SOURCES -= $$absolute_path(../app/historicalchartcompiler.cpp, $$PWD)
    SOURCES += $$OUT_PWD/oracle-src/oracle-cwtjbase.cpp $$OUT_PWD/oracle-src/oracle-cwtjms.cpp
    SOURCES += $$OUT_PWD/oracle-src/oracle-cwtjzb.cpp $$OUT_PWD/oracle-src/oracle-swtjzb.cpp
    SOURCES += $$OUT_PWD/oracle-src/oracle-historicalfinancialsource.cpp $$OUT_PWD/oracle-src/oracle-historicaltaxsource.cpp
    SOURCES += $$OUT_PWD/oracle-src/oracle-historicalchartcompiler.cpp
}

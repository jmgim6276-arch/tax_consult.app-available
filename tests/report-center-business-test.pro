CONFIG += business_engine
include(../app/caishui-ui-shell.pro)
QT += testlib
CONFIG += console
TARGET = report-center-business-test
RC_ICONS = $$absolute_path(../app/assets/caishui.ico, $$PWD)
# App-local paths stay app-local when this verification entry replaces main.
RESOLVED_SOURCES =
for(source, SOURCES): RESOLVED_SOURCES += $$absolute_path($$source, $$PWD/../app)
SOURCES = $$unique(RESOLVED_SOURCES)
SOURCES -= $$absolute_path(../app/main.cpp, $$PWD)
SOURCES += $$PWD/report-center-test.cpp
RESOLVED_HEADERS =
for(header, HEADERS): RESOLVED_HEADERS += $$absolute_path($$header, $$PWD/../app)
HEADERS = $$unique(RESOLVED_HEADERS)
RESOLVED_RESOURCES =
for(resource, RESOURCES): RESOLVED_RESOURCES += $$absolute_path($$resource, $$PWD/../app)
RESOURCES = $$unique(RESOLVED_RESOURCES)

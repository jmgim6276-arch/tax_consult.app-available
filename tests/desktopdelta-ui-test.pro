QT += core gui widgets
TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
TARGET = desktopdelta-ui-test
INCLUDEPATH += ../app $$OUT_PWD
# In an integrated checkout the lifecycle header is already in ../app.
!isEmpty(SYY_LIFECYCLE_INCLUDE): INCLUDEPATH += $$SYY_LIFECYCLE_INCLUDE
versionHeader = "static const char CAISHUI_CHANNEL[] = \"test\";"
write_file($$OUT_PWD/caishui-version.h, versionHeader)
SOURCES += desktopdelta-ui-test.cpp ../app/updateclient.cpp
HEADERS += ../app/updateclient.h
win32: LIBS += -lwinhttp -lversion
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

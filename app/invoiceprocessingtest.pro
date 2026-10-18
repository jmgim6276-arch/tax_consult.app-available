# Private real-main-window test target; no test entry is added to the product.
CONFIG += business_engine console
include(caishui-ui-shell.pro)
QT += testlib
TARGET = invoice-processing-main-test
SOURCES -= main.cpp
SOURCES += ../tests/invoice-processing-main-test.cpp
INCLUDEPATH += $$PWD

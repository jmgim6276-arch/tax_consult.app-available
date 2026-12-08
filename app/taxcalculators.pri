# Qt Core only. No Widgets, account, parser, Python or network dependencies.
QT += core
SOURCES += $$PWD/taxcalculators.cpp
HEADERS += $$PWD/taxcalculators.h $$PWD/taxsearchgrid.h
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

QT += gui-private
SOURCES += $$PWD/reportwordwriter.cpp $$PWD/integratedwordrenderer.cpp
HEADERS += $$PWD/reportwordwriter.h $$PWD/integratedwordrenderer.h
win32: LIBS += -lversion

QT += gui-private
SOURCES += $$PWD/reportwordwriter.cpp $$PWD/integratedwordrenderer.cpp
HEADERS += $$PWD/reportwordwriter.h $$PWD/integratedwordrenderer.h $$PWD/wordrenderjob.h
win32: LIBS += -lversion

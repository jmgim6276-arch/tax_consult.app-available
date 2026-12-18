QT += gui-private
SOURCES += $$PWD/reportwordwriter.cpp $$PWD/integratedwordrenderer.cpp
HEADERS += $$PWD/reportwordwriter.h $$PWD/integratedwordrenderer.h $$PWD/wordrenderjob.h $$PWD/reportappendixlayout.h
win32: LIBS += -lversion -ladvapi32
HEADERS += $$PWD/reportwordarchive.h
LIBS += -lz
HEADERS += $$PWD/wordexportdiagnostics.h $$PWD/wordexporthandoff.h $$PWD/wordrendersource.h
HEADERS += $$PWD/wordexportworkspace.h $$PWD/wordexportlease.h $$PWD/wordexportwindowspath.h $$PWD/wordrenderlocation.h
HEADERS += $$PWD/wordexportopenpath.h $$PWD/wordpackagepublish.h $$PWD/wordpublishrecovery.h
HEADERS += $$PWD/wordbinaryimages.h
win32: HEADERS += $$PWD/wordworkerprocess.h $$PWD/wordcdpsession.h

HEADERS += $$PWD/wordpackagestaging.h

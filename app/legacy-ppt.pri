INCLUDEPATH += $$PWD/legacy-ppt
HEADERS += $$PWD/assetdetailpagination.h
RESOURCES += $$PWD/legacy-ppt.qrc
SOURCES += $$PWD/legacypresentationrenderer.cpp \
    $$PWD/legacy-ppt/legacypptruntime.cpp \
    $$PWD/legacy-ppt/cwtjdccwppt.cpp \
    $$PWD/legacy-ppt/cwtjdcswppt.cpp \
    $$PWD/legacy-ppt/cwtjbaseppt.cpp
HEADERS += $$PWD/legacypresentationrenderer.h \
    $$PWD/legacy-ppt/legacypptruntime.h \
    $$PWD/legacy-ppt/cwtjdccwppt.h \
    $$PWD/legacy-ppt/cwtjdcswppt.h \
    $$PWD/legacy-ppt/cwtjbaseppt.h

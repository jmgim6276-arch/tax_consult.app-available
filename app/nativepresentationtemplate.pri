# Qt 5.9's bundled ZIP backend is confined to this implementation. No Python,
# Office process or extra compression DLL is used by the template writer.
QT += xml gui-private
HEADERS += $$PWD/nativepresentationtemplate.h
SOURCES += $$PWD/nativepresentationtemplate.cpp
SOURCES += $$PWD/nativepresentationwriter_template.cpp
INCLUDEPATH += $$PWD/..

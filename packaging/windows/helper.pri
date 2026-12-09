win32 {
    RC_FILE = $$PWD/$${TARGET}.rc
    RC_INCLUDEPATH += $$PWD
}
win32-g++ {
    # MinGW binutils 2.25 emits relocations with -pie but needs the console CRT entry specified.
    QMAKE_LFLAGS += -pie -Wl,--dynamicbase,--nxcompat
    contains(QT_ARCH, x86_64): QMAKE_LFLAGS += -Wl,-e,mainCRTStartup
    else: QMAKE_LFLAGS += -Wl,-e,_mainCRTStartup
}
win32-msvc*: QMAKE_LFLAGS += /DYNAMICBASE /NXCOMPAT

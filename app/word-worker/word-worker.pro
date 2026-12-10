TEMPLATE = app
CONFIG += console c++14 release
CONFIG -= app_bundle debug
QT += core gui-private
TARGET = word-export-worker
include(../product-version.pri)
VERSION = $$CAISHUI_RELEASE_VERSION
QMAKE_TARGET_COMPANY = 税参谋
QMAKE_TARGET_PRODUCT = 税参谋2.0
QMAKE_TARGET_DESCRIPTION = 税参谋 Word 报告导出
RC_CODEPAGE = 65001
DEFINES += SYY_WORD_X64 _WIN32_WINNT=0x0601
win32: QMAKE_MANIFEST = $$PWD/../../packaging/windows/helper.manifest
win32-g++ {
    # qmake writes UTF-8 RC text; windres otherwise uses the Windows locale.
    QMAKE_RC += --codepage=65001
    # MinGW's PIE link supplies real base relocations. Keep the console CRT entry point.
    QMAKE_LFLAGS += -pie -Wl,-e,mainCRTStartup,--dynamicbase,--high-entropy-va,--nxcompat,--no-insert-timestamp
}
INCLUDEPATH += $$PWD/..
SOURCES += $$PWD/main.cpp
RESOURCES += $$PWD/word-worker.qrc
include(../reportword.pri)

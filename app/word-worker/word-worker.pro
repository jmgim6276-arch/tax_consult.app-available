TEMPLATE = app
CONFIG += console c++14 release
CONFIG -= app_bundle debug
QT += core gui-private
TARGET = word-export-worker
VERSION = 2.0.0.1211
QMAKE_TARGET_COMPANY = 税参谋
QMAKE_TARGET_PRODUCT = 税参谋2.0
QMAKE_TARGET_DESCRIPTION = 税参谋 Word 报告导出
RC_CODEPAGE = 65001
DEFINES += SYY_WORD_X64 _WIN32_WINNT=0x0601
win32-g++: QMAKE_LFLAGS += -Wl,--no-insert-timestamp
INCLUDEPATH += $$PWD/..
SOURCES += $$PWD/main.cpp
RESOURCES += $$PWD/word-worker.qrc
include(../reportword.pri)

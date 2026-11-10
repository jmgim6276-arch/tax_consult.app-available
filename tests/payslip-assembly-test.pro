QT += testlib
CONFIG += console account_client account_verification account_local_rehearsal
CAISHUI_ACCOUNT_URL = http://127.0.0.1:1
APP_DIR = $$clean_path($$PWD/../app)
VPATH += $$APP_DIR
INCLUDEPATH += $$APP_DIR
include($$APP_DIR/caishui-ui-shell.pro)
SOURCES -= $${APP_DIR}/../tests/desktop-account-test.cpp
SOURCES -= $$clean_path($${APP_DIR}/../tests/desktop-account-test.cpp)
SOURCES += $$PWD/payslip-assembly-test.cpp
TARGET = payslip-assembly-test
RC_ICONS = $${APP_DIR}/assets/caishui.ico

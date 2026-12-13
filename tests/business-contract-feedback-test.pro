QT += core gui widgets gui-private testlib
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = business-contract-feedback-test
INCLUDEPATH += ../app
SOURCES += business-contract-feedback-test.cpp \
           ../app/dialogs/businesscontractdialog.cpp ../app/contracttemplate.cpp
RESOURCES += ../app/contracttemplates.qrc
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }

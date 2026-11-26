isEmpty(CONTRACT_TEMPLATE_INCLUDED) {
    CONTRACT_TEMPLATE_INCLUDED = 1
    QT += gui-private
    SOURCES += $$PWD/contracttemplate.cpp $$PWD/dialogs/contracttemplatedialog.cpp $$PWD/dialogs/businesscontractdialog.cpp
    HEADERS += $$PWD/contracttemplate.h $$PWD/dialogs/contracttemplatedialog.h $$PWD/dialogs/businesscontractdialog.h
    RESOURCES += $$PWD/contracttemplates.qrc
}

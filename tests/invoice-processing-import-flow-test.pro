include(invoice-processing-adapter-test.pro)
include(analysis-workspace-state-test.pro)
TARGET = invoice-processing-import-flow-test
SOURCES -= invoice-processing-adapter-test.cpp analysis-workspace-state-test.cpp
SOURCES += invoice-processing-import-flow-test.cpp
SOURCES = $$unique(SOURCES)
HEADERS = $$unique(HEADERS)
RESOURCES = $$unique(RESOURCES)

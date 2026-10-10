include(financial-review-visual-test.pro)
include(secondary-data-smoke.pro)
TARGET = financial-controller-flow-test
SOURCES -= financial-review-visual-test.cpp secondary-data-smoke.cpp
SOURCES += financial-controller-flow-test.cpp ../app/businessanalysiscontroller.cpp
HEADERS += ../app/businessanalysiscontroller.h
normalizedSources =
for(sourceFile, SOURCES): normalizedSources += $$absolute_path($$sourceFile, $$PWD)
SOURCES = $$unique(normalizedSources)
normalizedHeaders =
for(headerFile, HEADERS): normalizedHeaders += $$absolute_path($$headerFile, $$PWD)
HEADERS = $$unique(normalizedHeaders)
normalizedResources =
for(resourceFile, RESOURCES): normalizedResources += $$absolute_path($$resourceFile, $$PWD)
RESOURCES = $$unique(normalizedResources)

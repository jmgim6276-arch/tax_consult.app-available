include(reading-view-test.pro)
TARGET = financial-visual-test
SOURCES -= reading-view-test.cpp
SOURCES += financial-visual-test.cpp \
    ../app/mainwindow.cpp ../app/modulecatalog.cpp \
    ../app/smarttaxengine.cpp ../app/historicaltaxcalculations.cpp ../app/smarttaxworkspace.cpp
HEADERS += ../app/mainwindow.h ../app/smarttaxworkspace.h ../app/smarttaxengine.h
include(../app/smarttaxreports.pri)
include(../app/library.pri)

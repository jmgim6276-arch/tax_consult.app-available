# Differential diagnosis only: export the fixed 11d workspace source to the
# ignored build path first. All other application sources equal the 11d base.
include(smart-tax-test.pro)
TARGET = tax-burden-baseline-test
SOURCES -= ../app/smarttaxworkspace.cpp
SOURCES += ../build/tax-burden-baseline/baseline-smarttaxworkspace.cpp

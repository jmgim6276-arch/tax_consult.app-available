include(analysis-review-integration.pro)
TARGET = financial-content-audit
AUDIT_GENERATED = $$(FINANCIAL_CONTENT_AUDIT_GENERATED)
isEmpty(AUDIT_GENERATED): error(Set FINANCIAL_CONTENT_AUDIT_GENERATED to the prepared private directory)
INCLUDEPATH += $$AUDIT_GENERATED
SOURCES -= analysis-review-integration.cpp ../cwtjbase.cpp ../cwtjms.cpp ../cwtjzb.cpp ../app/historicalfinancialsource.cpp
SOURCES += financial-content-audit.cpp \
    $$AUDIT_GENERATED/controlled-cwtjbase.cpp \
    $$AUDIT_GENERATED/controlled-cwtjms.cpp \
    $$AUDIT_GENERATED/controlled-cwtjzb.cpp \
    $$AUDIT_GENERATED/controlled-native.cpp \
    $$AUDIT_GENERATED/controlled-archived.cpp
HEADERS += $$AUDIT_GENERATED/cwtjdccw.h

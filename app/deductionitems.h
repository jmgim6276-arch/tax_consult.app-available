#pragma once
#include <QJsonObject>
#include <QList>
#include <QString>

struct DeductionRules {
    int year = 0;
    int version = 0;
    QString sourceFingerprint;
    QJsonObject parameters;
    QJsonObject sourceByItem;
    QList<int> rentTiers;
    bool IsValid() const;
};

struct DeductionResult {
    bool ok = false;
    QString error;
    qint64 monthlySpecialCents = 0;
    qint64 monthlyOtherCents = 0;
    qint64 annualCertificateCents = 0;
    qint64 annualMedicalCents = 0;
    qint64 previewMonthlyCents = 0;
    QJsonObject display;
    qint64 AnnualCents(int months) const;
    qint64 WithholdingCents(int months) const;
};

struct DeductionSnapshot {
    bool confirmed = false;
    bool eligibilityReviewed = false;
    DeductionRules rules;
    QJsonObject state;
    DeductionResult result;
};

class DeductionItems {
public:
    static QString DataPath();
    static DeductionRules Load(QString* error = nullptr);
    static QJsonObject DefaultState();
    static DeductionResult Calculate(const DeductionRules& rules, const QJsonObject& state);
    static bool IsCurrent(const DeductionSnapshot& snapshot, QString* error = nullptr);
};

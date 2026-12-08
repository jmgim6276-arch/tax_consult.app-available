#include "analysishelpers.h"
#include "trialfingerprint.h"
#include <QCoreApplication>
#include <QDate>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <cstdio>

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    QByteArray table(8 + 24 + 2, 0);
    table[1] = 2; table[2] = 6; table[4] = 26;
    table[8] = 1; table[9] = 24;
    const QByteArray uuid = QByteArray::fromHex("33221100554477668899aabbccddeeff");
    table.replace(16, 16, uuid);
    const auto expected = QCryptographicHash::hash("scm-trial-fp-v1|00112233-4455-6677-8899-aabbccddeeff", QCryptographicHash::Sha256).toHex();
    if (TrialFingerprint::fromTable(table) != expected) return 1;
    for (int n = 0; n < table.size(); ++n)
        if (!TrialFingerprint::fromTable(table.left(n)).isEmpty()) return 2;
    for (const QByteArray& invalid : {QByteArray(16, 0), QByteArray(16, char(0xff)),
               QByteArray::fromHex("00020003000400050006000700080009")}) {
        table.replace(16, 16, invalid);
        if (!TrialFingerprint::fromTable(table).isEmpty()) return 3;
    }
    QTemporaryDir temporary;
    if (!temporary.isValid()) return 4;
    qputenv("LOCALAPPDATA", temporary.path().toLocal8Bit());
    const QDir dir(temporary.path()+QStringLiteral("/税参谋2.0/日志/分析引擎"));
    if (!dir.mkpath(".")) return 5;
    auto seed = [&dir](const QString& name, int bytes) {
        QFile file(dir.filePath(name));
        return file.open(QIODevice::WriteOnly) && file.resize(bytes);
    };
    const QDate today = QDate::currentDate();
    const QString expired = today.addDays(-14).toString("yyyyMMdd")+"_analysis.log";
    const QString yesterday = today.addDays(-1).toString("yyyyMMdd")+"_analysis.log";
    const QString name = today.toString("yyyyMMdd")+"_analysis.log";
    if (!seed(expired,1) || !seed(yesterday,20*1024*1024) || !seed("customer.txt",1)) return 6;
    LegacyAnalysisHelpers::WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingOpening);
    if (dir.exists(expired) || dir.exists(yesterday) || !dir.exists("customer.txt")) return 7;
    QFile file(dir.filePath(name));
    if (!file.open(QIODevice::ReadOnly)) return 8;
    const auto record = file.readAll();
    if (!record.endsWith(" import balance_missing_opening\n") || record.count('\n') != 1) return 9;
    std::puts("passed SMBIOS canonical digest, truncation and OEM sentinels; analyst log expiry, quota, fixed codes and unrelated file retention");
    return 0;
}

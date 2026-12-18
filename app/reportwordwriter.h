#ifndef REPORTWORDWRITER_H
#define REPORTWORDWRITER_H
#include <QByteArray>
#include <QJsonObject>
#include <QString>
#include "wordexportdiagnostics.h"
class QIODevice;
class WordBinaryImages;

// Sent over the worker's private control pipe after the verified ZIP is committed.
struct WordPackageProof {
    qint64 bytes = 0;
    QByteArray sha256;
};

// Receives a frozen, ordered presentation snapshot, never business inputs.
// No Office process, spreadsheet calculation or network is used by this writer.
class ReportWordWriter {
public:
    static bool WriteFile(const QJsonObject& snapshot, const QString& path, QString& error);
    static bool WriteFile(const QJsonObject& snapshot, const QString& path, QString& error, WordPackageProof* proof, WordBinaryImages* images=nullptr,
                          WordExportDiagnostics::Error* failure=nullptr);
    static bool Build(const QJsonObject& snapshot, QByteArray& package, QString& error);
private:
    friend class ReportWordTest;
    static bool SaveVerifiedPackage(QIODevice& package, qint64 expectedBytes, const QString& path, QString& error);
};
#endif

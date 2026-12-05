#ifndef REPORTWORDWRITER_H
#define REPORTWORDWRITER_H
#include <QByteArray>
#include <QJsonObject>
#include <QString>
class QIODevice;

// Receives a frozen, ordered presentation snapshot, never business inputs.
// No Office process, spreadsheet calculation or network is used by this writer.
class ReportWordWriter {
public:
    static bool WriteFile(const QJsonObject& snapshot, const QString& path, QString& error);
    static bool Build(const QJsonObject& snapshot, QByteArray& package, QString& error);
private:
    friend class ReportWordTest;
    static bool SaveVerifiedPackage(QIODevice& package, qint64 expectedBytes, const QString& path, QString& error);
};
#endif

#ifndef REPORTINVOICEDETAILS_H
#define REPORTINVOICEDETAILS_H

#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTemporaryFile>
#include <functional>
#include <memory>
#include <vector>

// One draft can be copied between the builder, user confirmation and the
// publishing thread. Its private directory must last until the last copy dies.
struct ReportInvoiceFile {
    QString name, path;
    QByteArray sha;
    qint64 rows = 0;
};

// Stage the entire set beside the report, verify each copy and never overwrite.
// Keep temporary files auto-removing until the report's own commit succeeds.
class ReportInvoiceOutput {
    std::vector<std::unique_ptr<QTemporaryFile>> files;
    bool prepared = false;
public:
    bool prepare(const QList<ReportInvoiceFile>& details, const QString& report,
                 const std::function<bool()>& active) {
        if (prepared) return active();
        const QDir root = QFileInfo(report).absoluteDir();
        for (const auto& detail : details) {
            if (!QRegularExpression(QStringLiteral("^发票明细_[0-9a-f]{16}_[1-9][0-9]*\\.xlsx$")).match(detail.name).hasMatch()
                || detail.rows <= 0 || detail.sha.size()!=64 || !active()) return false;
            const auto dest = root.filePath(detail.name);
            const QFileInfo target(dest);
            QFile input(detail.path);
            if (target.exists() || target.isSymLink() || QFileInfo(input).isSymLink()
                || !input.open(QIODevice::ReadOnly) || input.size() <= 0) return false;
            std::unique_ptr<QTemporaryFile> temp(new QTemporaryFile(root.filePath(".invoice-XXXXXX")));
            if (!temp->open()) return false;
            QCryptographicHash hash(QCryptographicHash::Sha256);
            while (!input.atEnd()) {
                const auto block = input.read(256*1024);
                if (block.isEmpty() || !active() || temp->write(block)!=block.size()) return false;
                hash.addData(block);
            }
            if (!temp->flush() || temp->size()!=input.size() || input.error()!=QFile::NoError
                || hash.result().toHex()!=detail.sha || !temp->seek(0)) return false;
            hash.reset();
            if (!hash.addData(temp.get()) || hash.result().toHex()!=detail.sha) return false;
            temp->close();
            files.push_back(std::move(temp));
        }
        for (int i=0;i<details.size();++i) {
            if (!active() || !files[i]->rename(root.filePath(details.at(i).name))) return false;
        }
        prepared = true;
        return active();
    }
    void retain() {
        for (auto& file : files) file->setAutoRemove(false);
    }
};
#endif

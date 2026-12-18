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
// Retain a handle to every detail until the report has committed. On Windows,
// deletion by path after a failed commit could remove a customer's replacement.
class ReportInvoiceOutput {
#ifdef Q_OS_WIN
    bool remember(const QDir& job,const QDir& parent,const QList<ReportInvoiceFile>& details) const;
    struct Detail : QFile {
        QString tempName,identity; // QFile::open(fd) detaches the original path
        bool keep=false,deletePending=false;
        explicit Detail(const QDir& root);
        bool start(const std::function<bool()>& active);
        bool publish(const QString& destination,const QByteArray& sha,const std::function<bool()>& active);
        void retain(){keep=true;}
        ~Detail() override;
    };
#else
    struct Detail : QTemporaryFile {
        explicit Detail(const QDir& root):QTemporaryFile(root.filePath(".invoice-XXXXXX")){}
        bool start(const std::function<bool()>& active){return active()&&open();}
        bool publish(const QString& destination,const QByteArray& sha,const std::function<bool()>& active){
            QCryptographicHash hash(QCryptographicHash::Sha256);
            if(!seek(0)||!hash.addData(this)||hash.result().toHex()!=sha)return false;
            close();
            return active()&&rename(destination);
        }
        void retain(){setAutoRemove(false);}
    };
#endif
    std::vector<std::unique_ptr<Detail>> files;
    bool prepared = false;
public:
    bool prepare(const QList<ReportInvoiceFile>& details, const QString& report,
                 const std::function<bool()>& active, const QDir* job=nullptr) {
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
            std::unique_ptr<Detail> temp(new Detail(root));
            if (!temp->start(active)) return false;
            QCryptographicHash hash(QCryptographicHash::Sha256);
            while (!input.atEnd()) {
                const auto block = input.read(256*1024);
                if (block.isEmpty() || !active() || temp->write(block)!=block.size()) return false;
                hash.addData(block);
            }
            if (!temp->flush() || temp->size()!=input.size() || input.error()!=QFile::NoError
                || hash.result().toHex()!=detail.sha) return false;
            files.push_back(std::move(temp));
        }
#ifdef Q_OS_WIN
        if(job&&!details.isEmpty()&&!remember(*job,root,details))return false;
#else
        Q_UNUSED(job)
#endif
        for (int i=0;i<details.size();++i) {
            const auto& detail=details.at(i);
            if (!active() || !files[i]->publish(root.filePath(detail.name),detail.sha,active)) return false;
        }
        prepared = true;
        return active();
    }
    void retain() {
        for (auto& file : files) file->retain();
    }
};
#endif

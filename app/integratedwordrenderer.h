#ifndef INTEGRATEDWORDRENDERER_H
#define INTEGRATEDWORDRENDERER_H
#include <QByteArray>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QStringList>
#include <functional>
#include "wordexportdiagnostics.h"

class ReportInvoiceOutput;
class IntegratedWordRenderer {
    friend class WordExportWorkerTest;
    static bool FindBrowser(const QStringList& candidates, QString& path, QJsonObject& identity, QString& error);
public:
    // Discovery is explicit: Word needs a supported installed Microsoft Edge.
    // HTML never calls this path. The run owns a new profile and process tree.
    static bool Browser(QString& path, QJsonObject& identity, QString& error);
    // The isolated worker consumes only a frozen presentation snapshot.
    static bool IsWorker(int argc,char** argv);
    static int RunWorker();
    static int ReplyWorker(const QByteArray& request);
#ifdef SYY_WORD_X64
    static void CloseSession();
#endif
    static void QueueRecovery();
    using PrepareDetails=std::function<bool(ReportInvoiceOutput&,const QDir*)>;
    static bool Publish(const QString& html,const QJsonArray* appendix,const QString& destination,
                        const std::function<bool()>& active,const std::function<bool()>& mayCommit,
                        const PrepareDetails& prepareDetails={});
    static bool Build(const QString& html, QByteArray& package, QString& error,
                      const std::function<bool()>& active, QJsonObject* evidence=nullptr,
                      QJsonObject* collectedSnapshot=nullptr,const QJsonArray* nativeAppendix=nullptr);
};
#endif

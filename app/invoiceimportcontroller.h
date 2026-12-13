#ifndef INVOICEIMPORTCONTROLLER_H
#define INVOICEIMPORTCONTROLLER_H

#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>

struct InvoiceRecord
{
    QString invoiceCode;
    QString invoiceNumber;
    QString digitalNumber;
    QString sellerTaxId;
    QString sellerName;
    QString buyerTaxId;
    QString buyerName;
    QString issueDate;
    QString taxClassCode;
    QString businessType;
    QString productName;
    QString specification;
    QString unit;
    double quantity;
    double unitPrice;
    QString rawQuantity;
    QString rawUnitPrice;
    QString rawTaxRate;
    double amount;
    double taxRate;
    double taxAmount;
    double totalAmount;
    QString source;
    QString invoiceType;
    QString status;
    QString positive;
    QString riskLevel;
    QString issuer;
    QString remarks;

    InvoiceRecord();
    QString Identity() const;
    QByteArray DetailKey() const;
};

struct InvoiceDirectionSummary
{
    int rowCount;
    int invoiceCount;
    int negativeCount;
    int voidCount;
    int riskCount;
    int exceptionRowCount;
    double amount;
    double taxAmount;
    double totalAmount;
    QMap<QString, double> counterparties;
    QMap<QString, double> products;

    InvoiceDirectionSummary();
};

struct InvoiceAnalysisResult
{
    QString companyName;
    QString contextSummary;
    QVector<InvoiceRecord> purchaseRecords;
    QVector<InvoiceRecord> salesRecords;
    InvoiceDirectionSummary purchase;
    InvoiceDirectionSummary sales;
    QStringList findings;
    QStringList recommendations;
    QString invoiceWarning;
};

class InvoiceImportController
{
public:
    static QString SubjectProblem(const QVector<InvoiceRecord>& purchases,
                                  const QVector<InvoiceRecord>& sales);
    bool ImportFile(const QString& path, QVector<InvoiceRecord>& records, QString& errorMessage) const;
    // Value parameters preserve callers that pass result's own record vectors.
    // Import/combination policy belongs to the caller; this applies the same
    // identity checks, summaries and findings as the existing file entry.
    bool AnalyzeRecords(QVector<InvoiceRecord> purchaseRecords,
                        QVector<InvoiceRecord> salesRecords,
                        const QString& contextSummary,
                        InvoiceAnalysisResult& result,
                        QString& errorMessage) const;
    bool ImportAndAnalyze(const QString& purchasePath,
                          const QString& salesPath,
                          const QString& contextSummary,
                          InvoiceAnalysisResult& result,
                          QString& errorMessage) const;
};

#endif // INVOICEIMPORTCONTROLLER_H

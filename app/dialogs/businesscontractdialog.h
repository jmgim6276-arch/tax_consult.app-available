#pragma once
#include "../contracttemplate.h"
#include <QDialog>
#include <QJsonObject>
#include <QVariantMap>
#include <functional>

class QComboBox;
class QCheckBox;
class QFormLayout;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QScrollArea;
class BusinessContractDialog : public QDialog
{
public:
    static QString TemplatePath(const QString& kind, const QString& library);
    BusinessContractDialog(const QString& kind, const QString& library, const QVariantMap& result,
                           QWidget* scope, const std::function<bool()>& current);
    bool WriteDocument(const QString& destination, QString& error);
    static QString UpperMoney(double amount);
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
    bool event(QEvent* event) override;
private:
    struct Party {
        QString prefix, type, selected, accountId;
        QGroupBox* box = nullptr;
        QCheckBox* otherId = nullptr;
        QComboBox *profiles = nullptr, *accounts = nullptr;
        QMap<QString,QLineEdit*> fields;
    };
    QString clientId() const;
    void loadParties(Party* only=nullptr);
    void refreshChoices();
    void loadParty(Party& party, bool overwrite);
    void loadAccounts(Party& party);
    void readAccount(Party& party, bool overwrite);
    void confirmProfiles();
    void buildParty(Party& party, const QString& role, bool person, const QStringList& keys);
    void buildTerms(QFormLayout* layout);
    void updateTerms();
    void locate(QWidget* field) const;
    bool checkIdentifiers(QString& error) const;
    bool blankDocument(QByteArray& bytes, QString& error) const;
    void saveBlank();
    void offerOpen(const QString& path);
    QMap<QString,QString> values(QString& error) const;
    QString m_kind, m_schemaKey, m_library;
    QVariantMap m_result;
    QWidget* m_scope;
    std::function<bool()> m_current;
    ContractTemplate m_template;
    QJsonObject m_schema;
    QComboBox *m_clients=nullptr, *m_mode=nullptr;
    QLineEdit* m_newClient=nullptr;
    QLabel* m_status=nullptr;
    QScrollArea* m_scroll=nullptr;
    QPushButton *m_blank=nullptr, *m_open=nullptr;
    QString m_savedPath;
    Party m_a, m_b;
    QMap<QString,QWidget*> m_terms;
    QMap<QString,QString> m_labels;
    QString m_originalClient;
    bool m_ready=false;
};

#ifndef ACCOUNTWIDGET_H
#define ACCOUNTWIDGET_H
#include <QWidget>
class AccountClient;
class QLabel;
class QPlainTextEdit;
class QPushButton;
class AccountWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AccountWidget(AccountClient* client, QWidget* parent = nullptr, bool supportView = false);
    void RefreshSupportContact();
private:
    void Update();
    void UpdateFeedback();
    AccountClient* m_client;
    const bool m_supportView;
    QLabel *m_contactDetails, *m_status, *m_facts[4], *m_counter, *m_result;
    QPlainTextEdit* m_feedback;
    QPushButton *m_submit, *m_retry, *m_logout;
    QString m_submissionId;
};
#endif

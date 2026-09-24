#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QTextBrowser;

// Historical explanation text is copied from the original source; it never drives a calculation.
class SourceInfoDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SourceInfoDialog(const QString& sourceId, QWidget* parent = nullptr);
    static QString Html(const QString& sourceId);
private:
    QLineEdit* m_search;
    QTextBrowser* m_text;
};

#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QTextBrowser;
class QBuffer;
class QMovie;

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

// Plays the original annual-planning explanation media stored in the legacy
// seps format. Each dialog owns its movie so closing it ends the animation.
class OriginalTaxMediaDialog : public QDialog
{
public:
    explicit OriginalTaxMediaDialog(const QString& key, QWidget* parent = nullptr);
    static bool IsAvailable(const QString& key);
private:
    void done(int result) override;
    QBuffer* m_buffer;
    QMovie* m_movie;
};

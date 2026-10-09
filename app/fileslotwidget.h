#ifndef FILESLOTWIDGET_H
#define FILESLOTWIDGET_H

#include "moduledefinition.h"

#include <QFrame>

class QLabel;
class QPushButton;
class QToolButton;
class QDragEnterEvent;
class QDropEvent;
class QResizeEvent;

class FileSlotWidget : public QFrame
{
    Q_OBJECT

public:
    explicit FileSlotWidget(const FileRequirement& requirement, QWidget* parent = 0, bool compact = false);

    QString FilePath() const;
    QString RequirementId() const;
    bool HasFile() const;
    void SetFilePath(const QString& filePath);
    void ClearFile();

signals:
    void FileChanged(const QString& requirementId, const QString& filePath);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void BrowseForFile();

private:
    bool AcceptsFile(const QString& filePath) const;
    QString FileDialogFilter() const;
    void UpdateFileNameLabel();
    void RefreshState();

private:
    FileRequirement m_requirement;
    QString m_filePath;
    QString m_displayFileName;
    QLabel* m_fileNameLabel;
    QLabel* m_stateLabel;
    QPushButton* m_browseButton;
    QToolButton* m_removeButton;
};

#endif // FILESLOTWIDGET_H

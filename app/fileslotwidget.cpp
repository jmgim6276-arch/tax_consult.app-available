#include "fileslotwidget.h"
#include "inputfeedback.h"

#include <QDragEnterEvent>
#include <QDropEvent>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>
#include <QMimeData>
#include <QPushButton>
#include <QResizeEvent>
#include <QStyle>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

FileSlotWidget::FileSlotWidget(const FileRequirement& requirement, QWidget* parent, bool compact)
    : QFrame(parent),
      m_requirement(requirement),
      m_fileNameLabel(0),
      m_stateLabel(0),
      m_browseButton(0),
      m_removeButton(0)
{
    setObjectName("fileSlot");
    setProperty("compact", compact);
    setProperty("filled", false);
    setProperty("state", "empty");
    setAcceptDrops(true);
    setMinimumHeight(compact ? 64 : 240);
    if (compact) setMaximumHeight(70);
    setAccessibleName(m_requirement.title + QStringLiteral("文件上传区域"));

    QLabel* iconLabel = new QLabel(this);
    iconLabel->setObjectName("fileTypeIcon");
    iconLabel->setPixmap(style()->standardIcon(QStyle::SP_FileIcon).pixmap(30, 30));
    iconLabel->setFixedSize(32, 32);
    iconLabel->setAlignment(Qt::AlignCenter);

    QLabel* titleLabel = new QLabel(m_requirement.title, this);
    titleLabel->setObjectName("fileSlotTitle");

    m_removeButton = new QToolButton(this);
    m_removeButton->setObjectName("removeFileButton");
    m_removeButton->setText(QStringLiteral("移除"));
    m_removeButton->setToolTip(QStringLiteral("移除已选择的文件"));
    m_removeButton->setAccessibleName(QStringLiteral("移除%1文件").arg(m_requirement.title));
    m_removeButton->hide();

    QLabel* hintLabel = new QLabel(m_requirement.hint, this);
    hintLabel->setObjectName("fileSlotHint");
    hintLabel->setWordWrap(true);

    m_fileNameLabel = new QLabel(QStringLiteral("尚未选择文件"), this);
    m_fileNameLabel->setObjectName("fileName");
    m_fileNameLabel->setWordWrap(false);
    m_fileNameLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    m_stateLabel = new QLabel(QStringLiteral("可拖放文件到此处，或点击下方按钮选择"), this);
    m_stateLabel->setObjectName("fileState");
    m_stateLabel->setWordWrap(true);

    m_browseButton = new QPushButton(QStringLiteral("选择文件"), this);
    m_browseButton->setObjectName("secondaryButton");
    m_browseButton->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    m_browseButton->setAccessibleName(QStringLiteral("选择%1文件").arg(m_requirement.title));
    m_browseButton->setMinimumHeight(38);

    if (compact)
    {
        QHBoxLayout* rootLayout = new QHBoxLayout(this);
        rootLayout->setContentsMargins(12, 8, 12, 8);
        rootLayout->setSpacing(12);
        QVBoxLayout* fileDetails = new QVBoxLayout();
        fileDetails->setContentsMargins(0, 0, 0, 0);
        fileDetails->setSpacing(2);
        fileDetails->addWidget(titleLabel);
        fileDetails->addWidget(m_fileNameLabel);
        fileDetails->addWidget(m_stateLabel);
        rootLayout->addWidget(iconLabel);
        rootLayout->addLayout(fileDetails, 1);
        rootLayout->addWidget(m_removeButton);
        rootLayout->addWidget(m_browseButton);
        hintLabel->hide();
        m_stateLabel->hide();
        setToolTip(m_requirement.hint + QStringLiteral("\n") + m_stateLabel->text());
        m_stateLabel->setWordWrap(false);
    }
    else
    {
        QVBoxLayout* rootLayout = new QVBoxLayout(this);
        rootLayout->setContentsMargins(24, 22, 24, 22);
        rootLayout->setSpacing(10);
        QHBoxLayout* headingLayout = new QHBoxLayout();
        headingLayout->setSpacing(12);
        headingLayout->addWidget(iconLabel);
        headingLayout->addWidget(titleLabel);
        headingLayout->addStretch();
        headingLayout->addWidget(m_removeButton);
        rootLayout->addLayout(headingLayout);
        rootLayout->addWidget(hintLabel);
        rootLayout->addSpacing(10);
        rootLayout->addWidget(m_fileNameLabel);
        rootLayout->addWidget(m_stateLabel);
        rootLayout->addStretch();
        rootLayout->addWidget(m_browseButton, 0, Qt::AlignLeft);
    }

    connect(m_browseButton, &QPushButton::clicked, this, &FileSlotWidget::BrowseForFile);
    connect(m_removeButton, &QToolButton::clicked, this, &FileSlotWidget::ClearFile);
}

QString FileSlotWidget::FilePath() const
{
    return m_filePath;
}

QString FileSlotWidget::RequirementId() const
{
    return m_requirement.id;
}

bool FileSlotWidget::HasFile() const
{
    return !m_filePath.isEmpty();
}

void FileSlotWidget::SetFilePath(const QString& filePath)
{
    if (filePath.isEmpty())
    {
        ClearFile();
        return;
    }

    if (!AcceptsFile(filePath))
    {
        InputFeedback::Show(this, QStringLiteral("文件格式不支持，请选择 %1 文件。")
                            .arg(m_requirement.extensions.join(QStringLiteral("、")).toUpper()));
        if (HasFile()) return;
        setProperty("state", "error");
        setProperty("filled", false);
        m_displayFileName = QFileInfo(filePath).fileName();
        UpdateFileNameLabel();
        m_fileNameLabel->setToolTip(QDir::toNativeSeparators(filePath));
        m_stateLabel->setText(QStringLiteral("文件格式不支持，请选择：%1")
                              .arg(m_requirement.extensions.join(", ").toUpper()));
        if (property("compact").toBool()) setToolTip(m_stateLabel->text());
        m_browseButton->setText(QStringLiteral("选择其他文件"));
        m_removeButton->hide();
        style()->unpolish(this);
        style()->polish(this);
        emit FileChanged(m_requirement.id, QString());
        return;
    }

    if (m_filePath == filePath)
        return;

    m_filePath = filePath;
    m_displayFileName = QFileInfo(filePath).fileName();
    RefreshState();
    emit FileChanged(m_requirement.id, m_filePath);
}

void FileSlotWidget::ClearFile()
{
    if (m_filePath.isEmpty())
        return;

    m_filePath.clear();
    RefreshState();
    emit FileChanged(m_requirement.id, QString());
}

void FileSlotWidget::dragEnterEvent(QDragEnterEvent* event)
{
    if (!event->mimeData()->hasUrls() || event->mimeData()->urls().isEmpty())
        return;

    // Wait for a committed drop before explaining a rejected selection.
    if (event->possibleActions().testFlag(Qt::CopyAction)) {
        event->setDropAction(Qt::CopyAction);
        event->accept();
    }
}

void FileSlotWidget::dropEvent(QDropEvent* event)
{
    if (!event->mimeData()->hasUrls() || event->mimeData()->urls().isEmpty())
        return;

    event->ignore();
    const auto urls = event->mimeData()->urls();
    if (!event->possibleActions().testFlag(Qt::CopyAction)) return;
    if (urls.size() != 1 || !urls.first().isLocalFile() || urls.first().toLocalFile().isEmpty()) {
        InputFeedback::Show(this, QStringLiteral("此处一次只能导入一个本地文件，请分别选择。"));
        return;
    }
    const auto path = urls.first().toLocalFile();
    SetFilePath(path);
    if (AcceptsFile(path)) {
        event->setDropAction(Qt::CopyAction);
        event->accept();
    }
}

void FileSlotWidget::resizeEvent(QResizeEvent* event)
{
    QFrame::resizeEvent(event);
    UpdateFileNameLabel();
}

void FileSlotWidget::BrowseForFile()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("选择%1").arg(m_requirement.title),
        QString(),
        FileDialogFilter());
    if (!filePath.isEmpty())
        SetFilePath(filePath);
}

bool FileSlotWidget::AcceptsFile(const QString& filePath) const
{
    const QString suffix = QFileInfo(filePath).suffix().toLower();
    return !suffix.isEmpty() && m_requirement.extensions.contains(suffix, Qt::CaseInsensitive)
        && !QFileInfo(filePath).isDir();
}

QString FileSlotWidget::FileDialogFilter() const
{
    QStringList patterns;
    for (const QString& extension : m_requirement.extensions)
        patterns.append("*." + extension);

    return QStringLiteral("支持的文件 (%1);;所有文件 (*.*)").arg(patterns.join(" "));
}

void FileSlotWidget::UpdateFileNameLabel()
{
    if (m_displayFileName.isEmpty())
        return;

    const int availableWidth = qMax(120, m_fileNameLabel->width() - 24);
    m_fileNameLabel->setText(
        m_fileNameLabel->fontMetrics().elidedText(
            m_displayFileName,
            Qt::ElideMiddle,
            availableWidth));
}

void FileSlotWidget::RefreshState()
{
    const bool filled = !m_filePath.isEmpty();
    setProperty("filled", filled);
    setProperty("state", filled ? "ready" : "empty");

    if (filled)
    {
        const QFileInfo fileInfo(m_filePath);
        m_displayFileName = fileInfo.fileName();
        UpdateFileNameLabel();
        m_fileNameLabel->setToolTip(QDir::toNativeSeparators(m_filePath));
        m_stateLabel->setText(QStringLiteral("已选择，等待内容校验"));
        if (property("compact").toBool()) setToolTip(m_requirement.hint + QStringLiteral("\n") + m_stateLabel->text());
        m_browseButton->setText(QStringLiteral("重新选择"));
        m_removeButton->show();
    }
    else
    {
        m_displayFileName.clear();
        m_fileNameLabel->setText(QStringLiteral("尚未选择文件"));
        m_fileNameLabel->setToolTip(QString());
        m_stateLabel->setText(QStringLiteral("可拖放文件到此处，或点击下方按钮选择"));
        if (property("compact").toBool()) setToolTip(m_requirement.hint + QStringLiteral("\n") + m_stateLabel->text());
        m_browseButton->setText(QStringLiteral("选择文件"));
        m_removeButton->hide();
    }

    style()->unpolish(this);
    style()->polish(this);
}

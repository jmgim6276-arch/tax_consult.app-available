#include "nativepresentationwriter.h"
#include "nativepresentationtemplate.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

QString NativePresentationWriter::TemplateFileName(bool tax, ENUM_Report_Theme theme)
{
    QString suffix;
    switch (theme) {
    case etheme_ppt_commercial: suffix = QStringLiteral("commercial"); break;
    case etheme_ppt_dark: suffix = QStringLiteral("dark"); break;
    case etheme_ppt_red: suffix = QStringLiteral("red"); break;
    case etheme_ppt_green: suffix = QStringLiteral("green"); break;
    case etheme_ppt_white: suffix = QStringLiteral("white"); break;
    default: return QString();
    }
    return (tax ? QStringLiteral("sw_") : QStringLiteral("cw_")) + suffix + QStringLiteral(".pptx");
}

bool NativePresentationWriter::Write(const QString& path, const QString& templates,
                                     bool tax, ENUM_Report_Theme theme,
                                     const PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    const QString name = TemplateFileName(tax, theme);
    if (name.isEmpty()) { error = QStringLiteral("PPT 仅支持商业、暗黑、红色、绿色、白色模板"); return false; }
    QFile source(QDir(templates).filePath(name));
    if (!source.open(QIODevice::ReadOnly)) {
        error = QStringLiteral("无法读取原版 PPT 模板：%1").arg(source.fileName()); return false;
    }
    const QByteArray bytes = source.readAll();
    if (source.error() != QFile::NoError || bytes.isEmpty()) {
        error = QStringLiteral("原版 PPT 模板读取失败"); return false;
    }
    QDir output(QFileInfo(path).absolutePath());
    const QString resource = output.filePath(QStringLiteral("resources/") + name);
    if (QFileInfo(path).absoluteFilePath() == QFileInfo(resource).absoluteFilePath()
            || QFileInfo(path).canonicalFilePath() == QFileInfo(source).canonicalFilePath()) {
        error = QStringLiteral("报告输出不能覆盖模板资源"); return false;
    }
    if (!output.mkpath(QStringLiteral("resources"))) {
        error = QStringLiteral("无法创建报告模板资源目录"); return false;
    }
    // Preserve an existing resource if its bytes already match. Never silently
    // replace an unrelated resource beside an earlier exported report.
    QFile existing(resource);
    if (existing.exists()) {
        if (!existing.open(QIODevice::ReadOnly) || existing.readAll() != bytes) {
            error = QStringLiteral("报告资源目录中存在不同版本的模板：%1").arg(name); return false;
        }
    } else {
        QSaveFile copy(resource);
        if (!copy.open(QIODevice::WriteOnly) || copy.write(bytes) != bytes.size() || !copy.commit()) {
            error = QStringLiteral("无法保存报告模板资源：%1").arg(name); return false;
        }
    }
    return NativePresentationTemplate::Write(resource, path, plan, error);
}

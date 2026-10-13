#include "legacypresentationrenderer.h"
#include "legacy-ppt/cwtjdccwppt.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QSettings>
#include <QTemporaryDir>
#include <QElapsedTimer>

namespace
{
QString ThemeName(ENUM_Report_Theme theme)
{
    switch (theme)
    {
    case etheme_ppt_commercial: return QStringLiteral("commercial");
    case etheme_ppt_dark: return QStringLiteral("dark");
    case etheme_ppt_red: return QStringLiteral("red");
    case etheme_ppt_green: return QStringLiteral("green");
    case etheme_ppt_white: return QStringLiteral("white");
    case etheme_ppt_color: return QStringLiteral("color");
    default: return QString();
    }
}

ENUM_Report_Theme ParseTheme(const QString& name)
{
    for (int theme=etheme_ppt_commercial; theme<=etheme_ppt_color; ++theme)
        if (ThemeName(static_cast<ENUM_Report_Theme>(theme)) == name)
            return static_cast<ENUM_Report_Theme>(theme);
    return static_cast<ENUM_Report_Theme>(-1);
}

QString ResolveRuntimePath(const QString& value, const QString& configPath)
{
    if (value.trimmed().isEmpty()) return QString();
    const QFileInfo info(value.trimmed());
    return QDir::cleanPath(info.isAbsolute() ? info.filePath()
            : QDir(QFileInfo(configPath).absolutePath()).absoluteFilePath(info.filePath()));
}

// Archived Python uses both ordinary strings and f-strings. Hex escapes also
// prevent braces in spreadsheet text from becoming executable f-expressions.
void Escape(QString& value)
{
    QString escaped;
    for (QChar character : value)
    {
        const ushort code = character.unicode();
        if (code < 32 || code == 127 || character == QLatin1Char('\\')
                || character == QLatin1Char('"') || character == QLatin1Char('\'')
                || character == QLatin1Char('{') || character == QLatin1Char('}'))
            escaped += QStringLiteral("\\u%1").arg(code, 4, 16, QLatin1Char('0'));
        else escaped += character;
    }
    value = escaped;
}

void EscapeRows(std::vector<ZCFZB_Item>& rows)
{
    for (ZCFZB_Item& row : rows)
    {
        Escape(row.strName);
        EscapeRows(row.vecSubItem);
    }
}

void EscapeReport(CWBB& report)
{
    Escape(report.zcfzb.strGS);
    Escape(report.zcfzb.strQCName);
    Escape(report.zcfzb.strQMName);
    Escape(report.zcfzb.strDW);
    EscapeRows(report.zcfzb.vecItem);
    Escape(report.lrb.strGS);
    Escape(report.lrb.strBQName);
    Escape(report.lrb.strSQName);
    Escape(report.lrb.strDW);
}

void EscapeList(QStringList& values) { for (QString& value : values) Escape(value); }

bool RenderOne(CWBB report, CWZT_RESULT financial, SWFX_RESULT tax,
               bool isFinancial, ENUM_CWTJ_HY industry, ENUM_CWBB_QYLX taxpayerType,
               ENUM_CWBB_QYSX enterpriseSize, ENUM_CWBB_DQ region,
               const LegacyPresentationOptions& options, const QString& output, QString& error)
{
    const ENUM_Report_Theme theme = isFinancial ? options.financialTheme : options.taxTheme;
    if (theme == etheme_ppt_color)
    {
        if (QFileInfo::exists(output))
        {
            error = QStringLiteral("原版 PPT 输出文件已存在，请使用新的报告目录");
            return false;
        }
        QTemporaryDir mixed(QDir::tempPath() + QStringLiteral("/caishui-mixed-ppt-XXXXXX"));
        if (!mixed.isValid())
        {
            error = QStringLiteral("无法准备彩色 PPT 临时目录");
            return false;
        }
        QElapsedTimer timer;
        timer.start();
        QStringList sources;
        for (int sourceTheme = etheme_ppt_commercial; sourceTheme <= etheme_ppt_white; ++sourceTheme)
        {
            LegacyPresentationOptions sourceOptions = options;
            sourceOptions.financialTheme = static_cast<ENUM_Report_Theme>(sourceTheme);
            sourceOptions.taxTheme = static_cast<ENUM_Report_Theme>(sourceTheme);
            sourceOptions.timeoutMs = options.timeoutMs - static_cast<int>(timer.elapsed());
            if (sourceOptions.timeoutMs <= 0)
            {
                error = QStringLiteral("彩色 PPT 生成超过运行时间限制");
                return false;
            }
            const QString source = QDir(mixed.path()).filePath(QStringLiteral("source-%1.pptx").arg(sourceTheme));
            if (!RenderOne(report, financial, tax, isFinancial, industry, taxpayerType, enterpriseSize,
                           region, sourceOptions, source, error)) return false;
            sources.append(source);
        }
        const int remaining = options.timeoutMs - static_cast<int>(timer.elapsed());
        if (remaining <= 0)
        {
            error = QStringLiteral("彩色 PPT 生成超过运行时间限制");
            return false;
        }
        LegacyPptRuntime::Begin(mixed.path());
        const QString combined = QDir(mixed.path()).filePath(QStringLiteral("mixed.pptx"));
        if (!LegacyPptRuntime::MixPresentations(options.pythonPath, sources, combined, error, remaining))
            return false;
        QFile check(combined);
        if (!check.open(QIODevice::ReadOnly) || check.size() < 1024 || check.read(4) != QByteArray("PK\003\004", 4))
        {
            error = QStringLiteral("彩色 PPT 未产生有效报告");
            return false;
        }
        check.close();
        if (!QFile::copy(combined, output))
        {
            error = QStringLiteral("无法保存彩色 PPT 报告");
            return false;
        }
        return true;
    }
    const QString themeName = ThemeName(theme);
    const QString templateName = (isFinancial ? QStringLiteral("cw_") : QStringLiteral("sw_"))
            + themeName + QStringLiteral(".pptx");
    if (themeName.isEmpty() || !QFileInfo(QDir(options.templateDirectory).filePath(templateName)).isFile())
    {
        error = QStringLiteral("原版 PPT 主题无效或缺少模板：%1").arg(templateName);
        return false;
    }
    if (QFileInfo::exists(output))
    {
        error = QStringLiteral("原版 PPT 输出文件已存在，请使用新的报告目录");
        return false;
    }
    QTemporaryDir job(QDir::tempPath() + QStringLiteral("/caishui-legacy-ppt-XXXXXX"));
    if (!job.isValid() || !QDir(job.path()).mkpath(QStringLiteral("report/pic"))
            || !QDir(job.path()).mkpath(QStringLiteral("report/tempt"))
            || !QFile::copy(QDir(options.templateDirectory).filePath(templateName),
                          QDir(job.path()).filePath(QStringLiteral("report/tempt/") + templateName)))
    {
        error = QStringLiteral("无法准备原版 PPT 临时目录或模板");
        return false;
    }
    LegacyPptRuntime::Begin(job.path());
    EscapeReport(report);
    EscapeList(financial.strListAdv);
    EscapeList(financial.strListAdvMS);
    EscapeList(financial.strListWeak);
    EscapeList(financial.strListWeakMS);
    EscapeList(financial.strListYD);
    EscapeList(financial.strListYDMS);
    Escape(financial.strEnding);
    Escape(tax.strFSTitle);
    Escape(tax.strFSMS);
    for (SWFX_MS& finding : tax.vecAdv) { Escape(finding.strTitle); Escape(finding.strMS); }
    for (SWFX_MS& finding : tax.vecWeak) { Escape(finding.strTitle); Escape(finding.strMS); }
    QString script, presentation;
    const bool generated = isFinancial
            ? CWTJ_DC_CW_ppt::GenerateReport(report, financial, false, script, presentation, error, industry, theme)
            : CWTJ_DC_SW_ppt::GenerateReport(report, tax, false, script, presentation, error, industry, theme,
                                            taxpayerType, enterpriseSize, region);
    if (!generated || !LegacyPptRuntime::Execute(options.pythonPath, script, error, options.timeoutMs))
        return false;
    QFile check(presentation);
    if (!check.open(QIODevice::ReadOnly) || check.size() < 1024 || check.read(4) != QByteArray("PK\003\004",4))
    {
        error = QStringLiteral("原版 PPT 运行结束但未产生有效报告");
        return false;
    }
    check.close();
    if (!QFile::copy(presentation, output))
    {
        error = QStringLiteral("无法保存原版 PPT 报告");
        return false;
    }
    return true;
}
}

bool LegacyPresentationRenderer::ReadConfiguration(LegacyPresentationOptions& options,
                                                   bool& enabled, QString& error,
                                                   const QString& financialTheme, const QString& taxTheme)
{
    const QString overridePath = QString::fromLocal8Bit(qgetenv("SYY_LEGACY_PPT_CONFIG"));
    const QString path = overridePath.isEmpty()
            ? QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("legacy-ppt.ini")) : overridePath;
    enabled = !overridePath.isEmpty() || QFileInfo::exists(path);
    if (!enabled)
    {
        if (financialTheme.isEmpty() && taxTheme.isEmpty()) return true;
        error = QStringLiteral("当前程序未配置 PPTX 模板，请配置后重试");
        return false;
    }
    if (!QFileInfo(path).isFile())
    {
        error = QStringLiteral("原版 PPT 配置文件不存在");
        return false;
    }
    QSettings settings(path, QSettings::IniFormat);
    settings.setIniCodec("UTF-8");
    options.pythonPath = ResolveRuntimePath(settings.value(QStringLiteral("runtime/pythonPath")).toString(), path);
    options.templateDirectory = ResolveRuntimePath(settings.value(QStringLiteral("runtime/templateDirectory")).toString(), path);
    // Issue #10: repair stale/ANSI absolute paths from the first installer using
    // the packaged runtime. Explicit external configurations remain authoritative.
    if (overridePath.isEmpty())
    {
        const QDir installed(QCoreApplication::applicationDirPath());
        const QString python = installed.filePath(QStringLiteral("runtime/python/python.exe"));
        const QString templates = installed.filePath(QStringLiteral("templates/ppt"));
        if (!QFileInfo(options.pythonPath).isFile() && QFileInfo(python).isFile()) options.pythonPath = python;
        if (!QFileInfo(options.templateDirectory).isDir() && QFileInfo(templates).isDir()) options.templateDirectory = templates;
    }
    options.financialTheme = ParseTheme(financialTheme.isEmpty()
            ? settings.value(QStringLiteral("themes/financial"), QStringLiteral("commercial")).toString() : financialTheme);
    options.taxTheme = ParseTheme(taxTheme.isEmpty()
            ? settings.value(QStringLiteral("themes/tax"), QStringLiteral("commercial")).toString() : taxTheme);
    if (!QFileInfo(options.pythonPath).isAbsolute() || !QFileInfo(options.pythonPath).isFile())
    {
        error = QStringLiteral("PPT 运行环境文件缺失，请重新运行安装包修复");
        return false;
    }
    if (!QFileInfo(options.templateDirectory).isAbsolute() || !QFileInfo(options.templateDirectory).isDir())
    {
        error = QStringLiteral("PPT 模板目录不存在，请重新运行安装包修复");
        return false;
    }
    if (ThemeName(options.financialTheme).isEmpty() || ThemeName(options.taxTheme).isEmpty())
    {
        error = QStringLiteral("PPT 主题配置无效，请重新选择报告主题");
        return false;
    }
    return true;
}

bool LegacyPresentationRenderer::Render(const CWBB& report, const CWZT_RESULT& financial, const SWFX_RESULT& tax,
                                       ENUM_CWTJ_HY industry, ENUM_CWBB_QYLX taxpayerType,
                                       ENUM_CWBB_QYSX enterpriseSize, ENUM_CWBB_DQ region,
                                       const LegacyPresentationOptions& options,
                                       const QString& financialPath, const QString& taxPath, QString& error)
{
    // Archived generators retain results and script state in static fields.
    static QMutex mutex;
    QMutexLocker lock(&mutex);
    if (!QFileInfo(options.pythonPath).isFile() || options.timeoutMs <= 0
            || (financialPath.isEmpty() && taxPath.isEmpty()))
    {
        error = QStringLiteral("原版 PPT Python 运行环境配置无效");
        return false;
    }
    if (!financialPath.isEmpty() && !RenderOne(report, financial, tax, true, industry, taxpayerType, enterpriseSize, region,
                   options, financialPath, error)) return false;
    if (!taxPath.isEmpty() && !RenderOne(report, financial, tax, false, industry, taxpayerType, enterpriseSize, region,
                   options, taxPath, error))
    {
        if (!financialPath.isEmpty()) QFile::remove(financialPath);
        return false;
    }
    return true;
}

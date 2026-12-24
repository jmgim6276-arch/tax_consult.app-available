#pragma once

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QString>

// This boundary receives errors, not document text, filenames or success messages.
// Worker code maps exceptions to authored guidance first. Never log the input here.
namespace CustomerError {
inline QString Retry()
{
    return QStringLiteral("操作未完成，请重新尝试。若仍无法完成，请联系客服。");
}
inline QString Save()
{
    return QStringLiteral("文件未能保存。请关闭占用文件的程序，检查磁盘空间，或换一个可写的文件夹后重试。");
}
inline QString Repair()
{
    return QStringLiteral("程序组件不完整，请重新安装税参谋或联系客服。");
}
inline QString Read()
{
    return QStringLiteral("文件未能读取。请确认文件仍在原位置且可以正常打开，然后重新选择。");
}

enum class Problem { MissingComponent, Unreadable, Unwritable, Internal };

inline void Record(Problem problem) noexcept
{
    // Only fixed categories and coarse time, without paths, values or exception details.
    try {
        const auto root = QString::fromLocal8Bit(qgetenv("LOCALAPPDATA"));
        if (root.isEmpty() || !QDir::isAbsolutePath(root)) return;
        const auto dir = QDir(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/操作异常")));
        if (!dir.mkpath(".")) return;
        const auto now = QDateTime::currentDateTime();
        static const char* const codes[] = {"component","read","save","internal"};
        QFile file(dir.filePath(now.toString("yyyy-MM") + ".log"));
        if (file.size() >= 256 * 1024 || !file.open(QIODevice::WriteOnly | QIODevice::Append)) return;
        file.write(now.toString("dd hh:mm").toLatin1() + " " + codes[int(problem)] + "\n");
    } catch (...) { /* Failure to write a diagnostic must not block recovery. */ }
}

// Use only constant, customer-facing fallbacks. Do not quote any part of a diagnostic.
inline QString Safe(const QString& raw, const QString& fallback = Retry())
{
    const QString text = raw.trimmed();
    if (text.isEmpty()) return fallback;
    if (text.size() > 2048) {
        Record(Problem::Internal);
        return fallback;
    }
    if (text == Repair() || text == Retry() || text == Read() || text == Save()) return text;
    static const QRegularExpression missing(QStringLiteral(
        "(?:组件|程序|引擎|模板|运行环境).{0,10}(?:缺失|不完整|无法启动|不存在|未安装)|"
        "(?:未找到|无法启动|找不到).{0,24}(?:组件|解析器|运行环境)|完整测试包|完整运行包|完整业务版|当前UI壳"));
    if (missing.match(text).hasMatch()) {
        Record(Problem::MissingComponent);
        return Repair();
    }
    static const QRegularExpression diagnostic(QStringLiteral(
        R"rx([<>{}@\\]|[A-Za-z]:/|//|(?:^|[\s：:])/(?:[^/\s]+/)+|[\x00-\x08\x0b\x0c\x0e-\x1f]|)rx"
        R"rx(\.(?:exe|dll|pyc?|bat|ps1|cpp|h|pyd|json|tmp|log|rs|js|xlsx?|pdf|docx?|pptx?|csv|zip|ofd|html?)(?:\b|[^a-z0-9_]|$)|)rx"
        R"rx(traceback|exception|(?:type|syntax|value|runtime|attribute|index|os|key|name|unicode|permission|filenotfound)error|runpy|)rx"
        R"rx(python|0x[0-9a-f]+|win32|json|xml|qprocess|qfile|stderr|stdout|error[:=]|sha-?256|openpyxl|ooxml|)rx"
        R"rx(模板变量|节点类型|脚本|原表模型|进程树|解析契约|诊断目录|堆栈|命令行|临时路径|请求标识|解析响应|进程异常|返回了无效响应|[a-z]{2,} [a-z]{2,} [a-z]{2,})rx"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression chinese(QStringLiteral("[\\x{3400}-\\x{9fff}]"));
    if (text.contains("No such file", Qt::CaseInsensitive) || text.contains(QStringLiteral("找不到指定的文件"))) {
        Record(Problem::Unreadable); return Read();
    }
    if (text.contains("Permission denied", Qt::CaseInsensitive) || text.contains("access denied", Qt::CaseInsensitive)) {
        Record(Problem::Unwritable);
        return QStringLiteral("没有权限访问文件。请检查文件夹权限，或更换位置后重试。");
    }
    // Chinese guidance may name supported formats, but never carry arbitrary
    // foreign exception names, error codes, or engine identifiers.
    static const QRegularExpression productTerms(QStringLiteral(
        "(?<![a-z])(?:excel|wps|word|html|pdf|ofd|xlsx?|pptx?|docx?|csv|zip|"
        "jpg|jpeg|png|bmp|txt|mib|gib|kib|mb|gb|kb|windows|edge|office|ctrl|shift|alt|enter|gp|lp)(?![a-z])"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression unknown(QStringLiteral("[A-Za-z_]{2,}"));
    if (chinese.match(text).hasMatch() && !diagnostic.match(text).hasMatch()
            && !unknown.match(QString(text).remove(productTerms)).hasMatch()) return text;
    Record(Problem::Internal);
    return fallback;
}
}

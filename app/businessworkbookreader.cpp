#include "businessworkbookreader.h"

#include "calamineprocessworkbookreader.h"
#include "pdfiumfinancialworkbookreader.h"

#include <QFileInfo>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#include <QDir>
#endif

BusinessWorkbookReader::BusinessWorkbookReader()
    : m_excelReader(new CalamineProcessWorkbookReader()),
      m_pdfReader(new PdfiumFinancialWorkbookReader())
{
}

bool BusinessWorkbookReader::Read(const QString& filePath,
                                  FinancialWorkbook& workbook,
                                  QString& errorMessage)
{
    const bool pdf = QFileInfo(filePath).suffix().compare(QStringLiteral("pdf"), Qt::CaseInsensitive) == 0;
    if ((pdf ? m_pdfReader : m_excelReader)->Read(filePath, workbook, errorMessage)) return true;
#ifdef Q_OS_WIN
    // Only classify a live OS error. Excel's presence or a lock file alone
    // doesn't prove this particular document cannot be read.
    const QString native = QDir::toNativeSeparators(QFileInfo(filePath).absoluteFilePath());
    HANDLE input = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (input != INVALID_HANDLE_VALUE) CloseHandle(input);
    else {
        const auto code = GetLastError();
        if (code == ERROR_SHARING_VIOLATION || code == ERROR_LOCK_VIOLATION)
            errorMessage = QStringLiteral("文件正被其他程序占用，请关闭对应文件后重试。");
        else if (code == ERROR_ACCESS_DENIED)
            errorMessage = QStringLiteral("无法读取文件，请检查读取权限或另存到可访问的位置。");
    }
#endif
    return false;
}

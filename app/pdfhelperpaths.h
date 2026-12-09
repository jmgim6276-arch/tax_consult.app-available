#ifndef PDFHELPERPATHS_H
#define PDFHELPERPATHS_H

#include <QDir>
#include <QString>

// The 32-bit UI library preview loads its adjacent x86 PDFium in-process.
// Each parser loads the matching PDFium next to its own executable instead.
namespace PdfHelperPaths {
inline QDir Directory(const QDir& program)
{
    const QDir native(program.filePath(QStringLiteral("runtime/native64")));
    return native.exists() ? native : program;
}
}

#endif

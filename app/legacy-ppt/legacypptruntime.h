#ifndef LEGACYPPTRUNTIME_H
#define LEGACYPPTRUNTIME_H

#include "analysishelpers.h"
#include <QStringList>
#include <vector>

using LegacyAnalysisHelpers::CutDoubleStringTailZero;
QString GetCutZeroDouble(double value);

// Called under the renderer's mutex. Original generators only see a private job.
namespace LegacyPptRuntime
{
void Begin(const QString& directory);
QString ApplicationDirectory();
void GetFilePath(const QString& prefix, QString& path);
bool AddMatplotlib(const std::vector<QString>& lines, QString& error,
                   const QString& pngName, bool whole);
bool Execute(const QString& python, const QString& presentationScript,
             QString& error, int timeoutMs = 120000);
bool MixPresentations(const QString& python, const QStringList& sources,
                      const QString& output, QString& error, int timeoutMs);
}
#endif

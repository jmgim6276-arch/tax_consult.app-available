#ifndef WORDEDGEENVIRONMENT_H
#define WORDEDGEENVIRONMENT_H
#include <QProcessEnvironment>

// Windows sometimes propagates the parent's compatibility diagnostic to
// unrelated children. Edge then relaunches without the export pipes. Only
// normalise this observed marker in the new browser's private environment.
inline QProcessEnvironment WordEdgeEnvironment()
{
    auto env = QProcessEnvironment::systemEnvironment();
    const QString key = QStringLiteral("__COMPAT_LAYER");
    if (env.value(key).trimmed().compare(QStringLiteral("DetectorsAppHealth"), Qt::CaseInsensitive) == 0)
        env.remove(key);
    return env;
}
#endif

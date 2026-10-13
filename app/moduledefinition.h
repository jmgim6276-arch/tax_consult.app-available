#ifndef MODULEDEFINITION_H
#define MODULEDEFINITION_H

#include <QList>
#include <QString>
#include <QStringList>

struct FileRequirement
{
    QString id;
    QString title;
    QString hint;
    QStringList extensions;
    bool required;

    FileRequirement()
        : required(true)
    {
    }

    FileRequirement(const QString& requirementId,
                    const QString& requirementTitle,
                    const QString& requirementHint,
                    const QStringList& acceptedExtensions,
                    bool isRequired = true)
        : id(requirementId),
          title(requirementTitle),
          hint(requirementHint),
          extensions(acceptedExtensions),
          required(isRequired)
    {
    }
};

struct AnalysisModuleDefinition
{
    enum Workflow { FileAnalysis, SmartTax, ResourceLibrary };
    QString id;
    QString title;
    QString description;
    QList<FileRequirement> files;
    Workflow workflow;

    AnalysisModuleDefinition()
        : workflow(FileAnalysis)
    {
    }

    AnalysisModuleDefinition(const QString& moduleId,
                             const QString& moduleTitle,
                             const QString& moduleDescription,
                             const QList<FileRequirement>& fileRequirements,
                             Workflow moduleWorkflow = FileAnalysis)
        : id(moduleId),
          title(moduleTitle),
          description(moduleDescription),
          files(fileRequirements),
          workflow(moduleWorkflow)
    {
    }
};

#endif // MODULEDEFINITION_H

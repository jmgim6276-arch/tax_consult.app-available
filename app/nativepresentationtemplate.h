#ifndef NATIVEPRESENTATIONTEMPLATE_H
#define NATIVEPRESENTATIONTEMPLATE_H

#include <QByteArray>
#include <QMap>
#include <QStringList>
#include <QVector>

// All slide indices refer to the original template, even after conditional
// deletion. Coordinates and sizes use OOXML EMUs (914400 per inch).
struct PresentationTemplateText
{
    QString text;
    int fontSize = 0; // hundredths of a point; zero preserves the template
};

struct PresentationTemplateReplacement
{
    int slide = 0;
    QMap<QString, PresentationTemplateText> values; // exact trimmed run text
    bool required = true; // false only for known optional template decorations
};

struct PresentationTemplateCell
{
    int slide = 0, table = 0, row = 0, column = 0;
    QString text;
    QString fallbackColor; // RRGGBB, used when the original run has no RGB color
};

struct PresentationTemplateRowHeight
{
    int slide = 0, table = 0;
    qint64 height = 0; // EMUs, applied to every row including the header
};

struct PresentationTemplateTable
{
    int slide = 0;
    int table = 0; // top-level tables only, matching the original helper
    int firstRow = 1;
    QVector<QStringList> rows;
    bool replaceRows = false; // remove old trailing rows and refresh frame height
    bool containPunctuation = false; // disable punctuation hanging outside data-cell margins
    QVector<qint64> columnWidths; // empty preserves the template, otherwise EMUs
};

struct PresentationTemplateShapeEdit
{
    int slide = 0;
    uint shapeId = 0;
    bool remove = false, required = true;
    qint64 x = -1, width = -1; // -1 preserves the existing horizontal geometry
};

struct PresentationTemplateImage
{
    int slide = 0;
    QString name;
    QByteArray png;
    qint64 x = 0, y = 0, width = 0, height = 0;
};

struct PresentationTemplateShapeWidth
{
    int slide = 0;
    uint shapeId = 0;
    qint64 width = 0; // zero is a valid empty score bar
    QString expectedPreset; // fail if the template's target shape has changed
};

struct PresentationTemplatePlan
{
    QVector<PresentationTemplateReplacement> replacements;
    QVector<PresentationTemplateTable> tables;
    QVector<PresentationTemplateCell> cells;
    QVector<PresentationTemplateRowHeight> rowHeights;
    QVector<PresentationTemplateImage> images;
    QVector<PresentationTemplateShapeWidth> shapeWidths;
    QVector<PresentationTemplateShapeEdit> shapeEdits;
    QVector<int> deletedSlides;
    // Copies inserted after a retained original page; pristine by default.
    // Values belong only to the copy; all existing indices remain unchanged.
    struct Continuation
    {
        int sourceSlide = 0, afterSlide = 0;
        QMap<QString, PresentationTemplateText> values;
        // Table continuations inherit the already filled page (including images
        // and headers), then replace its rows. Original-template risk pages keep
        // the default false value.
        bool copyEditedSource = false;
        QVector<PresentationTemplateTable> tables;
        QVector<PresentationTemplateCell> cells;
        QVector<PresentationTemplateShapeEdit> shapeEdits;
        // Replace copied top-level pictures with this page's own chart group.
        bool replaceImages = false;
        QVector<PresentationTemplateImage> images;
    };
    QVector<Continuation> continuations;
};

class NativePresentationTemplate
{
public:
    // Edits a copy in memory, preserving every untouched package part. Commits
    // atomically only after the entire plan succeeds; never rewrites the source.
    static bool Write(const QString& templatePath, const QString& outputPath,
                      const PresentationTemplatePlan& plan, QString& error);
};

#endif

#include "nativepresentationtemplate.h"
#include "nativepresentationwriter.h"
#include <QGuiApplication>
#include <QBuffer>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QPainter>
#include <QTextStream>

int main(int argc, char** argv)
{
    QGuiApplication app(argc, argv);
    if (app.arguments().size() == 4 && app.arguments()[1] == "--copy")
    {
        QString error;
        if (NativePresentationTemplate::Write(app.arguments()[2], app.arguments()[3], PresentationTemplatePlan(), error)) return 0;
        QTextStream(stderr) << error << endl;
        return 20;
    }
    if (app.arguments().size() != 3) return 1;
    const QString templates = app.arguments()[1], root = app.arguments()[2];
    if (!QDir().mkpath(root)) return 2;
    QImage image(800, 400, QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.fillRect(40, 80, 180, 280, QColor("#007BFF"));
    painter.fillRect(270, 20, 180, 340, QColor("#FFC000"));
    painter.setPen(Qt::black); painter.setFont(QFont("Microsoft YaHei", 22));
    painter.drawText(500, 150, QStringLiteral("合成图表 120 / 72"));
    painter.end();
    QByteArray png; QBuffer buffer(&png); buffer.open(QIODevice::WriteOnly); image.save(&buffer, "PNG");
    QFile pngFile(QDir(root).filePath("chart.png"));
    if (!pngFile.open(QIODevice::WriteOnly) || pngFile.write(png) != png.size()) return 3;
    for (const QString& kind : {QString("cw"), QString("sw")})
        for (const QString& theme : {QString("commercial"), QString("dark"), QString("red"), QString("green"), QString("white")})
        {
            const QString name = kind + "_" + theme;
            const QString source = QDir(templates).filePath(name + ".pptx");
            QString error;
            PresentationTemplatePlan plan;
            if (!NativePresentationTemplate::Write(source, QDir(root).filePath(name + "-roundtrip.pptx"), plan, error))
            { QTextStream(stderr) << error << endl; return 4; }
            PresentationTemplateReplacement cover;
            cover.values["1"].text = QStringLiteral("匿名原生模板测试 & <中文>");
            cover.values["1"].fontSize = 3200;
            cover.values["2"].text = QStringLiteral("2026年二季度原模板编辑验收");
            plan.replacements.append(cover);
            PresentationTemplateTable table;
            table.slide = kind == "cw" ? 37 : 104;
            table.rows = {QStringList{QStringLiteral("合成营业收入"), "1,000,000.00", "1,200,000.00"},
                          QStringList{QStringLiteral("合成营业成本"), "650,000.00", "720,000.00"}};
            plan.tables.append(table);
            PresentationTemplateImage chart;
            chart.slide = 1; chart.name = "Synthetic chart"; chart.png = png;
            chart.x = 1000000; chart.y = 1200000; chart.width = 8000000; chart.height = 4000000;
            if (kind == "sw") { chart.y = 2700000; chart.height = 3000000; }
            plan.images.append(chart);
            // A duplicate must never shift indices or delete a neighboring page.
            plan.deletedSlides = {2, 3, 3};
            const QString output = QDir(root).filePath(name + "-edited.pptx");
            if (!NativePresentationWriter::Write(output, templates, kind == "sw",
                    static_cast<ENUM_Report_Theme>(etheme_ppt_commercial + QStringList{"commercial","dark","red","green","white"}.indexOf(theme)), plan, error))
            { QTextStream(stderr) << name << ": " << error << endl; return 5; }
            // Invalid operations must not replace an already-created report.
            QFile written(output); written.open(QIODevice::ReadOnly); const auto original = written.readAll(); written.close();
            const ENUM_Report_Theme selected = static_cast<ENUM_Report_Theme>(etheme_ppt_commercial
                    + QStringList{"commercial","dark","red","green","white"}.indexOf(theme));
            if (NativePresentationWriter::Write(output,templates,kind == "sw",etheme_ppt_color,plan,error)
                    || error.isEmpty()) return 30;
            if (NativePresentationWriter::Write(output,templates,kind == "sw",etheme_lively,plan,error)
                    || error.isEmpty()) return 31;
            if (NativePresentationWriter::Write(output,templates + "/missing",kind == "sw",selected,plan,error)
                    || error.isEmpty()) return 32;
            written.open(QIODevice::ReadOnly); if (written.readAll() != original) return 33; written.close();
            QFile resource(QDir(root).filePath("resources/" + name + ".pptx"));
            QFile originalTemplate(source);
            if (!resource.open(QIODevice::ReadOnly) || !originalTemplate.open(QIODevice::ReadOnly)
                    || resource.readAll() != originalTemplate.readAll()) return 34;
            resource.close(); originalTemplate.close();
            plan.replacements[0].values["missing-placeholder"].text = "must fail";
            if (NativePresentationWriter::Write(output,templates,kind == "sw",selected,plan,error) || error.isEmpty()) return 6;
            written.open(QIODevice::ReadOnly); if (written.readAll() != original) return 7; written.close();
            plan.replacements[0].values.remove("missing-placeholder");
            // Exercise extension beyond the original fourteen-row appendix.
            PresentationTemplatePlan expanded;
            PresentationTemplateTable longTable = table;
            longTable.rows.clear();
            for (int row = 0; row < 16; ++row)
                longTable.rows.append(QStringList{QString("ROW-%1").arg(row), QString::number(row), QString::number(-row)});
            expanded.tables.append(longTable);
            if (!NativePresentationTemplate::Write(source, QDir(root).filePath(name + "-expanded.pptx"), expanded, error)) return 10;
            plan.tables[0].rows[0].append("extra-column");
            if (NativePresentationTemplate::Write(source, output + ".invalid", plan, error) || QFile::exists(output + ".invalid")) return 8;
            if (NativePresentationTemplate::Write(source, source, PresentationTemplatePlan(), error)) return 9;
            PresentationTemplatePlan invalid;
            invalid.deletedSlides = {kind == "cw" ? 40 : 107};
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 11;
            invalid.deletedSlides.clear();
            chart.png = "not PNG"; invalid.images.append(chart);
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 12;
            written.open(QIODevice::ReadOnly); if (written.readAll() != original) return 13; written.close();
            invalid.images.clear();
            PresentationTemplateCell cell;
            cell.slide = table.slide; cell.row = 500; cell.column = 1;
            cell.text = "must fail"; cell.fallbackColor = "0070C0";
            invalid.cells.append(cell);
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 14;
            invalid.cells[0].row = 1; invalid.cells[0].column = 500;
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 15;
            invalid.cells[0].column = 1; invalid.cells[0].fallbackColor = "invalid";
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 16;
            written.open(QIODevice::ReadOnly); if (written.readAll() != original) return 17; written.close();
            invalid.cells.clear();
            PresentationTemplateRowHeight height;
            height.slide = table.slide; height.height = 0;
            invalid.rowHeights.append(height);
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 18;
            invalid.rowHeights[0].height = 914400; invalid.rowHeights[0].table = 999;
            if (NativePresentationTemplate::Write(source, output, invalid, error)) return 19;
            written.open(QIODevice::ReadOnly); if (written.readAll() != original) return 20; written.close();
            QTextStream(stdout) << "PASS native template operations and atomic failures: " << name << endl;
        }
    return 0;
}

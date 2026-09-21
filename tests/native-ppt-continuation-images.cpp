#include "nativepresentationtemplate.h"
#include <QGuiApplication>
#include <QBuffer>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QTextStream>

int main(int argc, char** argv)
{
    QGuiApplication app(argc, argv);
    if (app.arguments().size() != 2) return 1;
    const QDir root(app.arguments()[1]);
    PresentationTemplatePlan plan;
    for (const auto color : {Qt::red, Qt::blue})
    {
        QImage bitmap(32, 32, QImage::Format_RGB32); bitmap.fill(color);
        PresentationTemplateImage image;
        QBuffer buffer(&image.png); buffer.open(QIODevice::WriteOnly);
        if (!bitmap.save(&buffer, "PNG")) return 2;
        image.name = color == Qt::red ? "red" : "blue";
        image.x = image.y = 914400; image.width = image.height = 914400;
        PresentationTemplatePlan::Continuation page;
        page.replaceImages = true; page.images.append(image);
        plan.continuations.append(page);
    }
    QString error;
    if (!NativePresentationTemplate::Write(root.filePath("blank.pptx"), root.filePath("result.pptx"), plan, error))
    { QTextStream(stderr) << error << endl; return 3; }
    QFile retained(root.filePath("retained.pptx"));
    if (!retained.open(QIODevice::WriteOnly) || retained.write("previous") != 8) return 4;
    retained.close();
    if (NativePresentationTemplate::Write(root.filePath("conflict.pptx"), retained.fileName(), plan, error)
            || !error.contains(QStringLiteral("PNG 内容类型冲突"))) return 5;
    if (!retained.open(QIODevice::ReadOnly) || retained.readAll() != "previous") return 6;
    QTextStream(stdout) << "PASS continuation-only images and atomic conflict failure" << endl;
    return 0;
}

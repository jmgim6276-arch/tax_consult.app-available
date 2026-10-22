#define main PdfWorkerMain
#include "../pdf-parser/main.cpp"
#undef main

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    QVector<TextGlyph> glyphs;
    const QString text = QStringLiteral("00负债合计");
    double x = 293;
    for (int i = 0; i < text.size(); ++i)
    {
        if (i == 2) x = 302;
        const double width = i < 2 ? 3.5 : 8;
        TextGlyph glyph{text[i], x, x + width, 700, 708};
        glyphs.append(glyph); x += width;
    }
    const auto segments = BuildSegments(glyphs);
    if (segments.size() != 1 || segments[0].text != text) return 1;
    const auto value = SegmentValue(segments[0]);
    const auto parts = value.value("parts").toArray();
    if (value.value("text").toString() != text || parts.size() != 2
        || parts[0].toObject().value("text").toString() != "00"
        || parts[0].toObject().value("right").toDouble() != 300
        || parts[1].toObject().value("left").toDouble() != 302
        || parts[1].toObject().value("text").toString() != QStringLiteral("负债合计")) return 2;
    QTextStream(stdout) << "PASS: positioned runs separate touching cells; V1 text/bounds preserved" << endl;
    return 0;
}

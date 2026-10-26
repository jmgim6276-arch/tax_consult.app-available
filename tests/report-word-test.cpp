#include <QtTest>
#include <QBuffer>
#include <QImage>
#include <QFile>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QXmlStreamReader>
#include <QtGui/private/qzipreader_p.h>
#include "reportwordwriter.h"
#include "integratedwordrenderer.h"

class ReportWordTest:public QObject {
    Q_OBJECT
    static QJsonObject Snapshot(const QJsonArray& blocks){
        return {{"schemaVersion",1},{"cover",QJsonObject{{"company",QStringLiteral("匿名测试")}}},
            {"sections",QJsonArray{QJsonObject{{"title",QStringLiteral("测试章节")},{"blocks",blocks}}}}};
    }
private slots:
    void nativePackagePreservesSpecialValues(){
        const QString text=QStringLiteral("零 0 负数 -12.50 前导零 00123 日期 2025-12-31 时间 00:00:00 <&> 引号\" 中文 😀");
        QJsonArray rows{QJsonArray{QJsonObject{{"text",text}}}};
        QByteArray output;QString error;
        QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","paragraph"},{"text",text}},QJsonObject{{"kind","table"},{"rows",rows}}}),output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
        QString joined;
        for(const auto& file:zip.fileInfoList())if(file.filePath.endsWith(".xml")||file.filePath.endsWith(".rels")){
            const QByteArray xml=zip.fileData(file.filePath);QXmlStreamReader reader(xml);
            while(!reader.atEnd()){reader.readNext();if(reader.isCharacters())joined+=reader.text().toString();}
            QVERIFY2(!reader.hasError(),qPrintable(file.filePath+reader.errorString()));
            QVERIFY(!xml.contains("TargetMode=\"External\""));
        }
        QVERIFY(joined.contains(text));QCOMPARE(joined.count(text),2);
        QVERIFY(zip.fileData("word/document.xml").contains(" TOC "));
        const QByteArray numbering=zip.fileData("word/numbering.xml");
        QVERIFY(!numbering.contains("lvlRestart"));QCOMPARE(numbering.count("<w:lvl "),9);
        QCOMPARE(zip.fileData("word/styles.xml").count("<w:ilvl "),9);
    }
    void rejectsUnsupportedOrInvalidContent_data(){
        QTest::addColumn<QJsonObject>("snapshot");
        QTest::newRow("unknown-block")<<Snapshot({QJsonObject{{"kind","unknown"}}});
        QTest::newRow("illegal-control")<<Snapshot({QJsonObject{{"kind","paragraph"},{"text",QString(QChar(0))}}});
        QTest::newRow("invalid-heading")<<Snapshot({QJsonObject{{"kind","heading"},{"level",10},{"text","x"}}});
        QTest::newRow("damaged-image")<<Snapshot({QJsonObject{{"kind","image"},{"png","aW52YWxpZA=="}}});
        QTest::newRow("invalid-schema")<<QJsonObject{{"schemaVersion",2}};
        QTest::newRow("invalid-table")<<Snapshot({QJsonObject{{"kind","table"},{"rows",QJsonArray{"bad-row"}}}});
        QJsonArray columns;for(int i=0;i<514;++i)columns.append(QJsonObject{{"text","x"}});
        QTest::newRow("too-wide")<<Snapshot({QJsonObject{{"kind","table"},{"rows",QJsonArray{columns}}}});
    }
    void rejectsUnsupportedOrInvalidContent(){
        QFETCH(QJsonObject,snapshot);QByteArray output;QString error;
        QVERIFY(!ReportWordWriter::Build(snapshot,output,error));QVERIFY(output.isEmpty());QVERIFY(!error.isEmpty());
    }
    void invalidBrowserAndCancellation(){
        const QByteArray previous=qgetenv("SYY_WORD_BROWSER_PATH");qputenv("SYY_WORD_BROWSER_PATH","Z:/absent/edge.exe");
        QByteArray output;QString error;
        QVERIFY(!IntegratedWordRenderer::Build("<html/>",output,error,[]{return true;}));QVERIFY(output.isEmpty());QVERIFY(error.contains("Edge"));
        qputenv("SYY_WORD_BROWSER_PATH",previous);
        QVERIFY(!IntegratedWordRenderer::Build("<html/>",output,error,[]{return false;}));QVERIFY(output.isEmpty());QVERIFY(error.contains(QStringLiteral("取消")));
    }
    void wrapperContextStatusAndNoticeAreNativeText(){
        QJsonObject snapshot=Snapshot({});snapshot["globalContext"]=QStringLiteral("制造业｜一般纳税人｜小微企业｜城区");
        snapshot["documentNotes"]=QJsonArray{QStringLiteral("不作为纳税申报或最终应缴税额凭证。")};
        auto section=snapshot["sections"].toArray()[0].toObject();section["status"]="partial";section["notice"]=QStringLiteral("完整读取 1 / 2 个文件。");snapshot["sections"]=QJsonArray{section};
        QByteArray output;QString error;QVERIFY2(ReportWordWriter::Build(snapshot,output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);const QString xml=QString::fromUtf8(zip.fileData("word/document.xml"));
        QVERIFY(xml.contains(snapshot["globalContext"].toString()));QCOMPARE(xml.count(QStringLiteral("部分资料已展示")),1);
        QCOMPARE(xml.count(section["notice"].toString()),1);QVERIFY(xml.contains(QStringLiteral("不作为纳税申报或最终应缴税额凭证。")));
        snapshot["globalContext"]=QString(QChar(0));QVERIFY(!ReportWordWriter::Build(snapshot,output,error));QVERIFY(output.isEmpty());
    }
    void cancellationStopsActualRenderer(){
        const QString source=QString::fromLocal8Bit(qgetenv("WORD_HTML_REFERENCE"));
        if(source.isEmpty())QSKIP("Actual browser cancellation requires a frozen anonymous WORD_HTML_REFERENCE");
        QFile file(source);QVERIFY(file.open(QIODevice::ReadOnly));QByteArray output;QString error;int checks=0;QElapsedTimer time;time.start();
        QVERIFY(!IntegratedWordRenderer::Build(QString::fromUtf8(file.readAll()),output,error,[&]{return ++checks<2;}));
        QVERIFY2(checks>=2,qPrintable(error));QVERIFY(output.isEmpty());QVERIFY(error.contains(QStringLiteral("取消")));QVERIFY(time.elapsed()<15000);
    }
};
QTEST_APPLESS_MAIN(ReportWordTest)
#include "report-word-test.moc"

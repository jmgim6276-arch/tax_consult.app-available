#if defined(_WIN32) && (!defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <QtTest>
#include <QBuffer>
#include <QCryptographicHash>
#include <QImage>
#include <QFile>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QXmlStreamReader>
#include <QTemporaryDir>
#include <QtGui/private/qzipreader_p.h>
#include "reportwordwriter.h"
#include "integratedwordrenderer.h"
#include "wordrenderjob.h"
#include "wordbinaryimages.h"
#include "wordexportopenpath.h"
#include "reportappendixlayout.h"
#include "wordinvoiceappendix.h"
#include "wordpackagestaging.h"

class ReportWordTest:public QObject {
    Q_OBJECT
    static QJsonObject Snapshot(const QJsonArray& blocks){
        return {{"schemaVersion",1},{"cover",QJsonObject{{"company",QStringLiteral("匿名测试")}}},
            {"sections",QJsonArray{QJsonObject{{"title",QStringLiteral("测试章节")},{"blocks",blocks}}}}};
    }
private slots:
    void invoiceAppendixRequiresExplicitChoiceForOversize(){
        using namespace WordInvoiceAppendix;
        const QJsonObject info{{"roles",QJsonArray{"invoice"}},
            {"invoice",QJsonObject{{"tables",QJsonArray{QJsonObject{{"rowCount",50001}}}}}}};
        QCOMPARE(Cells(info),qint64(50002*11));
        auto mixed=info;
        mixed["roles"]=QJsonArray{"profit","invoice"};
        QCOMPARE(Cells(mixed),qint64(0));
        QCOMPARE(Cells(QJsonObject()),qint64(0));
        Budget budget;
        QVERIFY(budget.include(80000));
        QVERIFY(budget.include(20000));
        QVERIFY(!budget.include(11));
        QVERIFY(budget.include(0));
        Budget large;
        QVERIFY(!large.include(Cells(info)));
        QVERIFY(large.include(80000));
    }
    void binaryImagesRequireExactFramingAndOrderedPngReferences(){
        QTemporaryDir dir;QVERIFY(dir.isValid());
        const auto path=dir.filePath("parts.dat"),doc=dir.filePath("out.docx");
        QImage image(16,16,QImage::Format_RGB32);image.fill(Qt::red);
        QByteArray png;QBuffer buffer(&png);QVERIFY(buffer.open(QIODevice::WriteOnly));QVERIFY(image.save(&buffer,"PNG"));
        QByteArray packet("SCMWP14\0",8);
        QDataStream data(&packet,QIODevice::Append);data.setByteOrder(QDataStream::LittleEndian);
        data<<quint32(2)<<quint32(1);data.writeRawData("{}",2);data<<quint32(png.size());data.writeRawData(png.constData(),png.size());
        auto write=[&](const QByteArray& bytes){QFile f(path);return f.open(QIODevice::WriteOnly|QIODevice::Truncate)&&f.write(bytes)==bytes.size();};
        QJsonObject metadata;
        for(const auto& bad:{packet.left(7),packet.left(12),packet.left(packet.size()-1),packet+"x"}){
            QVERIFY(write(bad));WordBinaryImages reader;QVERIFY(!reader.open(path,metadata));
        }
        QVERIFY(write(packet));WordBinaryImages reader;QVERIFY(reader.open(path,metadata));QCOMPARE(reader.count(),1);
        QCOMPARE(reader.png(0),png);QVERIFY(reader.png(-1).isEmpty());QVERIFY(reader.png(1).isEmpty());
        QString error;const QJsonObject block{{"kind","image"},{"pngPart",0}};
        QVERIFY2(ReportWordWriter::WriteFile(Snapshot({block}),doc,error,nullptr,&reader),qPrintable(error));
        for(const auto& invalid:{QJsonArray{},QJsonArray{block,block},QJsonArray{QJsonObject{{"kind","image"},{"pngPart",0.5}}},
                  QJsonArray{QJsonObject{{"kind","image"},{"pngPart",1}}},QJsonArray{QJsonObject{{"kind","image"},{"pngPart",0},{"png","unexpected"}}}}){
            QVERIFY(!ReportWordWriter::WriteFile(Snapshot(invalid),doc,error,nullptr,&reader));
        }
    }
    void readerPathKeepsTheSameFileOnLongAndShortDestinations(){
#ifdef Q_OS_WIN
        QTemporaryDir dir;QVERIFY(dir.isValid());
        QString folder=dir.path();
        for(int i=0;i<7;++i){
            if(i>0){folder=QDir(folder).filePath(QString(39,QLatin1Char('x')));QVERIFY(QDir().mkpath(folder));}
            const QString path=QDir(folder).filePath(QStringLiteral("中文 报告 #%&.docx"));
            QFile file(path);QVERIFY(file.open(QIODevice::WriteOnly));QVERIFY(file.write("test") == 4);file.close();
            bool offer=false;const auto openPath=WordExportOpenPath(path,offer);
            if(path.size()<MAX_PATH){QCOMPARE(openPath,path);QVERIFY(!offer);}
            else {QCOMPARE(offer,openPath==path);if(!offer)QVERIFY(openPath.size()<MAX_PATH);}
            QFile same(openPath);QVERIFY(same.open(QIODevice::ReadOnly));QCOMPARE(same.readAll(),QByteArray("test"));
        }
        QVERIFY(folder.size()>=MAX_PATH);
#endif
    }
    void shortOrChangingPackageCannotReplaceExistingFile(){
        class ShortSource:public QBuffer {
        public:
            qint64 size()const override{return QBuffer::size()+17;}
        } truncated;
        class GrowingSource:public QBuffer {
        public:
            qint64 size()const override{return QBuffer::size()+(pos()>0?1:0);}
        } growing;
        QTemporaryDir dir;QVERIFY(dir.isValid());
        const QString path=dir.filePath("report.docx");
        const QByteArray sentinel("existing report");
        QFile saved(path);QVERIFY(saved.open(QIODevice::WriteOnly));QCOMPARE(saved.write(sentinel),qint64(sentinel.size()));saved.close();
        QString error;
        for (QBuffer* input:{static_cast<QBuffer*>(&truncated),static_cast<QBuffer*>(&growing)}) {
            input->setData(QByteArray(70000,'x'));QVERIFY(input->open(QIODevice::ReadOnly));
            QVERIFY(!ReportWordWriter::SaveVerifiedPackage(*input,input->size(),path,error));
            QVERIFY(!error.isEmpty());QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),sentinel);saved.close();
        }
        QBuffer empty;QVERIFY(empty.open(QIODevice::ReadOnly));
        QVERIFY(!ReportWordWriter::SaveVerifiedPackage(empty,0,path,error));
#ifdef Q_OS_WIN
        const QString native=WordExportWindowsPath(path);
        HANDLE reader=CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),GENERIC_READ,FILE_SHARE_READ,
                                  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        QVERIFY(reader!=INVALID_HANDLE_VALUE);
        const bool replaced=ReportWordWriter::WriteFile(Snapshot({QJsonObject{{"kind","paragraph"},{"text","replacement"}}}),path,error);
        CloseHandle(reader);QVERIFY(!replaced);
        QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),sentinel);saved.close();
#endif
        QCOMPARE(QDir(dir.path()).entryList(QDir::Files|QDir::Hidden),QStringList{"report.docx"});
    }
    void fileWriterPublishesCompleteLargeTableAndPreservesItOnFailure(){
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path=dir.filePath(QStringLiteral("合成 报告.docx"));
        QJsonArray row, rows;
        for(int col=0;col<10;++col)row.append(QJsonObject{{"text",QString::number(col)}});
        for(int i=0;i<10000;++i)rows.append(row);
        auto snapshot=Snapshot({QJsonObject{{"kind","table"},{"rows",rows}}});
        QString error;
        WordPackageProof proof;
        QVERIFY2(ReportWordWriter::WriteFile(snapshot,path,error,&proof),qPrintable(error));
        QFile saved(path);
        QVERIFY(saved.open(QIODevice::ReadOnly));
        const QByteArray valid=saved.readAll();
        QCOMPARE(proof.bytes,qint64(valid.size()));
        QCOMPARE(proof.sha256,QCryptographicHash::hash(valid,QCryptographicHash::Sha256));
        saved.close();
        QBuffer buffer;
        buffer.setData(valid);
        QVERIFY(buffer.open(QIODevice::ReadOnly));
        QZipReader reader(&buffer);
        const QByteArray xml=reader.fileData("word/document.xml");
        QCOMPARE(xml.count("<w:tc>"),100000);
        QCOMPARE(xml.count("</w:tr>"),10000);
        QVERIFY(xml.endsWith("</w:document>"));
        snapshot["globalContext"]=QString(QChar(0));
        QVERIFY(!ReportWordWriter::WriteFile(snapshot,path,error));
        QVERIFY(saved.open(QIODevice::ReadOnly));
        QCOMPARE(saved.readAll(),valid);
        QCOMPARE(QDir(dir.path()).entryList(QDir::Files|QDir::Hidden),QStringList{QFileInfo(path).fileName()});
    }
    void cumulativeTablesAccountForEmptyCellsAndExtraHeaders(){
        QJsonArray row,rows;
        for(int col=0;col<10;++col)row.append(QJsonObject{{"text",QString::number(col)}});
        for(int i=0;i<9999;++i)rows.append(row);
        QJsonArray header=row;header.removeLast();
        const QJsonObject data{{"kind","table"},{"rows",rows}};
        const QJsonObject tail{{"kind","table"},{"rows",QJsonArray{header}}};
        QTemporaryDir root;QVERIFY(root.isValid());
        QString error;
        const auto file=root.filePath("exact.docx");
        QVERIFY2(ReportWordWriter::WriteFile(Snapshot({data,tail}),file,error),qPrintable(error));
        QZipReader reader(file);QCOMPARE(reader.fileData("word/document.xml").count("<w:tc>"),99999);
        const QJsonObject extra{{"kind","table"},{"rows",QJsonArray{QJsonArray{QJsonObject{},QJsonObject{}}}}};
        const auto overflow=root.filePath("overflow.docx");
        auto failure=WordExportDiagnostics::Ok;
        QVERIFY(!ReportWordWriter::WriteFile(Snapshot({data,tail,extra}),overflow,error,nullptr,nullptr,&failure));
        QCOMPARE(failure,WordExportDiagnostics::TableLimit);
        QVERIFY(!QFileInfo::exists(overflow));
    }
    void nineChaptersAndEditableEmptyWritingAreas(){
        auto snapshot=Snapshot({QJsonObject{{"kind","table"},{"writingArea",true},{"rows",QJsonArray{QJsonArray{QJsonObject{{"text",""}}}}}}});
        QJsonArray sections;for(int i=0;i<9;++i)sections.append(snapshot.value("sections").toArray().first());snapshot["sections"]=sections;
        QByteArray output;QString error;QVERIFY2(ReportWordWriter::Build(snapshot,output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);const QByteArray xml=zip.fileData("word/document.xml");
        QCOMPARE(xml.count("<w:tbl>"),9);QCOMPARE(xml.count("<w:trHeight w:val=\"2000\" w:hRule=\"atLeast\"/>"),9);
        sections.append(sections.first());snapshot["sections"]=sections;QVERIFY(!ReportWordWriter::Build(snapshot,output,error));
    }
    void appendixMetadataAndBlankTailStayWithData(){
        QJsonArray rows;
        for(int r=0;r<40;++r){QJsonArray row;row.append(QJsonObject{{"text",QString::number(r)}});
            row.append(QJsonObject{{"text",r==0?QString("A"):r==1?QStringLiteral("编制单位：匿名企业"):r==2?QStringLiteral("项目"):r>=37?QString():QString("item%1").arg(r)}});
            row.append(QJsonObject{{"text",r==0?QString("B"):r==2?QStringLiteral("本月金额"):r>=37?QString():QString("123.45")}});rows.append(row);}
        QByteArray output;QString error;
        QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","table"},{"sourceAppendix",true},{"rows",rows}}}),output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
        const QString xml=QString::fromUtf8(zip.fileData("word/document.xml"));
        const auto parts=xml.split("<w:tr>");QCOMPARE(parts.size(),41);
        for(int r:{0,1,2,36,37,38})QVERIFY(parts[r+1].section("</w:tr>",0,0).contains("<w:keepNext/>"));
        for(int r:{3,20,39})QVERIFY(!parts[r+1].section("</w:tr>",0,0).contains("<w:keepNext/>"));
        QCOMPARE(xml.count("<w:tblHeader/>"),1);QCOMPARE(xml.count("<w:tc>"),120);
        QCOMPARE(xml.count("<w:gridSpan w:val=\"2\"/>"),0);
        for(int r=3;r<37;++r)QCOMPARE(xml.count(">item"+QString::number(r)+"</w:t>"),1);
    }
    void appendixBusinessHeadersAndNumbers(){
        QJsonArray rows;
        const QList<QStringList> source={{"A","B","C","D"},{QStringLiteral("余额表"),"","",""},
            {QStringLiteral("科目编码"),QStringLiteral("科目名称"),QStringLiteral("期初余额"),""},
            {"","",QStringLiteral("借方金额"),QStringLiteral("贷方金额")},{"1001",QStringLiteral("现金"),"128126.29","-0.10"}};
        for(const auto& values:source){QJsonArray row;for(const auto& value:values)row.append(QJsonObject{{"text",value}});rows.append(row);}
        QCOMPARE(ReportAppendixLayout::HeaderRows(rows),4);
        const auto labels=ReportAppendixLayout::Labels(rows);
        QCOMPARE(labels[2].toObject().value("text").toString(),QStringLiteral("期初余额\n借方金额"));
        QVERIFY(!QJsonDocument(labels).toJson().contains(QStringLiteral("余额表").toUtf8()));
        const auto repeated=ReportAppendixLayout::RepeatHeaders(rows);
        QCOMPARE(repeated.size(),2);
        QCOMPARE(repeated[0].toArray()[3].toObject().value("text").toString(),QString());
        QCOMPARE(repeated[1].toArray()[3].toObject().value("text").toString(),QStringLiteral("贷方金额"));
        QJsonArray threeLevels;
        const QList<QStringList> levels={{"1",QStringLiteral("期初余额"),QStringLiteral("期初余额"),QStringLiteral("期末余额")},
            {"2",QStringLiteral("本期金额"),"",QStringLiteral("本期金额")},
            {"3",QStringLiteral("借方金额"),QStringLiteral("贷方金额"),QStringLiteral("借方金额")}};
        for(const auto& values:levels){QJsonArray row;for(const auto& value:values)row.append(QJsonObject{{"text",value}});threeLevels.append(row);}
        QCOMPARE(ReportAppendixLayout::RepeatHeaders(threeLevels).size(),3);
        auto middle=threeLevels[1].toArray();middle[2]=QJsonObject{{"text",QStringLiteral("本期金额")}};threeLevels[1]=middle;
        QCOMPARE(ReportAppendixLayout::RepeatHeaders(threeLevels).size(),1);
        QCOMPARE(ReportAppendixLayout::Number(128126.29),QString("128126.29"));
        QCOMPARE(ReportAppendixLayout::Number(-0.1),QString("-0.1"));
        for(double value:{128126.29,-0.1,0.0,123456789012345.67,0.000000123456789})
            QCOMPARE(ReportAppendixLayout::Number(value).toDouble(),value);
        QByteArray output;QString error;
        QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","table"},{"sourceAppendix",true},{"rows",rows}}}),output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
        const QString xml=QString::fromUtf8(zip.fileData("word/document.xml"));
        QCOMPARE(xml.count("<w:tblHeader/>"),1);QCOMPARE(xml.count("<w:tr>"),5);
        QCOMPARE(xml.count(">128126.29</w:t>"),1);
        QCOMPARE(xml.count(">-0.10</w:t>"),1);
        QJsonArray widthRows;
        for(int r=0;r<30;++r)widthRows.append(QJsonArray{QJsonObject{{"text",QString::number(r)}},QJsonObject{{"text",""}},QJsonObject{{"text","-128126.29"}}});
        const auto widths=ReportAppendixLayout::Widths(widthRows,3,14570);
        QCOMPARE(widths[0],600);QVERIFY(widths[1]<widths[2]);QCOMPARE(widths[0]+widths[1]+widths[2],14570);
        QJsonArray preserved=repeated;for(const auto& row:rows)preserved.append(row);
        QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","table"},{"sourceAppendix",true},{"repeatHeaderRows",2},{"rows",preserved}}}),output,error),qPrintable(error));
        QBuffer extra(&output);extra.open(QIODevice::ReadOnly);QZipReader extraZip(&extra);
        QCOMPARE(extraZip.fileData("word/document.xml").count("<w:tblHeader/>"),2);
    }
    void appendixKeepsAllColumnsAndRepeatsHeader(){
        QJsonArray rows;for(int r=0;r<40;++r){QJsonArray row;for(int c=0;c<11;++c)row.append(QJsonObject{{"text",QString("r%1c%2").arg(r).arg(c)}});rows.append(row);}
        QByteArray output;QString error;
        QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","table"},{"sourceAppendix",true},{"rows",rows}}}),output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
        const QString xml=QString::fromUtf8(zip.fileData("word/document.xml"));
        QCOMPARE(xml.count("<w:tbl>"),1);QCOMPARE(xml.count("<w:gridCol "),11);
        QCOMPARE(xml.count("<w:tr>"),40);QCOMPARE(xml.count("<w:tblHeader/>"),1);
        QVERIFY(!xml.contains("w:orient=\"landscape\""));QVERIFY(!xml.contains(QStringLiteral("原表列组")));
        QCOMPARE(xml.count("<w:pgSz w:w=\"11906\" w:h=\"16838\" w:orient=\"portrait\"/>"),2);
        for(int r=0;r<40;++r)for(int c=0;c<11;++c)QCOMPARE(xml.count(">"+QString("r%1c%2").arg(r).arg(c)+"</w:t>"),1);
        QVERIFY(xml.contains("<w:gridCol w:w=\"600\"/>"));
    }
    void portraitMetadataNeverConsumesNonemptyCells(){
        QJsonArray rows{QJsonArray{QJsonObject{{"text",QStringLiteral("序号")}},QJsonObject{{"text","A"}},QJsonObject{{"text","B"}}},
            QJsonArray{QJsonObject{{"text","1"}},QJsonObject{{"text",QStringLiteral("编制单位：测试")}},QJsonObject{{"text",""}}}};
        QVERIFY(ReportAppendixLayout::PortraitMetadataRow(rows,1,1));
        for(const auto& title:QStringList{QStringLiteral("余额表"),QStringLiteral("账套名称:匿名账套")}){
            auto modified=rows;auto row=modified[1].toArray();row[1]=QJsonObject{{"text",title}};modified[1]=row;
            QVERIFY(ReportAppendixLayout::PortraitMetadataRow(modified,1,1));
            row[2]=QJsonObject{{"text","0"}};modified[1]=row;
            QVERIFY(!ReportAppendixLayout::PortraitMetadataRow(modified,1,1));
        }
        for(const auto& protectedCell:QList<QJsonObject>{QJsonObject{{"text","0"}},QJsonObject{{"text"," "}},QJsonObject{{"formula","=1"}},QJsonObject{{"runs",QJsonArray{QJsonObject{{"text","value"}}}}}}){
            auto modified=rows;auto row=modified[1].toArray();row[2]=protectedCell;modified[1]=row;
            QVERIFY(!ReportAppendixLayout::PortraitMetadataRow(modified,1,1));
        }
        QVERIFY(!ReportAppendixLayout::PortraitMetadataRow(rows,1,2));
        auto row=rows[1].toArray();row[1]=QJsonObject{{"text",QStringLiteral("普通业务记录")}};rows[1]=row;
        QVERIFY(!ReportAppendixLayout::PortraitMetadataRow(rows,1,1));
    }
    void portraitReservesAmountWidthWithoutLosingColumns(){
        QJsonArray rows;
        for(int r=0;r<30;++r){QJsonArray row;for(int c=0;c<12;++c)
            row.append(QJsonObject{{"text",c==0?QString::number(r):c==3?(r==20?QString("-12345678.90"):QString("1.00")):c==1?QStringLiteral("较长科目名称用于验证分配列宽"):QString()}});
            rows.append(row);
        }
        const auto widths=ReportAppendixLayout::PortraitWidths(rows,12,9638);
        QCOMPARE(widths.size(),12);int total=0;for(int width:widths){QVERIFY(width>0);total+=width;}QCOMPARE(total,9638);
        QVERIFY(widths[3]>=1173);
    }
    void portraitProfileWithLongerDataRowKeepsExtraColumn(){
        const QStringList labels={QStringLiteral("序号"),QStringLiteral("发票代码"),QStringLiteral("发票号码"),QStringLiteral("数电发票号码"),QStringLiteral("购方识别号"),QStringLiteral("购买方名称"),QStringLiteral("开票日期"),QStringLiteral("金额"),QStringLiteral("税额"),QStringLiteral("价税合计"),QStringLiteral("发票风险等级")};
        QJsonArray header,row;for(const auto& label:labels){header.append(QJsonObject{{"text",label}});row.append(QJsonObject{{"text","0"}});}row.append(QJsonObject{{"text","EXTRA-COLUMN"}});
        const QJsonArray rows{header,row};const auto widths=ReportAppendixLayout::PortraitWidths(rows,12,9638);QCOMPARE(widths.size(),12);
        QByteArray output;QString error;QVERIFY2(ReportWordWriter::Build(Snapshot({QJsonObject{{"kind","table"},{"sourceAppendix",true},{"rows",rows}}}),output,error),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);const auto xml=zip.fileData("word/document.xml");
        QCOMPARE(xml.count("<w:gridCol "),12);QCOMPARE(xml.count("<w:tc>"),24);QCOMPARE(xml.count(">EXTRA-COLUMN</w:t>"),1);
    }
    void sourceCardLabelsStayWithTheirContent(){
        const QString health=QStringLiteral("<div class='flex flex-col'><div class='flex items-center mb-2'><span class='text-green-500 font-medium'>税负率指标</span></div><p>维度说明内容。</p></div><p>独立说明。</p>");
        const QString tax=QStringLiteral("<div class='stat-card'><p>营业成本变动率</p><p>+11.11%</p><p>上期: 4.50万元 → 本期: 5.00万元</p></div><p>下一段内容。</p><ul><li class='flex'><span class='rounded-full' style='display:block;width:100px;height:60px'>1</span><p>需核查的完整说明。</p></li></ul>");
        QString html="<html><head></head><body><header class='cover'><h1>Test</h1><p class='company'>Anonymous</p><p class='cover-foot'>Test</p></header><main>";
        for(const auto& pair:QList<QPair<QString,QString>>{{"health",health},{"tax",tax}}){
            html+="<section class='chapter' data-report-key='"+pair.first+"' data-status='ready'><div class='chapter-head'><h2>测试</h2></div><p class='context'>Test</p><iframe srcdoc=\""+("<html><body>"+pair.second+"</body></html>").toHtmlEscaped()+"\"></iframe></section>";
        }
        QFile outline(":/report-center/outline.js");QVERIFY(outline.open(QIODevice::ReadOnly));
        html+="</main><script>"+QString::fromUtf8(outline.readAll())+"</script></body></html>";
        QByteArray output;QString error;QJsonObject snapshot;
        QVERIFY2(IntegratedWordRenderer::Build(html,output,error,[]{return true;},nullptr,&snapshot),qPrintable(error));
        const auto sections=snapshot["sections"].toArray();QCOMPARE(sections.size(),2);
        const auto healthBlocks=sections[0].toObject()["blocks"].toArray();QCOMPARE(healthBlocks.size(),3);
        QCOMPARE(healthBlocks[0].toObject()["role"].toString(),QString("lead-in"));
        QVERIFY(healthBlocks[1].toObject()["role"].toString()!="lead-in");
        const auto taxBlocks=sections[1].toObject()["blocks"].toArray();QCOMPARE(taxBlocks.size(),5);
        QCOMPARE(taxBlocks[0].toObject()["role"].toString(),QString("lead-in"));
        QCOMPARE(taxBlocks[1].toObject()["role"].toString(),QString("lead-in"));
        QVERIFY(taxBlocks[2].toObject()["role"].toString()!="lead-in");
        QCOMPARE(taxBlocks[4].toObject()["text"].toString(),QStringLiteral("1. 需核查的完整说明。"));
        QCOMPARE(taxBlocks[4].toObject()["role"].toString(),QString("list-item"));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
        const QString xml=QString::fromUtf8(zip.fileData("word/document.xml"));
        for(const QString& text:QStringList{QStringLiteral("税负率指标"),QStringLiteral("营业成本变动率"),"+11.11%"}){
            const int pos=xml.indexOf(text);QVERIFY(pos>=0);const int start=xml.lastIndexOf("<w:p>",pos);
            QVERIFY(xml.mid(start,pos-start).contains("<w:keepNext/>"));
            QCOMPARE(xml.count(text),1);
        }
        QVERIFY(xml.contains(QStringLiteral("上期: 4.50万元 → 本期: 5.00万元")));
    }
    void ownedProcessStartupFailureIsReaped(){
        QProcess process;WordRenderJob job(process);QString error;QVERIFY2(job.Prepare(error),qPrintable(error));
        process.start("Z:/missing-word-renderer.exe");QVERIFY(!process.waitForStarted(5000));
        QVERIFY(job.Stop());QCOMPARE(process.state(),QProcess::NotRunning);
    }
    void stoppedRootCannotJoinAndIsReaped(){
#ifdef Q_OS_WIN
        QProcess process;WordRenderJob job(process);QString error;QVERIFY(job.Prepare(error));
        process.start(QDir(QString::fromLocal8Bit(qgetenv("SystemRoot"))).filePath("System32/cmd.exe"),{"/c","exit","0"});
        QVERIFY(process.waitForStarted(5000));const auto native=process.pid();QVERIFY(native);
        QVERIFY(TerminateProcess(native->hProcess,1));QCOMPARE(WaitForSingleObject(native->hProcess,5000),DWORD(WAIT_OBJECT_0));
        QVERIFY(!job.AttachAndResume(error));QVERIFY(!error.isEmpty());QVERIFY(job.Stop());QCOMPARE(process.state(),QProcess::NotRunning);
#else
        QSKIP("Windows-specific ownership failure gate");
#endif
    }
    void nativeAppendixBypassesHtmlTables(){
        const QString html=QStringLiteral("<html><head></head><body><header class='cover'><h1>综合报告</h1><p class='company'>匿名合成</p><dl></dl><p class='cover-foot'>合成说明</p></header><main><section class='chapter' data-report-key='appendix' data-status='ready'><div class='chapter-head'><h2>一、附件</h2><span>已生成</span></div><p class='context'>合成期间</p><iframe srcdoc=\"&lt;html&gt;&lt;body&gt;&lt;table&gt;&lt;tr&gt;&lt;td&gt;HTML中转哨兵&lt;/td&gt;&lt;/tr&gt;&lt;/table&gt;&lt;/body&gt;&lt;/html&gt;\"></iframe></section></main><footer><p>合成声明</p></footer><script>document.documentElement.dataset.integratedReportReady='true';</script></body></html>");
        QJsonArray row{QJsonObject{{"text",QStringLiteral("原表业务文字格式：保留")}},QJsonObject{{"text","0"}},QJsonObject{{"text","-12.50"}},QJsonObject{{"text","001234"}},QJsonObject{{"text","00:00:00"}}};
        QJsonArray blocks{QJsonObject{{"kind","table"},{"rows",QJsonArray{row}}}};const QJsonArray frozen=blocks;int calls=0;
        QByteArray output;QString error;QJsonObject snapshot;
        QVERIFY2(IntegratedWordRenderer::Build(html,output,error,[&]{if(++calls==2)blocks.append(QJsonObject{{"kind","paragraph"},{"text","later-mutable-state"}});return true;},nullptr,&snapshot,&blocks),qPrintable(error));
        QBuffer buffer(&output);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);const QByteArray xml=zip.fileData("word/document.xml");
        QVERIFY(!xml.contains(QStringLiteral("HTML中转哨兵").toUtf8()));
        QVERIFY(xml.contains(QStringLiteral("原表业务文字格式：保留").toUtf8()));QVERIFY(xml.contains("001234"));QVERIFY(xml.contains("00:00:00"));
        QVERIFY(!xml.contains("later-mutable-state"));QVERIFY(calls>=2);
        QCOMPARE(snapshot["sections"].toArray().first().toObject()["blocks"].toArray(),frozen);
        QVERIFY(snapshot["audit"].toObject()["nativeAppendixDirect"].toBool());
    }
    void packageClassifiesRejectedInputAndPreservesExistingFiles(){
        using namespace WordExportDiagnostics;
        QTemporaryDir dir;QVERIFY(dir.isValid());
        const auto path=dir.filePath("ready.docx");
        auto classify=[&](const QJsonObject& data, Error expected){
            Error status=InvalidPackage;QString message;
            QVERIFY(!ReportWordWriter::WriteFile(data,path,message,nullptr,nullptr,&status));
            QCOMPARE(status,expected);QVERIFY(!QFileInfo::exists(path));
        };
        classify(QJsonObject(),SnapshotSchema);
        classify(Snapshot({QJsonObject{{"kind","paragraph"},{"text",QString(QChar(0))}}}),TextInvalid);
        classify(Snapshot({QJsonObject{{"kind","image"},{"png","aW52YWxpZA=="}}}),ImageInvalid);
        QJsonArray row;for(int i=0;i<514;++i)row.append(QJsonObject{{"text","x"}});
        classify(Snapshot({QJsonObject{{"kind","table"},{"rows",QJsonArray{row}}}}),TableLimit);
        auto data=Snapshot({});QJsonArray sections;
        for(int n=0;n<9;++n)sections.append(data.value("sections").toArray().first());
        data["sections"]=sections;
        QByteArray bytes;QString error;QVERIFY(ReportWordWriter::Build(data,bytes,error));
        sections.append(sections.first());data["sections"]=sections;
        classify(data,SectionLimit);
        auto invalid=Snapshot({});invalid["cover"]=QJsonObject{{"company",QString("id")+QChar(0xfffe)}};
        classify(invalid,CoverTextInvalid);
        invalid=Snapshot({});invalid["documentNotes"]=QJsonArray{QString("note")+QChar(0)};
        classify(invalid,ContextTextInvalid);
        classify(Snapshot({QJsonObject{{"kind","image"},{"alt",QString("alt")+QChar(11)}}}),TextInvalid);
        QCOMPARE(QDir(dir.path()).entryList(QDir::Files|QDir::Hidden).size(),0);
    }
    void scratchRetriesOnlySharingWithOneBudget(){
#ifdef Q_OS_WIN
        using namespace WordExportDiagnostics;
        WordPackageStaging::RetryBudget budget;
        QElapsedTimer time;time.start();int attempts=0;
        QCOMPARE(budget.run(XmlCreate,[&]{++attempts;SetLastError(ERROR_ACCESS_DENIED);return false;}),PackageDenied);
        QCOMPARE(budget.run(XmlCreate,[&]{++attempts;SetLastError(ERROR_DISK_FULL);return false;}),PackageDiskFull);
        QCOMPARE(attempts,2);
        QCOMPARE(budget.run(XmlCreate,[&]{if(time.elapsed()>=600)return true; SetLastError(ERROR_SHARING_VIOLATION);return false;}),Ok);
        QElapsedTimer second;second.start();
        QCOMPARE(budget.run(ZipReopen,[&]{if(second.elapsed()>=2000)return true;SetLastError(ERROR_LOCK_VIOLATION);return false;}),Ok);
        QCOMPARE(budget.run(ZipReopen,[]{SetLastError(ERROR_LOCK_VIOLATION);return false;}),PackageLock);
        QVERIFY(time.elapsed()>=2900&&time.elapsed()<5000);
        attempts=0;
        QCOMPARE(budget.run(TempRename,[&]{++attempts;SetLastError(ERROR_SHARING_VIOLATION);return false;}),PackageSharing);
        QCOMPARE(attempts,1);
#else
        QSKIP("Windows sharing modes");
#endif
    }
    void displayBreaksPreserveTextWithoutChangingTheSnapshot(){
        const QString value=QStringLiteral("股权A")+QChar(11)+QStringLiteral("甲")+QChar(12)+QStringLiteral("乙");
        auto input=Snapshot({QJsonObject{{"kind","paragraph"},{"text",value}}});
        const QJsonObject date{{"label","date"},{"value",QString("yyyy")+QChar(11)+"MM-dd"}};
        input["cover"]=QJsonObject{{"title",QString("title")+QChar(11)+"B"},
            {"company",QString("company")+QChar(12)+"A"},{"fields",QJsonArray{date}}};
        input["globalContext"]=QString("context")+QChar(11)+"C";
        input["documentNotes"]=QJsonArray{QString("note")+QChar(11)+"D"};
        const auto before=QJsonDocument(input).toJson();
        QByteArray bytes;QString error;
        QVERIFY2(ReportWordWriter::Build(input,bytes,error),qPrintable(error));
        QBuffer buffer(&bytes);QVERIFY(buffer.open(QIODevice::ReadOnly));
        QZipReader archive(&buffer);
        const auto xml=archive.fileData("word/document.xml");
        QVERIFY(xml.contains(QStringLiteral("股权A").toUtf8()));
        QVERIFY(xml.contains(QStringLiteral("甲").toUtf8()));
        QVERIFY(xml.contains(QStringLiteral("乙").toUtf8()));
        QVERIFY(xml.count("<w:br/>")>=7);
        QVERIFY(xml.contains("company")&&xml.contains("MM-dd")&&xml.contains("context"));
        QVERIFY(!xml.contains(char(11))&&!xml.contains(char(12)));
        QCOMPARE(QJsonDocument(input).toJson(),before);
        QXmlStreamReader reader(xml);while(!reader.atEnd())reader.readNext();
        QVERIFY(!reader.hasError());
    }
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
        const QString html=QString::fromUtf8(file.readAll());
        for(int attempt=0;attempt<3;++attempt){
            checks=0;time.restart();
            QVERIFY(!IntegratedWordRenderer::Build(html,output,error,[&]{return ++checks<2;}));
            QVERIFY2(checks>=2,qPrintable(error));QVERIFY(output.isEmpty());QVERIFY(error.contains(QStringLiteral("取消")));QVERIFY(time.elapsed()<15000);
        }
    }
};
QTEST_APPLESS_MAIN(ReportWordTest)
#include "report-word-test.moc"

#include <QtTest>
#include <QBuffer>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QDomDocument>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QTreeWidget>
#include <QXmlStreamReader>
#include <QtGui/private/qzipreader_p.h>
#include "contracttemplate.h"
#include "dialogs/contracttemplatedialog.h"
#include "libraryworkspace.h"
#include "smarttaxworkspace.h"
#include "workauthorization.h"

namespace {
QByteArray Bytes(const QString& path){QFile f(path);if(!f.open(QIODevice::ReadOnly))return {};return f.readAll();}
QStringList Paragraphs(const QByteArray& xml){
    QXmlStreamReader reader(xml);QStringList result;
    while(!reader.atEnd()){
        reader.readNext();
        if(reader.isStartElement() && reader.qualifiedName()=="w:p")result<<QString();
        if(reader.isStartElement() && reader.qualifiedName()=="w:t" && !result.isEmpty())result.last()+=reader.readElementText();
    }
    return result;
}
QString ExampleValue(const QString& label){
    if(label.endsWith(QStringLiteral("年")))return "2026";
    if(label.endsWith(QStringLiteral("月")))return "9";
    if(label.endsWith(QStringLiteral("日")))return "22";
    if(label.contains(QStringLiteral("金额")) || label.contains(QStringLiteral("总价")) || label.contains(QStringLiteral("单价")) || label.contains(QStringLiteral("（元）")))return label.contains(QStringLiteral("大写"))?QStringLiteral("壹仟元整"):"1000.00";
    if(label.contains(QStringLiteral("比例")) || label.contains(QStringLiteral("月数")) || label.contains(QStringLiteral("天数")) || label.contains(QStringLiteral("数量")))return "1";
    return QStringLiteral("合成填写 & <核对>");
}
void FillTable(QTableWidget* fields){for(int row=0;row<fields->rowCount();++row)fields->item(row,1)->setText(ExampleValue(fields->item(row,0)->text()));}
}

class ContractTemplateTest:public QObject
{
    Q_OBJECT
    QString m_root;
    QTemporaryDir m_library;
    QByteArray m_previousLibrary;
private slots:
    void initTestCase(){
        m_root=QString::fromLocal8Bit(qgetenv("SYY_CONTRACT_TEMPLATE_ROOT"));
        QVERIFY2(!m_root.isEmpty(),"Set SYY_CONTRACT_TEMPLATE_ROOT to the nine original template packages.");
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QVERIFY(QFile::copy(QDir(m_root).filePath("singlesj.zip"),m_library.filePath("singlesj.docx")));
        QJsonObject entry{{"id","synthetic-receipt"},{"title",QStringLiteral("收据")},{"collection","contracts"},{"group",QStringLiteral("合成模板")},{"category",QStringLiteral("测试")},{"path","singlesj.docx"},{"format","DOCX"},{"status","ready"},{"scenarios",QJsonArray{"salary"}}};
        QFile index(m_library.filePath("index.json"));QVERIFY(index.open(QIODevice::WriteOnly));index.write(QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",QJsonArray{entry}}}).toJson());index.close();
        m_previousLibrary=qgetenv("SYY_LIBRARY_PATH");qputenv("SYY_LIBRARY_PATH",m_library.path().toLocal8Bit());
    }
    void splitRunsAndNumberedPositions(){
        const QByteArray xml="<w:document xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\"><w:body><w:p><w:r><w:rPr><w:b/></w:rPr><w:t>Header $VA</w:t></w:r><w:r><w:t>LUE1 / $VALUE10 / $VALUE1</w:t></w:r></w:p><w:p><w:r><w:t>$VALUE45</w:t></w:r></w:p><w:p><w:r><w:t>3. next paragraph</w:t></w:r></w:p></w:body></w:document>";
        QByteArray output;QStringList paragraphs;QString error;
        QMap<QString,QString> values{{"$VALUE1",QStringLiteral("中文 & < > \" \"")},{"$VALUE10","ten"},{"$VALUE45",""}};
        QVERIFY2(ContractTemplate::FillXml(xml,values,output,paragraphs,error),qPrintable(error));
        QCOMPARE(Paragraphs(output),QStringList({"Header "+values["$VALUE1"]+" / ten / "+values["$VALUE1"],"","3. next paragraph"}));
        QVERIFY(output.contains("<w:rPr><w:b/></w:rPr>"));QVERIFY(output.contains("xml:space=\"preserve\""));
        values.remove("$VALUE10");QVERIFY(!ContractTemplate::FillXml(xml,values,output,paragraphs,error));QVERIFY(output.isEmpty());
        values["$VALUE10"]="$VALUE1";QVERIFY(!ContractTemplate::FillXml(xml,values,output,paragraphs,error));
        values["$VALUE10"]=QString(2001,'x');QVERIFY(!ContractTemplate::FillXml(xml,values,output,paragraphs,error));
        values["$VALUE10"]=QString(QChar(0));QVERIFY(!ContractTemplate::FillXml(xml,values,output,paragraphs,error));
        QVERIFY(!ContractTemplate::FillXml("<!DOCTYPE x [<!ENTITY e SYSTEM 'file:///private'>]><x>&e;</x>",{},output,paragraphs,error));
    }
    void originalNineTemplates(){
        QFile config(":/contracts/templates.json");QVERIFY(config.open(QIODevice::ReadOnly));const auto definitions=QJsonDocument::fromJson(config.readAll()).array();QCOMPARE(definitions.size(),9);
        int fields=0;QTemporaryDir outputDirectory;QVERIFY(outputDirectory.isValid());
        const auto captureRoot=QString::fromLocal8Bit(qgetenv("SYY_CONTRACT_OUTPUT_DIR"));if(!captureRoot.isEmpty())QVERIFY(QDir().mkpath(captureRoot));
        for(const auto& value:definitions){
            const auto row=value.toObject();const auto id=row["id"].toString();const auto path=QDir(m_root).filePath(id+".zip");const auto before=Bytes(path);
            ContractTemplate document;QString error;QVERIFY2(document.Load(path,error),qPrintable(id+": "+error));fields+=document.Fields().size();
            QVERIFY(document.Title().contains(QRegularExpression(QStringLiteral("[一-龥]"))));
            QMap<QString,QString> values;for(const auto& field:document.Fields()){QVERIFY(field.label.contains(QRegularExpression(QStringLiteral("[一-龥]"))));QVERIFY(!field.label.contains("??"));QVERIFY(!field.context.isEmpty());values[field.id]=ExampleValue(field.label);}
            QByteArray filled;QStringList preview;QVERIFY2(document.Fill(values,filled,preview,error),qPrintable(id+": "+error));
            QBuffer sourceBuffer,outputBuffer;sourceBuffer.setData(before);outputBuffer.setData(filled);sourceBuffer.open(QIODevice::ReadOnly);outputBuffer.open(QIODevice::ReadOnly);QZipReader source(&sourceBuffer),result(&outputBuffer);
            int sourceFiles=0,resultFiles=0;for(const auto& entry:result.fileInfoList())if(entry.isFile)++resultFiles;
            for(const auto& entry:source.fileInfoList())if(entry.isFile){++sourceFiles;if(entry.filePath!="word/document.xml")QCOMPARE(result.fileData(entry.filePath),source.fileData(entry.filePath));}
            QCOMPARE(resultFiles,sourceFiles);
            auto expected=Paragraphs(source.fileData("word/document.xml"));
            for(auto& paragraph:expected){const auto original=paragraph;QRegularExpression pattern("\\$VALUE[0-9]+");auto matches=pattern.globalMatch(original);QList<QRegularExpressionMatch> positions;while(matches.hasNext())positions<<matches.next();for(int i=positions.size()-1;i>=0;--i){const auto match=positions[i];paragraph.replace(match.capturedStart(),match.capturedLength(),values[match.captured()]);}}
            QCOMPARE(Paragraphs(result.fileData("word/document.xml")),expected);QCOMPARE(preview,expected);
            const auto saved=outputDirectory.filePath(id+".docx");QVERIFY2(document.Save(filled,saved,m_root,error),qPrintable(error));QCOMPARE(Bytes(saved),filled);QCOMPARE(Bytes(path),before);
            QVERIFY(!document.Save(filled,QDir(m_root).filePath("should-not-exist.docx"),m_root,error));
            if(!captureRoot.isEmpty())QVERIFY(document.Save(filled,QDir(captureRoot).filePath(id+".docx"),m_root,error));
        }
        QCOMPARE(fields,314);
    }
    void fillingPreviewAndSave(){
        ContractTemplateDialog dialog(m_library.filePath("singlesj.docx"),m_library.path(),nullptr);dialog.show();
        auto fields=dialog.findChild<QTableWidget*>("contractFields");auto save=dialog.findChild<QPushButton*>("contractSave");
        QCOMPARE(fields->rowCount(),15);QVERIFY(!dialog.Preview());QVERIFY(!save->isEnabled());FillTable(fields);
        fields->item(0,1)->setText(QStringLiteral("合成单位长名称").repeated(20));
        fields->item(9,1)->setText(QString());QVERIFY(!dialog.Preview());fields->item(9,2)->setCheckState(Qt::Checked);
        QVERIFY(dialog.Preview());QVERIFY(save->isEnabled());
        QTemporaryDir output;QString error;const auto path=output.filePath("receipt.docx");QVERIFY(dialog.SaveTo(path,error));
        const auto saved=Bytes(path);QVERIFY(!saved.isEmpty());QVERIFY(!dialog.SaveTo(m_library.filePath("singlesj.docx"),error));
        const auto sampleDirectory=QString::fromLocal8Bit(qgetenv("SYY_CONTRACT_OUTPUT_DIR"));if(!sampleDirectory.isEmpty())QVERIFY(dialog.SaveTo(QDir(sampleDirectory).filePath("long-receipt.docx"),error));
        fields->item(0,1)->setText(QStringLiteral("已修改"));QVERIFY(!save->isEnabled());QVERIFY(!dialog.SaveTo(path,error));QCOMPARE(Bytes(path),saved);
        QVERIFY(dialog.Preview());
        for(const QSize size:{QSize(960,740),QSize(740,600)}){dialog.resize(size);QTest::qWait(30);QCOMPARE(dialog.size(),size);QVERIFY(dialog.rect().contains(save->mapTo(&dialog,QPoint())));if(qEnvironmentVariableIsSet("SYY_CAPTURE_CONTRACT")){QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/contract-editor-%1.png").arg(size.width())));}}
        dialog.Clear();QVERIFY(fields->item(0,1)->text().isEmpty());QVERIFY(!save->isEnabled());
    }
    void evictedEditorRestoresFieldsOnly()
    {
        QWidget owner;
        ContractDialogCache pool;
        WorkAuthorization authorization(false);
        const QStringList ids{ "singlesj", "ldht", "lwht" };
        QStringList paths;
        for (const auto& id : ids) {
            const QString path = m_library.filePath(id + "-cache.docx");
            QVERIFY(QFile::copy(QDir(m_root).filePath(id + ".zip"), path));
            paths.append(path);
        }
        for (int i = 0; i < 90; ++i) {
            const int page = i % paths.size();
            QString previous;
            bool blank = false;
            bool cleanPreview = false;
            QTimer::singleShot(0, &owner, [&] {
                auto* editor = qobject_cast<ContractTemplateDialog*>(QApplication::activeModalWidget());
                if (!editor) return;
                auto* fields = editor->findChild<QTableWidget*>("contractFields");
                if (fields && fields->rowCount() > 1) {
                    previous = fields->item(0, 1)->text();
                    blank = fields->item(1, 2)->checkState() == Qt::Checked;
                    cleanPreview = editor->findChild<QPlainTextEdit*>("contractPreview")->toPlainText().isEmpty();
                    fields->item(0, 1)->setText(ids.at(page));
                    fields->item(1, 2)->setCheckState(Qt::Checked);
                }
                editor->reject();
            });
            pool.Open(paths.at(page), m_library.path(), &authorization, &owner);
            QVERIFY(cleanPreview);
            QCOMPARE(previous, i < paths.size() ? QString() : ids.at(page));
            QCOMPARE(blank, i >= paths.size());
            QVERIFY(owner.findChildren<ContractTemplateDialog*>().size() <= 2);
        }
    }
    void entryContinuityAndRevocation(){
        LibraryWorkspace library("contracts");library.show();auto files=library.findChild<QTreeWidget*>("libraryFiles");QVERIFY(files);QVERIFY(files->topLevelItemCount()>0);files->setCurrentItem(files->topLevelItem(0));
        auto fill=library.findChild<QPushButton*>("libraryFillTemplate");QVERIFY(fill->isEnabled());
        QTimer::singleShot(30,[&library](){auto dialog=library.findChild<ContractTemplateDialog*>();QVERIFY(dialog);auto fields=dialog->findChild<QTableWidget*>("contractFields");fields->item(0,1)->setText(QStringLiteral("保留填写"));dialog->reject();});fill->click();
        QTimer::singleShot(30,[&library](){auto dialog=library.findChild<ContractTemplateDialog*>();QCOMPARE(dialog->findChild<QTableWidget*>("contractFields")->item(0,1)->text(),QStringLiteral("保留填写"));dialog->reject();});fill->click();
        SmartTaxWorkspace smart;QVERIFY(smart.OpenScenario("salary"));auto gross=smart.findChild<QLineEdit*>("smartTaxInput_salary");QVERIFY(gross);gross->setText("12000");
        auto action=smart.findChild<QPushButton*>("smartTaxFillTemplate");QVERIFY(action);
        for(const char* name:{"smartTaxInput_social","smartTaxInput_fund","smartTaxInput_special"})smart.findChild<QLineEdit*>(name)->setText("0");
        QVERIFY(QMetaObject::invokeMethod(&smart,"Calculate",Qt::DirectConnection));QTRY_VERIFY(!smart.ResultHtml().isEmpty());
        const auto previous=smart.ResultHtml();QTimer::singleShot(30,[&smart](){auto dialog=smart.findChild<ContractTemplateDialog*>();QVERIFY(dialog);dialog->reject();});action->click();QCOMPARE(gross->text(),QString("12000"));QCOMPARE(smart.ResultHtml(),previous);
        WorkAuthorization authorization;authorization.Grant({"contract-library"},60000);
        ContractTemplateDialog secured(m_library.filePath("singlesj.docx"),m_library.path(),&authorization);secured.show();auto fields=secured.findChild<QTableWidget*>("contractFields");FillTable(fields);QVERIFY(secured.Preview());authorization.Deny();QTRY_VERIFY(!secured.isVisible());QVERIFY(fields->item(0,1)->text().isEmpty());QVERIFY(secured.findChild<QPlainTextEdit*>("contractPreview")->toPlainText().isEmpty());
    }
    void missingAndChangedSource(){
        ContractTemplate missing;QString error;QVERIFY(!missing.Load(m_library.filePath("missing.docx"),error));
        QTemporaryDir source;const auto path=source.filePath("copy.docx");QVERIFY(QFile::copy(m_library.filePath("singlesj.docx"),path));
        ContractTemplate document;QVERIFY(document.Load(path,error));QMap<QString,QString> values;for(const auto& field:document.Fields())values[field.id]="";
        QByteArray package;QStringList text;QVERIFY(document.Fill(values,package,text,error));QFile change(path);QVERIFY(change.open(QIODevice::WriteOnly|QIODevice::Append));change.write("changed");change.close();
        QTemporaryDir output;QVERIFY(!document.Save(package,output.filePath("out.docx"),source.path(),error));QVERIFY(!QFile::exists(output.filePath("out.docx")));
        QVERIFY(!ContractTemplate::IsSupported(path));
    }
    void cleanupTestCase(){qputenv("SYY_LIBRARY_PATH",m_previousLibrary);}
};
QTEST_MAIN(ContractTemplateTest)
#include "contract-template-test.moc"

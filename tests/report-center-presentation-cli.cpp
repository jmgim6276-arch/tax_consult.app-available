// Private frozen-reference adapter for regression QA, not an application import path.
#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QTextStream>
#include <QXmlStreamReader>
#include "integratedreportdocument.h"

int main(int argc,char** argv){
    QCoreApplication app(argc,argv);const auto args=app.arguments();if(args.size()!=4)return 2;
    QFile input(args[1]);if(!input.open(QIODevice::ReadOnly))return 3;
    const QByteArray bytes=input.readAll();QString result=QString::fromUtf8(bytes);QJsonArray changes;
    struct Replacement{int start,length;QString value;};QList<Replacement> replacements;
    const QRegularExpression chapter("<section\\b[^>]*\\bdata-report-key=['\"]([a-z-]+)['\"][^>]*>([\\s\\S]*?)</section\\s*>",QRegularExpression::CaseInsensitiveOption);
    auto chapters=chapter.globalMatch(result);
    while(chapters.hasNext()){
        const auto section=chapters.next();const QString key=section.captured(1),body=section.captured(0);
        const auto frame=QRegularExpression("<iframe\\b([^>]*)>",QRegularExpression::CaseInsensitiveOption).match(body);
        if(!frame.hasMatch())continue;
        const QString attributes=frame.captured(1);QXmlStreamReader xml("<iframe "+attributes+"/>");
        if(!xml.readNextStartElement()||!xml.attributes().hasAttribute("srcdoc"))return 4;
        const QString old=xml.attributes().value("srcdoc").toString();
        const QString cleaned=IntegratedReportDocument::AudienceCopy(key,old,&changes);
        if(cleaned==old)continue;
        const auto attribute=QRegularExpression("\\bsrcdoc\\s*=\\s*(['\"])([\\s\\S]*?)\\1").match(attributes);
        if(!attribute.hasMatch())return 4;
        QString updated=attributes;updated.replace(attribute.capturedStart(2),attribute.capturedLength(2),cleaned.toHtmlEscaped());
        replacements.append({section.capturedStart()+frame.capturedStart(1),frame.capturedLength(1),updated});
    }
    for(int i=replacements.size()-1;i>=0;--i){const auto& entry=replacements[i];result.replace(entry.start,entry.length,entry.value);}
    QFile output(args[2]),audit(args[3]);if(output.exists()||audit.exists()||!output.open(QIODevice::WriteOnly)||!audit.open(QIODevice::WriteOnly))return 5;
    if(output.write(result.toUtf8())<0)return 5;
    audit.write(QJsonDocument(QJsonObject{{"sourceSha256",QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())},
        {"resultSha256",QString::fromLatin1(QCryptographicHash::hash(result.toUtf8(),QCryptographicHash::Sha256).toHex())},{"changes",changes},
        {"scope","Frozen user HTML for visual/text regression; original uploaded workbooks are verified separately for direct native appendix flow."}}).toJson());
    QTextStream(stdout)<<"Requested report-center removals: "<<changes.size()<<"\n";return 0;
}

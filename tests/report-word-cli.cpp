#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QDebug>
#include <QTextStream>
#include "reportwordwriter.h"
#include "integratedwordrenderer.h"
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);const auto args=app.arguments();if(args.size()!=3&&args.size()!=4)return 2;
    QFile input(args[1]);if(!input.open(QIODevice::ReadOnly))return 3;
    QByteArray bytes;QString error;
    const QByteArray source=input.readAll();QJsonObject evidence,snapshot;
    QJsonArray nativeAppendix;if(args.size()==4){QFile tables(args[3]);if(!tables.open(QIODevice::ReadOnly))return 3;const auto json=QJsonDocument::fromJson(tables.readAll());if(!json.isArray())return 3;nativeAppendix=json.array();}
    const bool ok=args[1].endsWith(".html")?IntegratedWordRenderer::Build(QString::fromUtf8(source),bytes,error,[]{return true;},&evidence,&snapshot,args.size()==4?&nativeAppendix:nullptr):ReportWordWriter::Build(QJsonDocument::fromJson(source).object(),bytes,error);
    if(!ok){QTextStream(stderr)<<error<<"\n";return 4;}
    QFile output(args[2]);if(output.exists()||!output.open(QIODevice::WriteOnly)||output.write(bytes)!=bytes.size())return 5;
    output.close();
    if(!evidence.isEmpty()){QFile record(args[2]+".evidence.json");if(record.open(QIODevice::WriteOnly))record.write(QJsonDocument(evidence).toJson());}
    if(!snapshot.isEmpty()){QFile record(args[2]+".snapshot.json");if(record.open(QIODevice::WriteOnly))record.write(QJsonDocument(snapshot).toJson());}
    QTextStream(stdout)<<"DOCX written "<<bytes.size()<<"\n";return 0;
}

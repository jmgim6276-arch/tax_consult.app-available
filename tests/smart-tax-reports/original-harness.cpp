// Compiled against the four supplied files, unchanged, in an isolated folder.
#include "cwtjgq.h"
#include "cwtjzx.h"
#include <QCoreApplication>
#include <QFile>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

int main(int argc,char** argv)
{
    QCoreApplication app(argc,argv);
    if(argc!=3) return 2;
    QFile casesFile(QString::fromLocal8Bit(argv[1]));
    if(!casesFile.open(QIODevice::ReadOnly)) return 3;
    const QJsonArray cases=QJsonDocument::fromJson(casesFile.readAll()).array();
    QDir().mkpath(QString::fromLocal8Bit(argv[2]));
    int count=0;
    for(const QJsonValue& value:cases) {
        const QJsonObject c=value.toObject();
        QString py,html,error; bool ok;
        if(c["kind"]=="equity") {
            vector<COLLIDES_IMAGE_INFO> owners; vector<int> indices;
            for(const QJsonValue& item:c["owners"].toArray()) {
                const QJsonObject o=item.toObject(); COLLIDES_IMAGE_INFO owner;
                owner.eGDType=static_cast<ENUM_GD_TYPE>(o["type"].toInt());
                owner.dbl=o["share"].toDouble(); owner.bGP=o["gp"].toBool();
                owner.nIndex=owners.size(); indices.push_back(owners.size()); owners.push_back(owner);
            }
            CWTJ_GQ source;
            ok=source.GenerateReport(owners,indices,c["companyRules"].toBool(),py,html,error);
        } else {
            QJsonArray values=c["balances"].toArray(); double b[18];
            for(int i=0;i<18;++i) b[i]=values[i].toDouble();
            CWTJ_ZX source;
            ok=source.GenerateReport(b[0],b[1],b[2],b[3],b[4],b[5],b[6],b[7],b[8],b[9],b[10],b[11],b[12],b[13],b[14],b[15],b[16],b[17],
                static_cast<ENUM_CWBB_QYLX>(c["taxpayer"].toInt()),static_cast<ENUM_CWBB_QYSX>(c["enterprise"].toInt()),
                static_cast<ENUM_CWBB_DQ>(c["region"].toInt()),py,html,error);
        }
        if(!ok) { qCritical()<<c["id"]<<error; return 4; }
        QFile generated(py);
        if(!generated.open(QIODevice::ReadOnly)) return 5;
        QFile output(QDir(QString::fromLocal8Bit(argv[2])).filePath(c["id"].toString()+".py"));
        if(!output.open(QIODevice::WriteOnly)) return 6;
        output.write(generated.readAll()); output.close(); generated.close();
        // Remove only this harness's own output, otherwise Append joins requests.
        if(!generated.remove()) return 7;
        ++count;
    }
    qInfo()<<"Original GenerateReport cases:"<<count;
    return 0;
}

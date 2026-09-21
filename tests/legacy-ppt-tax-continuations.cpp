#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
QDateTime g_timeStart=QDateTime::currentDateTime();
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir fixtures(app.arguments()[1]),out(QDir(app.arguments()[2]).absolutePath());if(!QDir().mkpath(out.absolutePath()))return 2;
    QFile helper(out.absoluteFilePath("riskcontinuations.py"));if(!helper.open(QIODevice::WriteOnly))return 3;
    const QString functions=CWTJ_Base_ppt::RiskContinuationFunctions();if(functions.isEmpty())return 4;helper.write(functions.toUtf8());helper.close();
    const QString separator=QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">");int count=0;
    for(const auto& name:fixtures.entryList({"case-*.json"},QDir::Files))
    {
        QFile input(fixtures.absoluteFilePath(name));if(!input.open(QIODevice::ReadOnly))return 5;
        QJsonObject data=QJsonDocument::fromJson(input.readAll()).object();QStringList risks;
        for(auto risk:data["risks"].toArray())risks<<risk.toString();const QString advice=data["advice"].toString();
        std::vector<QString> lines;std::vector<int> deleted;QJsonArray kept;kept.append(0);kept.append(101);
        const QStringList names=QFileInfo(name).completeBaseName().split('-');
        const bool multi=names[1]=="multi";
        for(int group=0;group<(multi?2:1);++group)
        {
            const int first=multi?(group?65:5):names[1].toInt();
            const auto level=static_cast<ENUM_SW_FXDJ>(multi?(group?2:1):names[2].toInt());
            QStringList parts=multi?risks.mid(group?5:0,group?9:5):risks;parts<<advice;
            CWTJ_Base_ppt::FXCL("risk_map",parts.join(separator),level,first,lines,deleted,first==65);
            kept.append(first+(first==65?2:1)+(level==efx_gfx?4:0)+3);
        }
        QJsonArray instructions,deletions;for(auto line:lines)instructions.append(line);for(int page:deleted)deletions.append(page);
        data["legacyLines"]=instructions;data["legacyDeleted"]=deletions;data["kept"]=kept;
        QFile result(out.absoluteFilePath(name));if(!result.open(QIODevice::WriteOnly))return 6;result.write(QJsonDocument(data).toJson());++count;
    }
    if(count!=25)return 7;QTextStream(stdout)<<"PASS 25 actual legacy continuation programs and embedded helper"<<endl;
}

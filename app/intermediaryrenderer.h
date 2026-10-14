#pragma once
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QStringList>

namespace IntermediaryReport {
inline QString AssetDirectory()
{
    const QString configured=QString::fromLocal8Bit(qgetenv("SYY_INTERMEDIARY_ASSET_PATH"));
    return configured.isEmpty()?QCoreApplication::applicationDirPath()+"/intermediary-assets":configured;
}

// Render original QJJFDlg tagged paragraphs, with original offline illustrations.
// A missing illustration is an explicit report error, never silently omitted.
inline QString Render(const QStringList& parts,QString& error)
{
    QString html=QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'>"
        "<title>居间费结果报告</title><style>body{font-family:'Microsoft YaHei';font-size:14px;"
        "color:#163A5F;background:white;}p{line-height:150%;}h1{font-size:22px;}h2{font-size:18px;}"
        "img{max-width:100%;}</style></head><body><p>");
    for(const QString& part:parts) {
        const int end=part.indexOf('>');
        const QString text=part.mid(end+1).toHtmlEscaped();
        if(part.startsWith("<pbegin>"))html+="</p><p>"+text;
        else if(part.startsWith("<p>"))html+=text;
        else if(part.startsWith("<title>"))html+="</p><h1>"+text+"</h1><p>";
        else if(part.startsWith("<title#"))html+="</p><h2>"+text+"</h2><p>";
        else if(part.startsWith("<strong#"))html+="<strong style='color:"+part.mid(7,end-7).toHtmlEscaped()+"'>"+text+"</strong>";
        else if(part.startsWith("<img>")) {
            const QString name=part.mid(5).section('/',-1);
            QFile file(QDir(AssetDirectory()).filePath(name));
            if(!file.open(QIODevice::ReadOnly)) {
                error=QStringLiteral("详细报告原版插图缺失：")+name;
                return QString();
            }
            const QByteArray bytes=file.readAll();
            if(QImage::fromData(bytes,"PNG").isNull()) {
                error=QStringLiteral("详细报告原版插图无法读取：")+name;
                return QString();
            }
            html+="</p><p><img src='data:image/png;base64,"+QString::fromLatin1(bytes.toBase64())+"'></p><p>";
        } else {
            error=QStringLiteral("详细报告存在未识别的原版内容标记。");
            return QString();
        }
    }
    return html+"</p></body></html>";
}
}

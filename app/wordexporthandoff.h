#ifndef WORDEXPORTHANDOFF_H
#define WORDEXPORTHANDOFF_H
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <functional>

// Private, same-process-version IPC. The child receives rendered presentation only.
// Size checks precede allocation; each original table row travels separately.
namespace WordExportHandoff {
const qint64 MaximumHtmlUnits=128LL*1024*1024;
const qint64 MaximumAppendix=256LL*1024*1024;
const quint32 MaximumPiece=128U*1024*1024;
inline bool HtmlFits(const QString& html) {
    if(html.size()<=MaximumHtmlUnits/3)return true;
    if(html.size()>MaximumHtmlUnits)return false;
    qint64 size=0;
    for(int index=0;index<html.size();){
        int end=qMin(index+65536,html.size());
        if(end<html.size()&&html.at(end-1).isHighSurrogate()&&html.at(end).isLowSurrogate())--end;
        size+=html.mid(index,end-index).toUtf8().size();
        if(size>MaximumHtmlUnits)return false;
        index=end;
    }
    return true;
}
inline bool Put(QDataStream& stream,const QJsonDocument& json) {
    const QByteArray data=json.toJson(QJsonDocument::Compact);
    if(data.isEmpty()||quint32(data.size())>MaximumPiece ||
            stream.device()->pos()+4+data.size()>MaximumAppendix)return false;
    stream << quint32(data.size());
    return stream.writeRawData(data.constData(),data.size())==data.size();
}
inline bool Get(QDataStream& stream,QJsonDocument& json) {
    quint32 size=0;stream >> size;
    if(!size||size>MaximumPiece||size>stream.device()->bytesAvailable())return false;
    const QByteArray bytes=stream.device()->read(size);
    if(quint32(bytes.size())!=size)return false;
    QJsonParseError error;json=QJsonDocument::fromJson(bytes,&error);
    return error.error==QJsonParseError::NoError;
}
inline bool Save(const QDir& job,const QString& html,const QJsonArray* appendix,
                 const std::function<bool()>& active) {
    if(html.isEmpty()||!HtmlFits(html)||!active())return false;
    QFile source(job.filePath("input.u16"));
    if(!source.open(QIODevice::WriteOnly))return false;
    for(int start=0;start<html.size();start+=65536){
        const int bytes=2*qMin(65536,html.size()-start);
        if(!active() || source.write(reinterpret_cast<const char*>(html.utf16()+start),bytes)!=bytes)return false;
    }
    if(!source.flush())return false;
    if(!appendix)return true;
    QFile file(job.filePath("appendix.dat"));
    if(!file.open(QIODevice::WriteOnly))return false;
    QDataStream output(&file);
    output<<quint32(appendix->size());
    for(const auto& entry:*appendix){
        const auto block=entry.toObject();
        const bool hasRows=block.contains("rows");
        const auto rows=block.value("rows").toArray();
        QJsonObject metadata;
        for(auto it=block.constBegin();it!=block.constEnd();++it)
            if(it.key()!="rows")metadata.insert(it.key(),it.value());
        if(!active()||!Put(output,QJsonDocument(metadata)))return false;
        output<<hasRows<<quint32(rows.size());
        for(const auto& row:rows)
            if(!active()||!Put(output,QJsonDocument(row.toArray())))return false;
    }
    return output.status()==QDataStream::Ok && file.flush();
}
inline bool Load(const QDir& job,QString& html,QJsonArray& appendix,bool& hasAppendix) {
    QFile source(job.filePath("input.u16"));
    if(!source.open(QIODevice::ReadOnly)||source.size()<=0||source.size()%2||
            source.size()/2>MaximumHtmlUnits)return false;
    html.resize(int(source.size()/2));
    if(source.read(reinterpret_cast<char*>(html.data()),source.size())!=source.size())return false;
    QFile file(job.filePath("appendix.dat"));hasAppendix=file.exists();
    if(!hasAppendix)return true;
    if(!file.open(QIODevice::ReadOnly)||file.size()>MaximumAppendix)return false;
    QDataStream input(&file);quint32 blocks=0;input>>blocks;
    if(blocks>quint64(file.bytesAvailable())/5)return false;
    for(quint32 index=0;index<blocks;++index){
        QJsonDocument data;
        if(!Get(input,data)||!data.isObject())return false;
        auto block=data.object();
        bool hasRows=false;quint32 count=0;input>>hasRows>>count;
        if((!hasRows&&count)||count>quint64(file.bytesAvailable())/5)return false;
        QJsonArray rows;
        for(quint32 row=0;row<count;++row){
            if(!Get(input,data)||!data.isArray())return false;
            rows.append(data.array());
        }
        if(hasRows)block["rows"]=rows;
        appendix.append(block);
    }
    return input.status()==QDataStream::Ok && file.atEnd();
}
}
#endif

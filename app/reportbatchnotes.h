#pragma once
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QSet>
#include <QString>

// Local import-batch annotations. Deliberately absent from worker/report requests.
class ReportBatchNotes {
    QMap<QString,QString> notes;
public:
    static QString Key(const QJsonObject& file) { return file.value("sha256").toString(); }
    static QString Limit(const QString& text) {
        const auto points=text.toUcs4();return QString::fromUcs4(points.constData(),qMin(500,points.size()));
    }
    QString Get(const QString& key)const{return notes.value(key);}
    void Set(const QString& key,const QString& text){if(key.isEmpty())return;if(text.isEmpty())notes.remove(key);else notes[key]=Limit(text);}
    void Reconcile(const QJsonArray& files,const QJsonArray& excluded,bool replace) {
        if(replace){notes.clear();return;}
        QSet<QString> retained;
        for(int i=0;i<files.size();++i)if(!excluded.contains(i))retained.insert(Key(files[i].toObject()));
        for(auto it=notes.begin();it!=notes.end();)if(!retained.contains(it.key()))it=notes.erase(it);else ++it;
    }
    void Clear(){notes.clear();}
};

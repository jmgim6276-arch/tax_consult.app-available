#pragma once
#include <QtCore>
#include <algorithm>
#include <cmath>

// Contract e6bbe057 / blob3a89a9ed, not JSON-key-order hashing. Only metadata
// participates; attachments remain local IPC base64 until one item is uploaded.
struct PayslipMailLimits {
    int maxItems=0;
    qint64 maxAttachmentBytes=0,maxBatchBytes=0;
    bool Read(const QJsonObject& value) {
        const auto integer=[](const QJsonValue& v,qint64 cap)->qint64{
            const double n=v.toDouble(-1);return qIsFinite(n)&&n>0&&n<=double(cap)&&std::floor(n)==n?qint64(n):0;
        };
        const qint64 safeInteger=9007199254740991LL;
        maxItems=int(qMin(integer(value["maxItems"],safeInteger),qint64(1000)));
        maxAttachmentBytes=qMin(integer(value["maxAttachmentBytes"],safeInteger),100LL*1024*1024);
        maxBatchBytes=qMin(integer(value["maxBatchBytes"],safeInteger),100LL*1024*1024);
        return value["controlJsonBytes"].toInt()==16384&&value["maxItemMetadataBytes"].toInt()==16384
            &&maxItems>0&&maxAttachmentBytes>0&&maxBatchBytes>0;
    }
};

struct PayslipMailItem {
    QJsonObject metadata;
    QJsonObject localMessage;
    QByteArray Decode(QString* error)const {
        const QByteArray encoded=localMessage["attachment"].toString().toLatin1();
        QByteArray bytes=QByteArray::fromBase64(encoded);
        if(bytes.toBase64()!=encoded||bytes.size()!=metadata["bytes"].toInt()
           ||QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())!=metadata["sha256"].toString()){
            *error="local_attachment_changed";return {};
        }
        return bytes;
    }
};

struct PayslipMailManifest {
    QString displayName,senderRevision,batchKey,payloadSha256;
    QVector<PayslipMailItem> items;
    static bool Email(const QString& value) {
        return value.size()<=254&&QRegularExpression("^[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*@(?:[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?\\.)+[A-Za-z]{2,63}$").match(value).hasMatch();
    }
    static bool Revision(const QString& value){return QRegularExpression("^(0|[1-9][0-9]{0,19})$").match(value).hasMatch();}
    static bool Plain(const QString& value,int limit,bool title,bool allowEmpty=false) {
        if((!allowEmpty&&value.trimmed().isEmpty())||value.toUcs4().size()>limit)return false;
        for(QChar c:value){
            if(title&&(c.category()==QChar::Other_Control||c.category()==QChar::Separator_Line||c.category()==QChar::Separator_Paragraph))return false;
            if(!title&&((c.unicode()<32&&c!='\n'&&c!='\t')||c.unicode()==127))return false;
        }
        return true;
    }
    static void Frame(QByteArray& target,const QString& value) {
        const auto bytes=value.toUtf8();const quint32 size=quint32(bytes.size());
        for(int shift=24;shift>=0;shift-=8)target.append(char((size>>shift)&255));target+=bytes;
    }
    QJsonObject StartControl()const {
        return {{"batchKey",batchKey},{"displayName",displayName},{"senderRevision",senderRevision},{"itemCount",items.size()},{"payloadSha256",payloadSha256}};
    }
    bool Build(const QJsonObject& draft,const PayslipMailLimits& limits,QString* error) {
        items.clear();payloadSha256.clear();batchKey.clear();const QString rawName=draft["displayName"].toString();displayName=rawName.trimmed();senderRevision=draft["senderRevision"].toString();
        if(!Plain(rawName,40,true,true)){*error="invalid_sender_draft";return false;}
        if(!Plain(displayName,40,true,true)||!Revision(senderRevision)){*error="invalid_sender_draft";return false;}
        const auto messages=draft["messages"].toArray();if(messages.isEmpty()||messages.size()>limits.maxItems){*error="item_limit_exceeded";return false;}
        QSet<int> rows;QSet<QString> recipients;qint64 total=0;
        for(const auto& value:messages){
            const auto m=value.toObject();const int row=m["sourceRow"].toInt();
            if(row<2||m["sourceRow"].toDouble()!=row||rows.contains(row)){*error="invalid_source_row";return false;}rows.insert(row);
            QString recipient=m["recipient"].toString().trimmed();const int at=recipient.lastIndexOf('@');recipient=recipient.left(at+1)+recipient.mid(at+1).toLower();
            if(!Email(recipient)||recipients.contains(recipient.toCaseFolded())){*error="invalid_or_duplicate_recipient";return false;}recipients.insert(recipient.toCaseFolded());
            const QString subject=m["subject"].toString();QString body=m["body"].toString();body.replace("\r\n","\n").replace('\r','\n');
            if(!Plain(subject,50,true)||!Plain(body,500,false)){*error="invalid_mail_content";return false;}
            const QString filename=m["filename"].toString();
            for(QChar c:filename)if(c.category()==QChar::Other_Control){*error="invalid_attachment_filename";return false;}
            if(filename.isEmpty()||filename.toUcs4().size()>160||filename.toUtf8().size()>240||!filename.endsWith(".xlsx",Qt::CaseInsensitive)
               ||QRegularExpression("[<>:\"/\\\\|?*\\x00-\\x1f\\x7f]").match(filename).hasMatch()){*error="invalid_attachment_filename";return false;}
            const QString encoded=m["attachment"].toString();
            if(encoded.isEmpty()||encoded.size()%4||!QRegularExpression("^[A-Za-z0-9+/]*={0,2}$").match(encoded).hasMatch()){*error="invalid_attachment_encoding";return false;}
            const int size=(encoded.size()/4)*3-(encoded.endsWith("==")?2:encoded.endsWith('=')?1:0);total+=size;
            if(size<=0||size>limits.maxAttachmentBytes||total>limits.maxBatchBytes){*error="attachment_limit_exceeded";return false;}
            const QString digest=m["sha256"].toString();if(!QRegularExpression("^[a-f0-9]{64}$").match(digest).hasMatch()){*error="invalid_attachment_digest";return false;}
            QJsonObject metadata{{"sourceRow",row},{"recipient",recipient},{"subject",subject},{"body",body},{"filename",filename},{"bytes",size},{"sha256",digest}};
            if(QJsonDocument(metadata).toJson(QJsonDocument::Compact).size()>16384){*error="metadata_too_large";return false;}
            items.append({metadata,m});
        }
        std::sort(items.begin(),items.end(),[](const PayslipMailItem& a,const PayslipMailItem& b){return a.metadata["sourceRow"].toInt()<b.metadata["sourceRow"].toInt();});
        QByteArray canonical("payroll-mail/v1");canonical.append('\0');Frame(canonical,displayName);Frame(canonical,senderRevision);Frame(canonical,QString::number(items.size()));
        const QStringList fields{"sourceRow","recipient","subject","body","filename","bytes","sha256"};
        for(const auto& item:items)for(const auto& key:fields)Frame(canonical,key=="sourceRow"||key=="bytes"?QString::number(item.metadata[key].toInt()):item.metadata[key].toString());
        payloadSha256=QString::fromLatin1(QCryptographicHash::hash(canonical,QCryptographicHash::Sha256).toHex());
        batchKey=QUuid::createUuidV5(QUuid("adf35624-3fd9-57e7-a6d4-819487eff31c"),payloadSha256.toLatin1()).toString().mid(1,36);
        return true;
    }
};

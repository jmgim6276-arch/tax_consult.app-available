#pragma once
#include "workauthorization.h"
#include <QtCore>
#include <cmath>

// Private read-only account observations. This class never grants permissions.
class PayslipAuthorizationContext {
public:
    static QString Revision(const QJsonValue& value){
        if(value.isString()){
            const auto text=value.toString();bool okay=false;const auto n=text.toULongLong(&okay);
            return okay&&n<=quint64(0x7fffffffffffffffLL)&&QRegularExpression("^(0|[1-9][0-9]{0,18})$").match(text).hasMatch()?text:QString();
        }
        if(value.isDouble()){
            const auto n=value.toDouble(-1);if(qIsFinite(n)&&n>=0&&n<=9007199254740991.0&&std::floor(n)==n)return QString::number(quint64(n));
        }
        return {};
    }
    static QString Hash(const QString& value){return QString::fromLatin1(QCryptographicHash::hash(value.toUtf8(),QCryptographicHash::Sha256).toHex());}
    static QJsonArray Modules(const QSet<QString>& values){auto list=values.values();list.sort();QJsonArray out;for(const auto& value:list)out.append(value);return out;}

    bool Active(const WorkAuthorization* auth)const{return m_active&&auth&&auth->Allows("purchase-sales-invoices")&&QString::number(auth->Revision())==m_after;}
    quint64 PrincipalEpoch()const{return m_epoch;}
    quint64 ConfirmationEpoch()const{return m_confirmation;}
    quint64 NetworkGeneration()const{return m_network;}
    void Invalidate(){m_active=false;m_identity={};m_after.clear();++m_epoch;++m_confirmation;}
    void Observe(const QJsonObject& observation,const WorkAuthorization* auth){
        bool seqOkay=false,networkOkay=false;const auto sequence=observation["sequence"].toString().toULongLong(&seqOkay);
        const auto network=observation["networkGeneration"].toString().toULongLong(&networkOkay);
        if(!seqOkay||!networkOkay||!sequence||!network||QString::number(sequence)!=observation["sequence"].toString()
            ||QString::number(network)!=observation["networkGeneration"].toString()){Invalidate();return;}
        if(m_seen&&sequence<m_seen)return;
        const auto kind=observation["kind"].toString();const auto after=observation["authorizationAfter"].toString();
        const auto identity=observation["identity"].toObject();const auto revision=Revision(identity["permissionsRevision"]);
        const auto modules=identity["modules"].toArray();QSet<QString> unique;bool modulesOkay=identity["modules"].isArray();
        for(const auto& item:modules){if(!item.isString()||item.toString().isEmpty()||unique.contains(item.toString()))modulesOkay=false;unique.insert(item.toString());}
        const auto digest=QRegularExpression("^[a-f0-9]{64}$");
        const bool valid=QStringList{"verified_initial","verified_renewal"}.contains(kind)&&observation["active"].toBool()
            &&!revision.isEmpty()&&digest.match(identity["ownerHash"].toString()).hasMatch()&&digest.match(identity["deviceHash"].toString()).hasMatch()
            &&modulesOkay&&unique.contains("purchase-sales-invoices")&&auth&&auth->Allows("purchase-sales-invoices")&&after==QString::number(auth->Revision());
        if(!valid){m_seen=qMax(m_seen,sequence);m_network=network;Invalidate();return;}
        if(sequence==m_seen){
            if(m_active&&identity==m_identity&&after==m_after&&network>=m_network){if(network!=m_network)++m_confirmation;m_network=network;return;}
            Invalidate();return;
        }
        const bool renewal=m_active&&kind=="verified_renewal"&&sequence==m_seen+1&&identity==m_identity
            &&observation["authorizationBefore"].toString()==m_after;
        if(!renewal)++m_epoch;
        ++m_confirmation;m_seen=sequence;m_network=network;m_after=after;m_identity=identity;m_active=true;
    }
private:
    bool m_active=false;quint64 m_seen=0,m_network=0,m_epoch=0,m_confirmation=0;
    QString m_after;QJsonObject m_identity;
};

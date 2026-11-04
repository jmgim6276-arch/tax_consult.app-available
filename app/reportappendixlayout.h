#ifndef REPORTAPPENDIXLAYOUT_H
#define REPORTAPPENDIXLAYOUT_H
#include <QJsonArray>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSet>
#include <QLocale>
#include <QVector>
#include <algorithm>

// Presentation only: source rows, blank cells and numeric values stay intact.
namespace ReportAppendixLayout {
inline QString Number(double value) {
    return QLocale::c().toString(value, 'g', QLocale::FloatingPointShortest);
}
inline bool IsLabel(QString text) {
    const QSet<QString> labels={QStringLiteral("科目编码"),QStringLiteral("科目代码"),QStringLiteral("科目名称"),QStringLiteral("科目"),
        QStringLiteral("期初余额"),QStringLiteral("期末余额"),QStringLiteral("本期发生额"),QStringLiteral("本年累计发生额"),
        QStringLiteral("借方"),QStringLiteral("贷方"),QStringLiteral("借方金额"),QStringLiteral("贷方金额"),
        QStringLiteral("项目"),QStringLiteral("行次"),QStringLiteral("年初余额"),QStringLiteral("年末余额"),
        QStringLiteral("本期金额"),QStringLiteral("上期金额"),QStringLiteral("本年累计金额"),QStringLiteral("本月金额"),
        QStringLiteral("期末数"),QStringLiteral("年初数"),QStringLiteral("本年累计数"),QStringLiteral("本月数")};
    text.remove(QRegularExpression("\\s+"));return labels.contains(text);
}
inline int HeaderRows(const QJsonArray& rows) {
    int end=1;
    for(int r=0;r<qMin(12,rows.size());++r){
        int matches=0;
        for(const auto& value:rows[r].toArray()){
            if(IsLabel(value.toObject().value("text").toString()))++matches;
        }
        if(matches>=2)end=r+1;
    }
    return end;
}
inline QList<int> Widths(const QJsonArray& rows,int columns,int width) {
    QList<int> result;if(columns<2){result<<width;return result;}
    bool invoice=false;
    for(const auto& cell:rows.first().toArray())if(cell.toObject().value("text").toString()==QStringLiteral("发票号码"))invoice=true;
    const int first=600;QList<int> weights;int total=0;
    for(int col=1;col<columns;++col){
        QVector<int> lengths;
        for(int r=HeaderRows(rows);r<rows.size();++r){
            const auto row=rows[r].toArray();const QString text=col<row.size()?row[col].toObject().value("text").toString():QString();
            int length=0;for(const auto ch:text)length+=ch.unicode()>255?2:1;lengths<<length;
        }
        std::sort(lengths.begin(),lengths.end());
        int headingWeight=0;
        for(int r=0;r<qMin(HeaderRows(rows),rows.size());++r){const auto row=rows[r].toArray();if(col>=row.size())continue;
            for(const auto& line:row[col].toObject().value("text").toString().split('\n')){int n=0;for(const auto ch:line)n+=ch.unicode()>255?2:1;headingWeight=qMax(headingWeight,qMin(n,16));}}
        const int weight=invoice?10:qBound(2,qMax(headingWeight,lengths.isEmpty()?2:lengths[qMin(lengths.size()-1,lengths.size()*9/10)]),30);
        weights<<weight;total+=weight;
    }
    result<<first;int used=first;
    for(int i=0;i<weights.size();++i){const int value=i==weights.size()-1?width-used:(width-first)*weights[i]/total;result<<value;used+=value;}
    return result;
}
// Word-only portrait presentation. Profiles match the complete heading signature,
// not a filename or a customer's data; unfamiliar grids retain weighted widths.
inline QList<int> PortraitWidths(const QJsonArray& rows,int columns,int width) {
    QStringList labels;for(const auto& value:rows.first().toArray())labels<<value.toObject().value("text").toString();
    const QStringList invoice={QStringLiteral("序号"),QStringLiteral("发票代码"),QStringLiteral("发票号码"),QStringLiteral("数电发票号码"),QStringLiteral("购方识别号"),QStringLiteral("购买方名称"),QStringLiteral("开票日期"),QStringLiteral("金额"),QStringLiteral("税额"),QStringLiteral("价税合计"),QStringLiteral("发票风险等级")};
    auto purchase=invoice;purchase[4]=QStringLiteral("销方识别号");purchase[5]=QStringLiteral("销售方名称");
    const QStringList ledger={QStringLiteral("序号"),QStringLiteral("A\n序号"),QStringLiteral("B\n科目编码"),QStringLiteral("C\n科目"),QStringLiteral("D\n期初余额\n借方金额"),QStringLiteral("E\n期初余额\n贷方金额"),QStringLiteral("F\n本期发生额\n借方金额"),QStringLiteral("G\n本期发生额\n贷方金额"),QStringLiteral("H\n期末余额\n借方金额"),QStringLiteral("I\n期末余额\n贷方金额")};
    QList<int> weights;
    if(labels==invoice||labels==purchase)weights={6,10,13,18,16,22,18,18,18,18,13};
    else if(labels==ledger)weights={6,6,14,24,20,20,20,20,20,20};
    if(weights.size()!=columns)weights.clear();
    QList<int> result;int used=0;
    if(weights.isEmpty())result=Widths(rows,columns,width);
    else for(int i=0;i<weights.size();++i){int n=i==weights.size()-1?width-used:qRound(width*weights[i]/170.0);result<<n;used+=n;}
    // Reserve a complete financial amount at 9.5pt Times New Roman. Digits are
    // 95 twips, punctuation half that; identifiers remain free to wrap. Take
    // space from flexible text columns, never by dropping a source column.
    QList<int> minimum;int minimumTotal=0;
    const QRegularExpression amount("^[+-]?[0-9][0-9,]*\\.[0-9]{1,4}%?$");
    for(int col=0;col<columns;++col){int need=col==0?340:150;
        for(const auto& rowValue:rows){const auto row=rowValue.toArray();if(col>=row.size())continue;
            const QString text=row[col].toObject().value("text").toString();
            if(!amount.match(text).hasMatch())continue;
            int length=80;for(const QChar ch:text)length+=ch.isDigit()?95:ch=='%'?160:ch=='-'||ch=='+'?95:48;
            need=qMax(need,length);
        }minimum<<need;minimumTotal+=need;
    }
    if(minimumTotal<width){
        int deficit=0,surplus=0;for(int col=0;col<columns;++col){deficit+=qMax(0,minimum[col]-result[col]);surplus+=qMax(0,result[col]-minimum[col]);}
        if(deficit&&surplus>=deficit){int remaining=deficit,available=surplus;
            for(int col=0;col<columns;++col){const int room=qMax(0,result[col]-minimum[col]);
                if(room){const int take=available==room?remaining:qMin(room,qRound(double(remaining)*room/available));result[col]-=take;remaining-=take;available-=room;}
                else result[col]=minimum[col];
            }
        }
    }
    return result;
}
inline bool PortraitMetadataRow(const QJsonArray& rows,int row,int headerRows) {
    if(row<headerRows||row>=qMin(13,rows.size()))return false;
    const auto values=rows[row].toArray();
    if(values.size()<3)return false;
    const QString locator=values[0].toObject().value("text").toString();
    if(!QRegularExpression("^[1-9][0-9]*$").match(locator).hasMatch())return false;
    const auto cell=values[1].toObject();const QString text=cell.value("text").toString();
    if(text.startsWith('=')||cell.contains("formula")||cell.value("mergeProtected").toBool())return false;
    if(!text.contains(QRegularExpression(QStringLiteral("^(?:科目)?余额表$|^账套名称[：:]|编制单位[：:]|会计期间[：:]|期间[：:]|日期[：:]"))))return false;
    for(int col=2;col<values.size();++col){const auto value=values[col].toObject();
        if(!value.value("text").toString().isEmpty()||!value.value("runs").toArray().isEmpty()||value.contains("formula")||value.value("mergeProtected").toBool())return false;
    }
    return true;
}
inline QJsonArray Labels(const QJsonArray& rows) {
    int columns=0;for(const auto& row:rows)columns=qMax(columns,row.toArray().size());
    QJsonArray result;
    for(int col=0;col<columns;++col){QStringList labels;
        for(int r=0;r<qMin(HeaderRows(rows),rows.size());++r){
            const auto row=rows[r].toArray();int hits=0;
            for(const auto& cell:row)if(IsLabel(cell.toObject().value("text").toString()))++hits;
            if(hits>=2&&col>0&&col<row.size()){const auto text=row[col].toObject().value("text").toString();if(!text.isEmpty()&&!labels.contains(text))labels<<text;}
        }
        result.append(QJsonObject{{"text",col==0?QStringLiteral("序号"):labels.join("\n")},{"header",true}});
    }return result;
}
inline QJsonArray RepeatHeaders(const QJsonArray& rows) {
    QJsonArray original;
    for(int r=0;r<qMin(12,rows.size());++r){const auto row=rows[r].toArray();int hits=0;
        for(const auto& cell:row)if(IsLabel(cell.toObject().value("text").toString()))++hits;
        if(hits>=2)original.append(row);
    }
    bool ambiguous=false;
    const QSet<QString> directions={QStringLiteral("借方"),QStringLiteral("贷方"),QStringLiteral("借方金额"),QStringLiteral("贷方金额")};
    for(int r=1;r<original.size();++r){const auto row=original[r].toArray();
        for(int col=1;col<row.size();++col)if(directions.contains(row[col].toObject().value("text").toString())){
            bool parent=true;for(int above=0;above<r;++above){const auto candidate=original[above].toArray();parent=parent&&(col<candidate.size()&&!candidate[col].toObject().value("text").toString().isEmpty());}
            ambiguous=ambiguous||!parent;
        }
    }
    if(!ambiguous)return QJsonArray{Labels(rows)};
    // The PDF grid has no source merge metadata. Keep the actual multirow
    // header instead of inventing which period an empty parent belongs to.
    QJsonArray headers;
    for(const auto& value:original){QJsonArray row=value.toArray();for(int col=0;col<row.size();++col){auto cell=row[col].toObject();cell["header"]=true;if(col==0)cell["text"]="";row[col]=cell;}headers.append(row);}
    return headers;
}
}
#endif

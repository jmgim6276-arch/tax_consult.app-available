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
}
#endif

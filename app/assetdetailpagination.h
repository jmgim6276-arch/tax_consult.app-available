#ifndef ASSETDETAILPAGINATION_H
#define ASSETDETAILPAGINATION_H
#include <QFont>
#include <QTextLayout>
#include <QStringList>
#include <QVector>

// Layout profile of tax template pages 62-64 (all five supplied themes).
// Use a conservative 12-point measurement for the original 11-point body,
// include an extra line per row, and retain a 20-point page-bottom margin.
// This changes only page breaks; it never edits report values or paragraphs.
class AssetDetailPagination
{
public:
    static bool Build(const QVector<QStringList>& rows, QVector<QVector<QStringList>>& output, QString& error)
    {
        error.clear();
        if(rows.isEmpty()||rows.size()>15){error=QStringLiteral("资产明细行数无效");return false;}
        const double widths[]={121.55,97.5,96.65,101.15,494.95};
        const double available=540-69.7-53.9-20;
        QFont font(QStringLiteral("Microsoft YaHei Light"));font.setPixelSize(12);
        QTextOption option;option.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        QVector<QVector<QStringList>> pages;QVector<QStringList> page;double used=0;
        for(const auto& row:rows)
        {
            if(row.size()!=5){error=QStringLiteral("资产明细列数无效");return false;}
            double height=64.55;
            for(int column=0;column<5;++column)
            {
                int lines=0;
                for(const auto& paragraph:row[column].split('\n'))
                {
                    if(paragraph.isEmpty()){++lines;continue;}
                    QTextLayout layout(paragraph,font);layout.setTextOption(option);layout.beginLayout();
                    while(true){QTextLine line=layout.createLine();if(!line.isValid())break;line.setLineWidth(widths[column]-14.4);++lines;}
                    layout.endLayout();
                }
                height=qMax(height,(lines+1)*15.6+7.2);
            }
            if(height>available){error=QStringLiteral("单项资产明细超过单页容量");return false;}
            if(!page.isEmpty()&&(page.size()==5||used+height>available)){pages<<page;page.clear();used=0;}
            page<<row;used+=height;
        }
        if(!page.isEmpty())pages<<page;
        output=pages;return true;
    }
};
#endif

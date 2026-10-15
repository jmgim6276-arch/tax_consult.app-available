#pragma once

#include <QComboBox>
#include <QFont>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMap>
#include <QPair>
#include <QRegularExpression>
#include <QScrollBar>
#include <QStringList>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTextOption>
#include <QVBoxLayout>
#include <QWidget>

// Private presentation helpers for the internet-labor scenario. They do not
// own calculation rules or change SmartTaxRequest/SmartTaxResult contracts.
class InternetLaborPanel
{
public:
    static QString CompactPairTables(const QString& html)
    {
        // The saved report repeats the input values and annual totals as long
        // two-column tables. Keep their cells in source order, three pairs per
        // visual row. The eight-column monthly ledger is left intact.
        const QRegularExpression tables(QStringLiteral("<table\\b[^>]*>(.*?)</table>"),
            QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
        const QRegularExpression rows(QStringLiteral("<tr\\b[^>]*>(.*?)</tr>"),
            QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
        const QRegularExpression cells(QStringLiteral("<t[dh]\\b[^>]*>.*?</t[dh]>"),
            QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
        QString output; int copied = 0;
        auto iterator = tables.globalMatch(html);
        while(iterator.hasNext()) {
            const auto table = iterator.next();
            QStringList pairs; QString heading; bool compatible = true;
            auto rowIterator = rows.globalMatch(table.captured(1));
            while(rowIterator.hasNext()) {
                const QString row = rowIterator.next().captured(1);
                auto cellIterator = cells.globalMatch(row); QStringList pair;
                while(cellIterator.hasNext()) pair << cellIterator.next().captured();
                if(pair.size()!=2 || row.contains(QStringLiteral("colspan"))) {compatible=false;break;}
                if(row.contains(QStringLiteral("<th"))) {
                    heading = row;
                    heading.replace(QStringLiteral("<th"),QStringLiteral("<th colspan='3'"));
                } else pairs << row;
            }
            output += html.mid(copied,table.capturedStart()-copied);
            if(!compatible || pairs.isEmpty()) output += table.captured();
            else {
                output += QStringLiteral("<table width='100%' cellspacing='0' cellpadding='2'>");
                if(!heading.isEmpty()) output += QStringLiteral("<tr>")+heading+QStringLiteral("</tr>");
                for(int index=0;index<pairs.size();++index) {
                    if(index%3==0) output += QStringLiteral("<tr>");
                    output += pairs.at(index);
                    if(index%3==2 || index==pairs.size()-1) output += QStringLiteral("</tr>");
                }
                output += QStringLiteral("</table>");
            }
            copied=table.capturedEnd();
        }
        return output+html.mid(copied);
    }

    static QWidget* BuildInput(QWidget* parent, QVBoxLayout* form,
                               const QMap<QString, QWidget*>& cells,
                               const QMap<QString, QWidget*>& inputs,
                               const QMap<QString, QLabel*>& labels)
    {
        QWidget* page = new QWidget(parent);
        page->setObjectName(QStringLiteral("internetLaborPanel"));
        QVBoxLayout* layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(7);

        QWidget* settings = new QWidget(page);
        settings->setObjectName(QStringLiteral("internetLaborSettings"));
        QGridLayout* settingsGrid = new QGridLayout(settings);
        settingsGrid->setContentsMargins(0, 0, 0, 0);
        settingsGrid->setHorizontalSpacing(8);
        settingsGrid->setVerticalSpacing(4);
        const QStringList settingsFields = {
            QStringLiteral("employed"), QStringLiteral("salaryAnnual"), QStringLiteral("region"),
            QStringLiteral("social"), QStringLiteral("fund"), QStringLiteral("special")
        };
        const QMap<QString, QString> settingLabels = {
            {QStringLiteral("employed"), QStringLiteral("任职情况")},
            {QStringLiteral("salaryAnnual"), QStringLiteral("全年工资（元）")},
            {QStringLiteral("region"), QStringLiteral("地区")},
            {QStringLiteral("social"), QStringLiteral("每月社保（元）")},
            {QStringLiteral("fund"), QStringLiteral("每月公积金（元）")},
            {QStringLiteral("special"), QStringLiteral("每月专项扣除（元）")}
        };
        for (int index = 0; index < settingsFields.size(); ++index) {
            const QString id = settingsFields.at(index);
            QLabel* label = labels.value(id);
            QWidget* cell = cells.value(id);
            if (!label || !cell || !inputs.value(id)) continue;
            label->setText(settingLabels.value(id));
            label->setFixedWidth(94);
            label->setWordWrap(false);
            inputs.value(id)->setMinimumWidth(64);
            inputs.value(id)->setFixedHeight(28);
            if (id == QLatin1String("social") || id == QLatin1String("fund") ||
                id == QLatin1String("special")) {
                if (QLineEdit* edit = qobject_cast<QLineEdit*>(inputs.value(id))) {
                    edit->setReadOnly(true);
                    edit->setPlaceholderText(QStringLiteral("点击右侧图标配置"));
                }
            }
            cell->layout()->setSpacing(2);
            settingsGrid->addWidget(cell, index / 3, index % 3);
        }
        layout->addWidget(settings);

        QWidget* months = new QWidget(page);
        months->setObjectName(QStringLiteral("internetLaborMonthlyIncome"));
        QGridLayout* quarterGrid = new QGridLayout(months);
        quarterGrid->setContentsMargins(0, 0, 0, 0);
        quarterGrid->setHorizontalSpacing(7);
        quarterGrid->setVerticalSpacing(0);
        for (int quarter = 0; quarter < 4; ++quarter) {
            QWidget* card = new QWidget(months);
            card->setObjectName(QStringLiteral("internetLaborQuarter_%1").arg(quarter + 1));
            card->setStyleSheet(QStringLiteral(
                "QWidget#internetLaborQuarter_%1{background:#F7FBFF;border:1px solid #C7D9EE;border-radius:4px;}"
            ).arg(quarter + 1));
            QVBoxLayout* cardLayout = new QVBoxLayout(card);
            cardLayout->setContentsMargins(6, 4, 6, 4);
            cardLayout->setSpacing(3);
            QLabel* title = new QLabel(QStringLiteral("第 %1 季度（元）").arg(quarter + 1), card);
            title->setObjectName(QStringLiteral("internetLaborQuarterTitle_%1").arg(quarter + 1));
            title->setAlignment(Qt::AlignCenter);
            title->setStyleSheet(QStringLiteral("color:#164B82;font-size:12px;font-weight:600;border:0;background:transparent;"));
            cardLayout->addWidget(title);
            for (int offset = 0; offset < 3; ++offset) {
                const int month = quarter * 3 + offset + 1;
                const QString id = QStringLiteral("month%1").arg(month);
                QLabel* label = labels.value(id);
                QWidget* cell = cells.value(id);
                if (!label || !cell || !inputs.value(id)) continue;
                label->setText(QStringLiteral("%1 月").arg(month));
                label->setFixedWidth(38);
                label->setWordWrap(false);
                inputs.value(id)->setMinimumWidth(58);
                inputs.value(id)->setFixedHeight(27);
                cell->layout()->setSpacing(2);
                cardLayout->addWidget(cell);
            }
            quarterGrid->addWidget(card, 0, quarter);
            quarterGrid->setColumnStretch(quarter, 1);
        }
        layout->addWidget(months);
        form->addWidget(page);
        return page;
    }

    static QString BlueInlineHtml(QString html, int fontPixels = 13)
    {
        html = CompactPairTables(html);
        // QTextDocument honours the historical HTML width attribute, not CSS
        // max-width. Adapt only the inline copy; exported HTML stays original.
        html.replace(QStringLiteral("<table width='1000'"),
                     QStringLiteral("<table width='100%'"), Qt::CaseInsensitive);
        html.replace(QStringLiteral("cellpadding='6'"),
                     QStringLiteral("cellpadding='2'"), Qt::CaseInsensitive);
        // Keep the engine's words and values. Only replace the archived dark
        // palette colors with readable colors from the existing blue-white UI.
        const QPair<const char*, const char*> colors[] = {
            {"#050f28", "#F7FBFF"}, {"#F0F0F0", "#163A5F"},
            {"#e8e810", "#1768B3"}, {"#01c5e0", "#164B82"},
            {"#d87819", "#315A80"}, {"#f4550c", "#1768B3"},
            {"#e3dfdc", "#163A5F"}, {"#ef63fc", "#1768B3"}
        };
        for (const auto& color : colors)
            html.replace(QLatin1String(color.first), QLatin1String(color.second), Qt::CaseInsensitive);
        html.replace(QStringLiteral("line-height:1.8"), QStringLiteral("line-height:1.25"), Qt::CaseInsensitive);
        const QRegularExpression fontSize(QStringLiteral("font-size\\s*:\\s*(\\d+)px"),
            QRegularExpression::CaseInsensitiveOption);
        QString scaled;int copied=0;
        auto matches=fontSize.globalMatch(html);
        while(matches.hasNext()) {
            const QRegularExpressionMatch match=matches.next();
            scaled+=html.mid(copied,match.capturedStart()-copied);
            const int originalSize=match.captured(1).toInt();
            const int adjusted=qMax(9,qRound(originalSize*fontPixels/14.0));
            scaled+=QStringLiteral("font-size:%1px").arg(adjusted);
            copied=match.capturedEnd();
        }
        if(copied)html=scaled+html.mid(copied);
        const int tableFont=qMax(9,fontPixels-2);
        const QString css=QStringLiteral("<style>html,body{max-width:100%!important;margin:0!important;padding:0!important;}"
            "body{font-family:'Microsoft YaHei UI','Microsoft YaHei',sans-serif;color:#163A5F;font-size:%1px;}"
            "table{border-collapse:collapse;}td,th{padding:2px 4px!important;font-size:%2px;border-bottom:1px solid #C7D9EE;}"
            "p{margin:0;}h2,h3{margin:0;color:#164B82;}"
            "</style>").arg(fontPixels).arg(tableFont);
        const int headEnd=html.indexOf(QStringLiteral("</head>"),0,Qt::CaseInsensitive);
        if(headEnd>=0) {html.insert(headEnd,css);return html;}
        return QStringLiteral("<html><head><meta charset='utf-8'>")+css+
            QStringLiteral("</head><body>")+html+QStringLiteral("</body></html>");
    }

    static void ShowCompleteResult(QTextBrowser* browser, const QString& html)
    {
        browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setProperty("internetLaborOriginalHtml",html);
        QFont font=browser->font();font.setPixelSize(14);browser->setFont(font);
        browser->setHtml(BlueInlineHtml(html,14));
        browser->verticalScrollBar()->setValue(0);
        browser->horizontalScrollBar()->setValue(0);
    }

    static qreal MeasureCompleteResult(QTextBrowser* browser, const QString& html,
                                       int width, int fontPixels)
    {
        QFont font = browser->font();
        font.setPixelSize(fontPixels);
        browser->setFont(font);
        browser->document()->setTextWidth(qMax(1,width));
        browser->setHtml(BlueInlineHtml(html,fontPixels));
        browser->document()->setTextWidth(qMax(1,width));
        return browser->document()->size().height();
    }

    static void SetCompleteResultSize(QTextBrowser* browser, const QString& html,
                                      int width, int fontPixels)
    {
        MeasureCompleteResult(browser,html,width,fontPixels);
        browser->document()->setTextWidth(qMax(1,width));
        browser->verticalScrollBar()->setValue(0);
        browser->horizontalScrollBar()->setValue(0);
    }
};

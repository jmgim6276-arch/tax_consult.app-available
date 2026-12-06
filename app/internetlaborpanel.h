#pragma once

#include <QComboBox>
#include <QPushButton>
#include <QRadioButton>
#include <QButtonGroup>
#include <QDoubleValidator>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QSignalBlocker>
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
#include <QToolButton>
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
        page->setObjectName("internetLaborPanel");
        // Override the workspace's 34px content minimum before fixing the
        // compact controls' outer height. Otherwise QSS paints beyond it.
        page->setStyleSheet(QStringLiteral(
            "QLineEdit,QComboBox{min-height:0px;padding:0 5px;}"
            "QLineEdit:focus,QComboBox:focus{padding:0 4px;}"
            "QPushButton{font-size:13px;background:#FFFFFF;color:#185FAF;border:1px solid #8EB6E5;border-radius:4px;padding:0 12px;}"
            "QPushButton:hover{background:#EFF6FF;border-color:#4C8DD9;}"
            "QPushButton:pressed{background:#DDEEFF;}"
            "QPushButton:focus{border:2px solid #4C8DD9;padding:0 11px;}"
            "QPushButton#internetLaborCalculateMonthly,QPushButton#internetLaborCalculateAnnual{background:#1768B3;color:#FFFFFF;border-color:#1768B3;}"));
        auto layout = new QVBoxLayout(page);
        layout->setContentsMargins(0,0,0,0); layout->setSpacing(2);
        auto row = [page,layout]() {
            auto host = new QWidget(page); auto line = new QHBoxLayout(host);
            line->setContentsMargins(0,0,0,0); line->setSpacing(8);
            layout->addWidget(host); return line;
        };
        auto button = [page](const QString& name,const QString& text) {
            auto control = new QPushButton(text,page); control->setObjectName(name);
            control->ensurePolished();
            control->setMinimumWidth(control->fontMetrics().width(text)+28);
            control->setFixedHeight(qMax(28,control->fontMetrics().height()+6));
            return control;
        };
        for(auto it=inputs.begin();it!=inputs.end();++it) {
            it.value()->setMinimumWidth(58); it.value()->setFixedHeight(26);
            if(QLabel* label=labels.value(it.key())) {
                label->setWordWrap(false); label->setFixedWidth(112);
            }
            if(QWidget* cell=cells.value(it.key()))cell->layout()->setSpacing(4);
        }
        auto heading=row();
        auto title=new QLabel(QStringLiteral("按月预缴算税"),page);
        title->setStyleSheet("color:#164B82;font-size:16px;font-weight:600;");
        heading->addWidget(title); heading->addStretch();
        labels.value("region")->setText(QStringLiteral("所在地区"));
        labels.value("region")->setFixedWidth(60);
        heading->addWidget(cells.value("region"));
        heading->addWidget(new QLabel(QStringLiteral("金额单位：元"),page));
        auto quickRow=heading;
        quickRow->addWidget(new QLabel(QStringLiteral("快捷填写，每月"),page));
        auto quick=new QLineEdit(page); quick->setObjectName("internetLaborQuickIncome");
        quick->setValidator(new QDoubleValidator(0,1e12,2,quick)); quick->setFixedSize(120,26);
        quickRow->addWidget(quick); quickRow->addWidget(new QLabel(QStringLiteral("元"),page));
        auto apply=button("internetLaborQuickApply",QStringLiteral("应用")); quickRow->addWidget(apply);
        auto clear=button("internetLaborClearIncome",QStringLiteral("清空以下每月收入"));
        quickRow->addStretch(); quickRow->addWidget(clear);
        QObject::connect(apply,&QPushButton::clicked,page,[quick,inputs](){
            if(!quick->hasAcceptableInput()){quick->setFocus();return;}
            for(int month=1;month<=12;++month)
                qobject_cast<QLineEdit*>(inputs.value(QStringLiteral("month%1").arg(month)))->setText(quick->text());
        });
        QObject::connect(clear,&QPushButton::clicked,page,[inputs](){
            for(int month=1;month<=12;++month)
                qobject_cast<QLineEdit*>(inputs.value(QStringLiteral("month%1").arg(month)))->setText(QStringLiteral("0.00"));
        });
        auto months=new QWidget(page); months->setObjectName("internetLaborMonthlyIncome");
        auto grid=new QGridLayout(months); grid->setContentsMargins(0,0,0,0);
        grid->setHorizontalSpacing(16); grid->setVerticalSpacing(3);
        for(int month=1;month<=12;++month) {
            const QString id=QStringLiteral("month%1").arg(month);
            labels.value(id)->setText(QStringLiteral("%1月总税前收入").arg(month));
            labels.value(id)->setFixedWidth(102);
            grid->addWidget(cells.value(id),(month-1)/3,(month-1)%3);
            grid->setColumnStretch((month-1)%3,1);
        }
        layout->addWidget(months);
        auto monthlyActions=row(); monthlyActions->addStretch();
        monthlyActions->addWidget(button("internetLaborCalculateMonthly",QStringLiteral("计算税费")));
        monthlyActions->addWidget(button("internetLaborClearMonthly",QStringLiteral("清空结果")));
        monthlyActions->addStretch();
        monthlyActions->addWidget(button("internetLaborExport",QStringLiteral("导出结果")));
        auto monthly=MakeBrowser(page,"internetLaborMonthlyResult",280); layout->addWidget(monthly);
        auto annualTitle=new QLabel(QStringLiteral("汇算清缴算税"),page);
        annualTitle->setStyleSheet("color:#164B82;font-size:16px;font-weight:600;");
        layout->addWidget(annualTitle);
        auto annualTop=row();
        annualTop->addWidget(new QLabel(QStringLiteral("全年从各互联网平台取得的总收入"),page));
        auto total=new QLineEdit(page); total->setObjectName("internetLaborAnnualIncome");
        total->setReadOnly(true); total->setFixedSize(120,26); annualTop->addWidget(total);
        auto updateTotal=[inputs,total](){double value=0;for(int month=1;month<=12;++month)
            value+=qobject_cast<QLineEdit*>(inputs.value(QStringLiteral("month%1").arg(month)))->text().toDouble();
            total->setText(QString::number(value,'f',2));};
        for(int month=1;month<=12;++month)QObject::connect(qobject_cast<QLineEdit*>(inputs.value(QStringLiteral("month%1").arg(month))),
            &QLineEdit::textChanged,page,updateTotal);
        updateTotal(); annualTop->addWidget(new QLabel(QStringLiteral("元"),page)); annualTop->addStretch();
        auto employed=qobject_cast<QComboBox*>(inputs.value("employed"));
        cells.value("employed")->setParent(page);
        cells.value("employed")->hide();
        auto only=new QRadioButton(QStringLiteral("全年只从互联网平台取得收入"),page);
        auto also=new QRadioButton(QStringLiteral("同时还在其他公司上班"),page);
        only->setObjectName("internetLaborOnly");also->setObjectName("internetLaborAlsoEmployed");
        auto group=new QButtonGroup(page);group->addButton(only,0);group->addButton(also,1);
        only->setChecked(employed->currentData().toInt()==0);also->setChecked(employed->currentData().toInt()==1);
        annualTop->addWidget(only);annualTop->addWidget(also);
        QObject::connect(group,QOverload<int>::of(&QButtonGroup::buttonClicked),page,[employed](int value){employed->setCurrentIndex(employed->findData(value));});
        QObject::connect(employed,QOverload<int>::of(&QComboBox::currentIndexChanged),page,[employed,only,also](int){
            only->setChecked(employed->currentData().toInt()==0);also->setChecked(employed->currentData().toInt()==1);
        });
        auto deductions=row();
        const QMap<QString,QString> names={{"salaryAnnual",QStringLiteral("全年税前工资")},{"social",QStringLiteral("每月社保")},
            {"fund",QStringLiteral("每月公积金")},{"special",QStringLiteral("每月专项附加扣除")}};
        for(const QString& id:{QStringLiteral("salaryAnnual"),QStringLiteral("social"),QStringLiteral("fund"),QStringLiteral("special")}) {
            labels.value(id)->setText(names.value(id));
            labels.value(id)->setFixedWidth(id=="special"?112:id=="salaryAnnual"?84:72);
            inputs.value(id)->setMinimumWidth(56);
            // A fixed 20px help button must not cap its horizontal layout's
            // height and shrink the adjacent input. Center just the icon.
            if(auto help=cells.value(id)->findChild<QToolButton*>())
                cells.value(id)->layout()->itemAt(0)->layout()->setAlignment(help,Qt::AlignVCenter);
            if(id!="salaryAnnual")qobject_cast<QLineEdit*>(inputs.value(id))->setReadOnly(true);
            deductions->addWidget(cells.value(id),1);
        }
        auto annualActions=row(); annualActions->addStretch();
        annualActions->addWidget(button("internetLaborCalculateAnnual",QStringLiteral("计算税费")));
        annualActions->addWidget(button("internetLaborClearAnnual",QStringLiteral("清空结果"))); annualActions->addStretch();
        auto annual=MakeBrowser(page,"internetLaborAnnualResult",86); layout->addWidget(annual);
        form->addWidget(page); return page;
    }

    static QTextBrowser* MakeBrowser(QWidget* parent,const char* name,int height)
    {
        auto browser=new QTextBrowser(parent);browser->setObjectName(QLatin1String(name));
        browser->setFixedHeight(height); browser->setMinimumWidth(0);
        browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        browser->document()->setDocumentMargin(2);
        browser->setStyleSheet("QTextBrowser{background:#F7FBFF;color:#163A5F;border:1px solid #C7D9EE;padding:2px;}");
        auto effect=new QGraphicsOpacityEffect(browser);effect->setOpacity(1);browser->setGraphicsEffect(effect);
        auto animation=new QPropertyAnimation(effect,"opacity",browser);
        animation->setObjectName("internetLaborResultAnimation"); animation->setDuration(220);
        animation->setStartValue(0.65);animation->setEndValue(1.0);animation->setEasingCurve(QEasingCurve::OutCubic);
        return browser;
    }

    static void ClearResults(QWidget* page)
    {
        if(!page)return;
        for(const char* name:{"internetLaborMonthlyResult","internetLaborAnnualResult"})
            if(auto browser=page->findChild<QTextBrowser*>(QLatin1String(name))) {
                browser->findChild<QPropertyAnimation*>()->stop();
                static_cast<QGraphicsOpacityEffect*>(browser->graphicsEffect())->setOpacity(1);
                browser->clear();browser->setProperty("internetLaborOriginalHtml",QString());
            }
    }

    static void ShowResult(QWidget* page,const QString& detail,bool monthlyOnly)
    {
        const int split=detail.indexOf(QStringLiteral("</table>"))+8;
        if(split<8)return;
        QString monthly=detail.left(split);
        QString annual=detail.mid(split);
        // Only the two wrapper headings are redundant with the visible section
        // headings. Keep all table cells and every original narrative paragraph.
        const QRegularExpression heading(QStringLiteral("<h3[^>]*>.*?</h3>"),QRegularExpression::DotMatchesEverythingOption);
        monthly.remove(heading);annual.remove(heading);
        for(const char* name:{"internetLaborMonthlyResult","internetLaborAnnualResult"}) {
            auto browser=page->findChild<QTextBrowser*>(QLatin1String(name));
            const bool isMonthly=QLatin1String(name)==QLatin1String("internetLaborMonthlyResult");
            if(!isMonthly && monthlyOnly){browser->clear();browser->setProperty("internetLaborOriginalHtml",QString());continue;}
            const QString html=isMonthly?monthly:annual;
            browser->setProperty("internetLaborOriginalHtml",html);
            SetCompleteResultSize(browser,html,qMax(1,browser->viewport()->width()),14);
            auto animation=browser->findChild<QPropertyAnimation*>();animation->stop();
            static_cast<QGraphicsOpacityEffect*>(browser->graphicsEffect())->setOpacity(1);
            if(!qEnvironmentVariableIntValue("SYY_REDUCE_MOTION"))animation->start();
        }
    }

    static QString BlueInlineHtml(QString html, int fontPixels = 13)
    {
        html = CompactPairTables(html);
        html.replace(QStringLiteral("padding:18px"),QStringLiteral("padding:0px"));
        // QTextDocument honours the historical HTML width attribute, not CSS
        // max-width. Adapt only the inline copy; exported HTML stays original.
        html.replace(QStringLiteral("<table width='1000'"),
                     QStringLiteral("<table width='100%'"), Qt::CaseInsensitive);
        html.replace(QStringLiteral("cellpadding='6'"),
                     QStringLiteral("cellpadding='0'"), Qt::CaseInsensitive);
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
        // Qt 5 rich text treats a unitless line-height as a tiny fixed height.
        // Use its supported percentage form so wrapped lines cannot overlap.
        html.replace(QStringLiteral("line-height:1.8"), QStringLiteral("line-height:110%"), Qt::CaseInsensitive);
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
        const int tableFont=qMax(12,fontPixels-2);
        const QString css=QStringLiteral("<style>html,body{max-width:100%!important;margin:0!important;padding:0!important;}"
            "body{font-family:'Microsoft YaHei UI','Microsoft YaHei',sans-serif;color:#163A5F;font-size:%1px;}"
            "table{border-collapse:collapse;}td,th{padding:0px 3px!important;font-size:%2px;border-bottom:1px solid #C7D9EE;}"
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

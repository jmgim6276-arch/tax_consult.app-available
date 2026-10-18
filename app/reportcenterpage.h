#ifndef REPORTCENTERPAGE_H
#define REPORTCENTERPAGE_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <functional>

// A directory of existing workflows. Owns no financial data or report engine.
class ReportCenterPage : public QWidget
{
public:
    explicit ReportCenterPage(const std::function<void(const QString&, const QString&)>& open,
                              QWidget* parent = nullptr) : QWidget(parent)
    {
        setObjectName("reportCenterPage");
        auto layout = new QVBoxLayout(this);
        layout->setContentsMargins(32, 28, 32, 24);
        layout->setSpacing(8);
        auto title = new QLabel(QStringLiteral("报告中心"), this);
        title->setObjectName("pageTitle"); layout->addWidget(title);
        auto description = new QLabel(QStringLiteral("选择报告，进入对应业务填写资料、生成或查看结果。"), this);
        description->setObjectName("pageDescription"); description->setWordWrap(true);
        layout->addWidget(description); layout->addSpacing(16);
        struct Entry { const char* key; const char* module; const char* report; const char* title; const char* detail; };
        const Entry entries[] = {
            {"financial", "financial-statements", "financial", "财务状况分析报告", "资产负债表与利润表 · 查看分析全文，导出图文或 PPT"},
            {"tax", "financial-statements", "tax", "税务风险评估报告", "财务报表及业务参数 · 查看风险分析，导出图文或 PPT"},
            {"invoices", "purchase-sales-invoices", "invoices", "进销项分析报告", "进项或销项明细 · 生成报告，查看完整图表"},
            {"turnover", "purchase-sales-invoices", "turnover", "商品周转分析报告", "进销项明细及商品设置 · 导出商品周转 Excel"},
            {"closure", "smart-tax", "company-closure", "企业注销报告", "注销时点资产负债余额 · 生成清账方案与报告"},
            {"equity", "smart-tax", "equity-structure", "股权结构评估报告", "股东比例与控制权 · 生成股权结构评估报告"}
        };
        for (const Entry& entry : entries) {
            auto row = new QWidget(this);
            auto rowLayout = new QHBoxLayout(row);
            rowLayout->setContentsMargins(0, 12, 0, 12); rowLayout->setSpacing(20);
            auto text = new QVBoxLayout; text->setSpacing(5);
            auto heading = new QLabel(QString::fromUtf8(entry.title), row);
            heading->setObjectName("statusTitle");
            auto detail = new QLabel(QString::fromUtf8(entry.detail), row);
            detail->setObjectName("pageDescription"); detail->setWordWrap(true);
            text->addWidget(heading); text->addWidget(detail); rowLayout->addLayout(text, 1);
            auto button = new QPushButton(QStringLiteral("进入报告"), row);
            button->setObjectName(QString("reportCenter_%1").arg(entry.key));
            button->setAccessibleName(QString::fromUtf8(entry.title) + QStringLiteral("，进入生成与查看"));
            button->setMinimumSize(116, 38);
            const QString module = entry.module, report = entry.report;
            connect(button, &QPushButton::clicked, this, [open, module, report] { open(module, report); });
            rowLayout->addWidget(button); layout->addWidget(row);
            auto line = new QFrame(this); line->setFrameShape(QFrame::HLine);
            line->setStyleSheet("color: #DDE2E8;"); layout->addWidget(line);
        }
        layout->addStretch();
    }
};
#endif

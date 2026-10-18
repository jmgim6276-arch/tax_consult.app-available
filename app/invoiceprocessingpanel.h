#pragma once

#include "analysisreview.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <functional>
#include <QMessageBox>

// Private presentation for purchase-sales-invoices. File validation, request
// ownership and report generation remain with AnalysisWorkspace/controller.
class InvoiceProcessingAnalysisPanel : public QWidget
{
public:
    explicit InvoiceProcessingAnalysisPanel(QWidget* parent = nullptr) : QWidget(parent)
    {
        setObjectName("invoiceProcessingAnalysisPanel");
        QVBoxLayout* root = new QVBoxLayout(this);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(8);
        QHBoxLayout* headingRow = new QHBoxLayout;
        QLabel* heading = new QLabel(QStringLiteral("导入电子税局的进销项发票记录，生成进销项分析报告"), this);
        heading->setWordWrap(true);
        headingRow->addWidget(heading, 1);
        QPushButton* help = new QPushButton(QStringLiteral("导入说明"), this);
        help->setObjectName("invoiceImportHelp");
        connect(help, &QPushButton::clicked, this, [this] {
            QMessageBox::information(this, QStringLiteral("进销项发票导入说明"), QStringLiteral("选择电子税务局导出的进项或销项 Excel（xls/xlsx）。每次选择后独立显示该侧记录，不需要先填写报告参数。\n选择行业后可生成单侧或进销项合并分析报告。原文件不会被修改。"));
        });
        headingRow->addWidget(help);
        root->addLayout(headingRow);
        // Presentation order is sales then purchases; storage order stays
        // purchase=0, sales=1, matching the existing adapter contract.
        for (int direction : {1, 0})
        {
            const bool purchase = direction == 0;
            const QString title = purchase ? QStringLiteral("进项") : QStringLiteral("销项");
            QHBoxLayout* actions = new QHBoxLayout;
            QPushButton* select = new QPushButton(QStringLiteral("导入%1发票（Excel格式）").arg(title), this);
            select->setObjectName(purchase ? "invoiceImportPurchase" : "invoiceImportSales");
            select->setMinimumHeight(32);
            counts[direction] = new QLabel(QStringLiteral("共 0 条记录"), this);
            counts[direction]->setObjectName(purchase ? "invoicePurchaseCount" : "invoiceSalesCount");
            clearButtons[direction] = new QPushButton(QStringLiteral("清空%1发票记录").arg(title), this);
            clearButtons[direction]->setObjectName(purchase ? "invoiceClearPurchase" : "invoiceClearSales");
            clearButtons[direction]->setEnabled(false);
            actions->addWidget(select);
            actions->addWidget(counts[direction]);
            actions->addStretch();
            actions->addWidget(clearButtons[direction]);
            root->addLayout(actions);
            fileNames[direction] = new QLabel(QStringLiteral("尚未选择文件"), this);
            fileNames[direction]->setTextFormat(Qt::PlainText);
            fileNames[direction]->setWordWrap(true);
            fileNames[direction]->setTextInteractionFlags(Qt::TextSelectableByMouse);
            fileNames[direction]->setVisible(false);

            tables[direction] = new QTableWidget(0, 12, this);
            QTableWidget* table = tables[direction];
            table->setObjectName(purchase ? "invoicePurchaseDetailsTable" : "invoiceSalesDetailsTable");
            table->setHorizontalHeaderLabels(QStringList()
                << QStringLiteral("序号") << QStringLiteral("发票号码")
                << (purchase ? QStringLiteral("销方名称") : QStringLiteral("购方名称"))
                << QStringLiteral("开票日期") << QStringLiteral("商品名称")
                << QStringLiteral("金额") << QStringLiteral("税率") << QStringLiteral("税额")
                << QStringLiteral("价税合计") << QStringLiteral("票种")
                << QStringLiteral("状态") << QStringLiteral("开票人"));
            table->verticalHeader()->hide();
            table->setMinimumHeight(100);
            table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Ignored);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->setSelectionBehavior(QAbstractItemView::SelectRows);
            table->setWordWrap(false);
            table->setTextElideMode(Qt::ElideNone);
            table->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
            table->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
            table->horizontalHeader()->setMinimumSectionSize(42);
            const int widths[] = {42, 110, 130, 88, 130, 88, 60, 88, 96, 76, 60, 76};
            for (int column = 0; column < 12; ++column) table->setColumnWidth(column, widths[column]);
            root->addWidget(table, 1);
            connect(select, &QPushButton::clicked, this, [this, direction, title] {
                const QString path = QFileDialog::getOpenFileName(this,
                    QStringLiteral("导入%1发票").arg(title), QString(),
                    QStringLiteral("Excel 文件 (*.xls *.xlsx)"));
                // Cancel leaves both file selections and preview untouched.
                if (!path.isEmpty() && selectFile) selectFile(direction, path);
            });
            connect(clearButtons[direction], &QPushButton::clicked, this, [this, direction] {
                if (clearFile) clearFile(direction);
            });
        }
    }

    void SetFile(int direction, const QString& path)
    {
        if (direction < 0 || direction > 1) return;
        fileNames[direction]->setText(path.isEmpty() ? QStringLiteral("尚未选择文件") : QFileInfo(path).fileName());
        fileNames[direction]->setToolTip(path);
        clearButtons[direction]->setToolTip(path);
        clearButtons[direction]->setEnabled(!path.isEmpty());
    }

    void SetPreview(const InvoicePreviewData& preview)
    {
        for (int direction = 0; direction < 2; ++direction)
        {
            const QVector<QStringList>& rows = direction == 0 ? preview.purchaseRows : preview.salesRows;
            const int total = direction == 0 ? preview.purchaseCount : preview.salesCount;
            QTableWidget* table = tables[direction];
            table->setUpdatesEnabled(false);
            table->setRowCount(rows.size());
            for (int row = 0; row < rows.size(); ++row)
                for (int column = 0; column < 12; ++column)
                {
                    QTableWidgetItem* item = new QTableWidgetItem(rows.at(row).value(column));
                    item->setToolTip(item->text());
                    table->setItem(row, column, item);
                }
            table->setUpdatesEnabled(true);
            counts[direction]->setText(QStringLiteral("共 %1 条记录").arg(total)
                + (total > rows.size() ? QStringLiteral(" · 仅预览前 %1 条，报告保留完整数据").arg(rows.size()) : QString()));
        }
    }

    std::function<void(int, const QString&)> selectFile;
    std::function<void(int)> clearFile;
    QTableWidget* tables[2] = {nullptr, nullptr};
    QLabel* counts[2] = {nullptr, nullptr};
    QLabel* fileNames[2] = {nullptr, nullptr};
    QPushButton* clearButtons[2] = {nullptr, nullptr};
};

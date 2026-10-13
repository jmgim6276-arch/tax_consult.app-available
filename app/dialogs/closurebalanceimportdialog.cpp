#include "closurebalanceimportdialog.h"
#include "closurebalanceimport.h"
#include "businessworkbookreader.h"
#include "smarttaxengine.h"
#include "workauthorization.h"
#include <QThread>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>
#include <QLabel>
#include <QCheckBox>
#include <QPushButton>
#include <QFileDialog>
#include <QFileInfo>
#include <QTimer>
#include <QSet>
class ClosureBalanceReadThread : public QThread {
public:
    QString path,error;FinancialWorkbook workbook;bool ok=false;
    void run() override {BusinessWorkbookReader reader;ok=reader.Read(path,workbook,error);}
};
ClosureBalanceImportDialog::ClosureBalanceImportDialog(QWidget* parent):QDialog(parent)
{
    setObjectName("closureBalanceImport");setWindowTitle(QStringLiteral("注销财报 · 核对后回填"));resize(1080,740);
    auto layout=new QVBoxLayout(this);
    auto instruction=new QLabel(QStringLiteral("1. 选择财报与资产负债表页，核对企业、期间及期末列。2. 明确原表单位。3. 选下方科目，再点击原表期末金额，或用方向键选中后按回车调整映射。固定资产需核对净额；缺项不会补零。"),this);instruction->setWordWrap(true);layout->addWidget(instruction);
    auto actions=new QHBoxLayout;layout->addLayout(actions);
    m_open=new QPushButton(QStringLiteral("选择 Excel / PDF"),this);m_open->setObjectName("closureChooseFile");actions->addWidget(m_open);
    m_sheet=new QComboBox(this);m_sheet->setObjectName("closureSheet");m_sheet->setMinimumContentsLength(12);actions->addWidget(m_sheet,1);
    m_unit=new QComboBox(this);m_unit->setObjectName("closureUnit");m_unit->addItem(QStringLiteral("原表单位：请选择"),0);m_unit->addItem(QStringLiteral("原表：元"),1);m_unit->addItem(QStringLiteral("原表：万元"),10000);actions->addWidget(m_unit);
    m_sheet->setAccessibleName(QStringLiteral("原表工作表"));m_unit->setAccessibleName(QStringLiteral("原表金额单位"));
    m_path=new QLabel(this);m_path->setTextFormat(Qt::PlainText);m_path->setWordWrap(true);m_path->setTextInteractionFlags(Qt::TextSelectableByMouse);layout->addWidget(m_path);
    m_cellText=new QLabel(this);m_cellText->setObjectName("closureCellText");m_cellText->setTextFormat(Qt::PlainText);m_cellText->setWordWrap(true);m_cellText->setTextInteractionFlags(Qt::TextSelectableByMouse|Qt::TextSelectableByKeyboard);layout->addWidget(m_cellText);
    auto split=new QSplitter(Qt::Vertical,this);layout->addWidget(split,1);
    m_source=new QTableWidget(split);m_source->setObjectName("closureSource");m_source->setEditTriggers(QAbstractItemView::NoEditTriggers);m_source->setSelectionMode(QAbstractItemView::SingleSelection);m_source->horizontalHeader()->setDefaultSectionSize(140);
    m_preview=new QTableWidget(18,4,split);m_preview->setObjectName("closureMapping");m_preview->setHorizontalHeaderLabels({QStringLiteral("注销科目"),QStringLiteral("原单元格"),QStringLiteral("回填金额（元）"),QStringLiteral("核对状态")});m_preview->setEditTriggers(QAbstractItemView::NoEditTriggers);m_preview->setSelectionBehavior(QAbstractItemView::SelectRows);m_preview->setSelectionMode(QAbstractItemView::SingleSelection);m_preview->horizontalHeader()->setStretchLastSection(true);m_preview->setColumnWidth(0,145);m_preview->setColumnWidth(1,120);m_preview->setColumnWidth(2,140);
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="company-closure")for(const auto& field:scenario.fields)if(field.kind==SmartTaxField::Money){const int row=m_fields.size();m_fields<<field.id;m_preview->setItem(row,0,new QTableWidgetItem(field.label));}
    auto clear=new QPushButton(QStringLiteral("取消选中科目的映射"),this);clear->setObjectName("closureClearMapping");layout->addWidget(clear,0,Qt::AlignLeft);
    m_status=new QLabel(this);m_status->setObjectName("closureImportStatus");m_status->setWordWrap(true);layout->addWidget(m_status);
    m_confirm=new QCheckBox(QStringLiteral("已核对企业、期间、期末列、单位及全部映射"),this);m_confirm->setObjectName("closureReviewed");layout->addWidget(m_confirm);
    auto consequence=new QLabel(QStringLiteral("确认后，未映射科目将清空为待填；回填不自动执行分析。取消不会修改当前表单。"),this);consequence->setWordWrap(true);layout->addWidget(consequence);
    auto footer=new QHBoxLayout;layout->addLayout(footer);footer->addStretch();auto cancel=new QPushButton(QStringLiteral("取消"),this);footer->addWidget(cancel);m_apply=new QPushButton(QStringLiteral("确认回填"),this);m_apply->setObjectName("closureApply");footer->addWidget(m_apply);m_apply->setEnabled(false);
    for(auto button:findChildren<QPushButton*>()){button->setAutoDefault(false);button->setDefault(false);}
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    connect(m_open,&QPushButton::clicked,this,[this](){const auto path=QFileDialog::getOpenFileName(this,QStringLiteral("选择注销时点的财报"),QString(),"Financial statements (*.xlsx *.xls *.pdf)");if(!path.isEmpty())Start(path);});
    connect(m_sheet,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){ChangeSheet();});
    connect(m_unit,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Refresh();});
    m_source->setAccessibleName(QStringLiteral("原表单元格；选中后回车映射到下方科目"));m_preview->setAccessibleName(QStringLiteral("注销科目与回填金额核对表"));
    const auto mapCell=[this](int row,int column){const int selected=m_preview->currentRow();if(selected<0 || selected>=m_fields.size()){m_status->setText(QStringLiteral("先选择下方需要回填的注销科目。"));return;}m_mapping[m_fields[selected]]=QPoint(column,row);Refresh();};
    connect(m_source,&QTableWidget::cellClicked,this,mapCell);
    connect(m_source,&QTableWidget::cellActivated,this,mapCell);
    connect(m_source,&QTableWidget::currentCellChanged,this,[this](int row,int column,int,int){
        const auto item=m_source->item(row,column);
        m_cellText->setText(item?QStringLiteral("原单元格 R%1C%2：%3").arg(row+1).arg(column+1).arg(item->text()):QString());
    });
    connect(clear,&QPushButton::clicked,this,[this](){const int row=m_preview->currentRow();if(row>=0){m_mapping.remove(m_fields[row]);Refresh();}});
    connect(m_confirm,&QCheckBox::toggled,this,[this](bool checked){m_apply->setEnabled(checked && m_preview->property("valid").toBool() && !m_values.isEmpty());});
    connect(m_apply,&QPushButton::clicked,this,&ClosureBalanceImportDialog::Confirm);
    auto timer=new QTimer(this);connect(timer,&QTimer::timeout,this,[this](){if(m_authorization && !m_authorization->Allows("smart-tax")){m_values.clear();reject();}});timer->start(100);
    Refresh();
}
bool ClosureBalanceImportDialog::Start(const QString& path)
{
    if(m_worker || (m_authorization && !m_authorization->Allows("smart-tax")))return false;
    m_workbook=FinancialWorkbook();m_mapping.clear();m_values.clear();m_sheet->clear();m_source->clearContents();m_source->setRowCount(0);Refresh();
    m_path->setText(QFileInfo(path).fileName());m_open->setEnabled(false);m_status->setText(QStringLiteral("正在解析；可取消退出，表单尚未改动。"));
    auto worker=new ClosureBalanceReadThread;worker->path=path;m_worker=worker;
    // Worker owns no dialog data; close/cancel detaches safely until its bounded reader returns.
    connect(worker,&QThread::finished,this,[this,worker](){m_worker=nullptr;m_open->setEnabled(true);if(m_authorization && !m_authorization->Allows("smart-tax"))return;if(worker->ok)SetWorkbook(worker->workbook,QFileInfo(worker->path).fileName());else m_status->setText(QStringLiteral("导入失败：")+worker->error);});
    connect(worker,&QThread::finished,worker,&QObject::deleteLater);worker->start();return true;
}
void ClosureBalanceImportDialog::SetWorkbook(const FinancialWorkbook& workbook,const QString& source)
{
    m_sheet->blockSignals(true);m_sheet->clear();m_workbook=workbook;m_path->setText(source);
    for(int i=0;i<workbook.SheetCount();++i)m_sheet->addItem(workbook.SheetAt(i)->Name(),i);
    m_sheet->blockSignals(false);ChangeSheet();
}
void ClosureBalanceImportDialog::ChangeSheet()
{
    m_mapping.clear();m_source->clear();m_source->setRowCount(0);m_source->setColumnCount(0);m_cellText->clear();m_unit->setCurrentIndex(0);
    const auto sheet=m_workbook.SheetAt(m_sheet->currentIndex());
    if(!sheet){Refresh();return;}
    if(qint64(sheet->lastRow())*sheet->lastColumn()>50000 || sheet->lastRow()>2000 || sheet->lastColumn()>100){Refresh();m_status->setText(QStringLiteral("所选页超过预览范围（2,000 行、100 列且不超过 50,000 格），请提供独立资产负债表。"));return;}
    m_source->setRowCount(sheet->lastRow());m_source->setColumnCount(sheet->lastColumn());
    for(int row=0;row<sheet->lastRow();++row)for(int col=0;col<sheet->lastColumn();++col){const auto text=sheet->readText(row,col);if(!text.isEmpty()){auto item=new QTableWidgetItem(text);item->setToolTip(text);m_source->setItem(row,col,item);}}
    m_source->setCurrentCell(0,0);
    m_mapping=ClosureBalanceImport::Suggest(*sheet);Refresh();
}
void ClosureBalanceImportDialog::Refresh()
{
    m_confirm->setChecked(false);m_apply->setEnabled(false);m_values.clear();bool valid=true;QSet<QString> used;
    const auto sheet=m_workbook.SheetAt(m_sheet->currentIndex());
    for(int row=0;row<m_fields.size();++row){const auto id=m_fields[row];QString source,amount,status=QStringLiteral("未映射：回填后需手填，不补 0");
        if(sheet && m_mapping.contains(id)){
            const auto cell=m_mapping[id];source=QString("R%1C%2").arg(cell.y()+1).arg(cell.x()+1);double yuan=0;QString error;
            bool ok=ClosureBalanceImport::Amount(*sheet,cell,m_unit->currentData().toDouble(),yuan,error);
            if(used.contains(source)){ok=false;error=QStringLiteral("同一单元格不能重复映射多个科目。");}used.insert(source);
            if(ok)for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="company-closure")for(const auto& field:scenario.fields)if(field.id==id && (yuan<field.minimum || yuan>field.maximum)){ok=false;error=QStringLiteral("超出该科目允许范围。");}
            if(ok){m_values[id]=yuan;amount=QString::number(yuan,'f',2);status=yuan==0?QStringLiteral("原表数值为 0，待核对"):QStringLiteral("已取期末候选，待核对");}else{valid=false;status=error;}
        }
        m_preview->setItem(row,1,new QTableWidgetItem(source));m_preview->setItem(row,2,new QTableWidgetItem(amount));m_preview->setItem(row,3,new QTableWidgetItem(status));
    }
    m_preview->setProperty("valid",valid);m_status->setText(QStringLiteral("可回填 %1 / 18 项。自动候选仅匹配明确的科目和期末表头；请逐项核对原表，不能将预览当成已核准余额。").arg(m_values.size()));
}
void ClosureBalanceImportDialog::Confirm()
{
    if(m_worker || !m_confirm->isChecked() || !m_preview->property("valid").toBool() || m_values.isEmpty() || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    accept();
}

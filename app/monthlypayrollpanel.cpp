#include "customererror.h"
#include "monthlypayrollpanel.h"
#include "inputfeedback.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QSaveFile>
#include <QStandardPaths>
#include <QMenu>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QTimer>
#include <QThread>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QShowEvent>
#include <QHideEvent>
#include <QDir>
#include <QDateTime>

namespace {
class ImportThread : public QThread {
public:
    QString path,error;QList<MonthlyEmployeePayroll::Input> inputs;bool ok=false;
    ImportThread(const QString& source,QObject* parent):QThread(parent),path(source){}
    void run() override {ok=MonthlyEmployeeIo::Read(path,inputs,error);}
};
QString Money(qint64 value){return MonthlyEmployeePayroll::Money(value);}
class MoneyDelegate : public QStyledItemDelegate {
public:
    explicit MoneyDelegate(QObject* parent):QStyledItemDelegate(parent){}
    void paint(QPainter* painter,const QStyleOptionViewItem& option,const QModelIndex& index) const override {
        QStyleOptionViewItem fit(option);initStyleOption(&fit,index);
        if(index.column()>0) {
            QFont font=fit.font;font.setPixelSize(11);
            while(font.pixelSize()>9 && QFontMetrics(font).width(fit.text)>fit.rect.width()-8)font.setPixelSize(font.pixelSize()-1);
            fit.font=font;
        }
        QStyledItemDelegate::paint(painter,fit,index);
    }
};
}
MonthlyPayrollPanel::MonthlyPayrollPanel(MonthlyEmployeePayroll::BasicMode mode,bool allowPagination,QWidget* parent)
    :QWidget(parent),m_mode(mode),m_allowPagination(allowPagination)
{
    setObjectName("monthlyPayrollPanel");setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    setStyleSheet(QStringLiteral("QWidget#monthlyPayrollPanel{background:#FFFFFF;}"
        "QLabel{color:#164B82;font-size:12px;background:transparent;}"
        "QPushButton{border:1px solid #9EC3E8;border-radius:4px;background:white;color:#185FAF;padding:3px 10px;font-size:13px;min-height:24px;}"
        "QPushButton:hover{background:#E8F1FF;}QPushButton:pressed{background:#C9DEFF;}"
        "QPushButton:focus{border:2px solid #1F6FEB;}QPushButton:disabled{background:#F3F5F7;color:#7B8590;border-color:#D6DCE3;}"
        "QPushButton#monthlyCalculate,QPushButton#monthlyExport{background:#1F6FEB;color:white;border-color:#1F6FEB;}"
        "QPushButton#monthlyCalculate:hover,QPushButton#monthlyExport:hover{background:#195FC9;}"
        "QPushButton#monthlyExport:disabled{background:#E1E5EA;color:#596572;border-color:#D6DCE3;}"
        "QTableWidget{background:white;alternate-background-color:#F3F7FC;border:1px solid #C7D9EE;gridline-color:#DDE7F1;selection-background-color:#DCEBFF;selection-color:#17212B;font-size:11px;color:#17212B;}"
        "QHeaderView::section{background:#E8F1FF;color:#164B82;border:0;border-right:1px solid #C7D9EE;border-bottom:1px solid #C7D9EE;padding:2px;font-size:11px;font-weight:600;}"));
    auto root=new QVBoxLayout(this);root->setContentsMargins(8,0,8,0);root->setSpacing(6);
    const QStringList instructions={
        QStringLiteral("1）在扣缴端“综合所得申报 → 税款计算”导出员工前期申报数据，再从下方导入。金额单位：元。"),
        QStringLiteral("2）累计收入、减除费用、专项扣除、附加扣除和已缴税额按同一员工、同一单位、同一年度核对。"),
        QStringLiteral("3）社保、公积金、附加扣除填写本期个人承担金额；导入后的金额可修改，无金额明确填0。"),
        QStringLiteral("4）填写发放工资可算到手工资；填写到手工资可倒算发放工资。修改输入后须重新测算。")};
    for(int i=0;i<instructions.size();++i){auto label=new QLabel(instructions[i],this);label->setObjectName("monthlyInstruction"+QString::number(i));label->setWordWrap(true);root->addWidget(label);}
    auto top=new QHBoxLayout;top->setSpacing(12);
    auto button=[&](const QString& title,const char* name,QHBoxLayout* row){auto b=new QPushButton(title,this);b->setObjectName(name);b->setCursor(Qt::PointingHandCursor);b->setFocusPolicy(Qt::StrongFocus);row->addWidget(b);return b;};
    m_importButton=button(QStringLiteral("导入综合所得申报数据"),"monthlyImport",top);
    auto clearGross=button(QStringLiteral("清空发放工资列"),"monthlyClearGross",top);
    auto clearNet=button(QStringLiteral("清空到手工资列"),"monthlyClearNet",top);top->addStretch();root->addLayout(top);
    m_table=new QTableWidget(this);m_table->setObjectName("monthlyEmployeeTable");m_table->setAccessibleName(QStringLiteral("逐月工资12列表；累计和本期工资金额单位元"));
    m_table->setColumnCount(12);QStringList headers=MonthlyEmployeeIo::Headers();
    for(QString& text:headers)if(text.size()>4)text.insert(text.size()-2,'\n');m_table->setHorizontalHeaderLabels(headers);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);m_table->horizontalHeader()->setMinimumSectionSize(0);
    m_table->horizontalHeader()->setFixedHeight(38);m_table->verticalHeader()->hide();
    m_table->verticalHeader()->setDefaultSectionSize(30);m_table->setAlternatingRowColors(true);
    m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_table->setWordWrap(true);m_table->setTextElideMode(Qt::ElideNone);m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setItemDelegate(new MoneyDelegate(m_table));
    m_table->setContextMenuPolicy(Qt::CustomContextMenu);m_table->installEventFilter(this);root->addWidget(m_table,1);
    auto paging=new QHBoxLayout;paging->setSpacing(8);
    m_summary=new QLabel(this);m_summary->setObjectName("monthlySummary");m_summary->setWordWrap(true);paging->addWidget(m_summary,1);
    m_previous=button(QStringLiteral("上一页"),"monthlyPrevious",paging);
    m_pageLabel=new QLabel(this);m_pageLabel->setObjectName("monthlyPageLabel");paging->addWidget(m_pageLabel);
    m_next=button(QStringLiteral("下一页"),"monthlyNext",paging);root->addLayout(paging);
    auto bottom=new QHBoxLayout;bottom->setSpacing(24);bottom->addStretch();
    m_calculate=button(QStringLiteral("测算"),"monthlyCalculate",bottom);m_calculate->setFixedWidth(150);
    m_export=button(QStringLiteral("导出为 Excel"),"monthlyExport",bottom);m_export->setFixedWidth(150);
    auto clearAll=button(QStringLiteral("清空以上内容"),"monthlyClearAll",bottom);clearAll->setFixedWidth(150);bottom->addStretch();root->addLayout(bottom);
    m_status=new QLabel(this);m_status->setObjectName("monthlyStatus");m_status->setAccessibleName(QStringLiteral("逐月测算状态"));m_status->setWordWrap(true);root->addWidget(m_status);
    connect(m_table,&QTableWidget::cellChanged,this,&MonthlyPayrollPanel::Changed);
    connect(m_previous,&QPushButton::clicked,this,[this](){--m_page;Refresh();});
    connect(m_next,&QPushButton::clicked,this,[this](){++m_page;Refresh();});
    connect(clearGross,&QPushButton::clicked,this,[this](){ClearColumn(6);});
    connect(clearNet,&QPushButton::clicked,this,[this](){ClearColumn(7);});
    connect(clearAll,&QPushButton::clicked,this,&MonthlyPayrollPanel::ClearAll);
    connect(m_calculate,&QPushButton::clicked,this,[this](){
        if (!Authorized() || m_import) return;
        if (!Calculate())
            InputFeedback::Show(this, m_cells.isEmpty()
                ? QStringLiteral("请先导入综合所得申报数据，或在表格中右键添加员工并填写工资。")
                : m_status->text());
    });
    connect(m_importButton,&QPushButton::clicked,this,[this](){
        if(!Authorized())return;
        const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入员工前期申报数据"),QString(),QStringLiteral("Excel 文件 (*.xls *.xlsx)"));
        if(!path.isEmpty())StartImport(path);
    });
    connect(m_export,&QPushButton::clicked,this,[this](){
        if(!Authorized() || !m_result.ok)return;
        QString path=QFileDialog::getSaveFileName(this,QStringLiteral("导出逐月工资测算结果"),
            QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QStringLiteral("逐月工资测算_%1.xlsx").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"))),QStringLiteral("Excel 工作簿 (*.xlsx)"));
        if(path.isEmpty())return;if(!path.endsWith(".xlsx",Qt::CaseInsensitive))path+=".xlsx";
        QString error;if(!SaveResult(path,&error)) CustomerError::Show(this,error);else m_status->clear();
    });
    connect(m_table,&QTableWidget::customContextMenuRequested,this,[this](const QPoint& point){
        QMenu menu(this);auto add=menu.addAction(QStringLiteral("添加员工（Ctrl+Insert）"));auto remove=menu.addAction(QStringLiteral("删除当前员工"));
        auto download=menu.addAction(QStringLiteral("下载12列输入模板"));
        add->setEnabled(m_cells.size()<200 && !m_import);remove->setEnabled(m_table->currentRow()>=0 && !m_import);
        const QAction* action=menu.exec(m_table->viewport()->mapToGlobal(point));
        if(action==add)AddEmployee();
        else if(action==remove){const int row=m_page*m_pageSize+m_table->currentRow();if(row>=0 && row<m_cells.size()){m_cells.removeAt(row);m_netInput.removeAt(row);Invalidate();Refresh();}}
        else if(action==download){QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存逐月输入模板"),QStringLiteral("逐月工资输入模板.xlsx"),QStringLiteral("Excel 工作簿 (*.xlsx)"));
            if(!path.isEmpty()){if(!path.endsWith(".xlsx",Qt::CaseInsensitive))path+=".xlsx";QSaveFile file(path);const QByteArray bytes=MonthlyEmployeeIo::Workbook({},nullptr,m_mode);if(bytes.isEmpty() || !file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) CustomerError::Show(this,CustomerError::Save());}}
    });
    Invalidate(QStringLiteral("请导入前期申报数据；也可右键表格添加员工，填写本期工资后测算。"));Refresh();
}
MonthlyPayrollPanel::~MonthlyPayrollPanel(){if(m_import)m_import->wait();}
bool MonthlyPayrollPanel::Authorized() const {return !m_authorized || m_authorized();}
void MonthlyPayrollPanel::SetActive(bool active)
{
    if(m_active!=active){m_active=active;++m_revision;}
}
void MonthlyPayrollPanel::SetInputs(const QList<MonthlyEmployeePayroll::Input>& inputs)
{
    if(inputs.size()>(m_allowPagination?200:10)){m_status->setText(QStringLiteral("员工数超过本页上限；原数据未改变。"));return;}
    m_cells.clear();m_netInput.clear();
    for(const auto& input:inputs){m_cells<<QStringList{input.name,Money(input.priorGross),Money(input.basic),Money(input.priorSocial),Money(input.priorSpecial),Money(input.priorPaid),
        input.amount>=0 && !input.netToGross?Money(input.amount):QString(),input.amount>=0 && input.netToGross?Money(input.amount):QString(),Money(input.social),Money(input.fund),Money(input.special),QString()};m_netInput<<input.netToGross;}
    m_page=0;Invalidate(QStringLiteral("共 %1 位员工，请核对前期累计与本期扣除后测算。").arg(inputs.size()));Refresh();
}
void MonthlyPayrollPanel::AddEmployee()
{
    if(m_import || m_cells.size()>=(m_allowPagination?200:10))return;
    m_cells<<QStringList{QString(),"0.00","0.00","0.00","0.00","0.00",QString(),QString(),"0.00","0.00","0.00",QString()};
    m_netInput<<false;m_page=(m_cells.size()-1)/m_pageSize;Invalidate();Refresh();m_table->setCurrentCell(m_table->rowCount()-1,0);
}
void MonthlyPayrollPanel::Invalidate(const QString& message)
{
    ++m_revision;m_result=MonthlyEmployeePayroll::Result();m_export->setEnabled(false);
    for(int i=0;i<m_cells.size();++i){m_cells[i][11].clear();m_cells[i][m_netInput[i]?6:7].clear();}
    m_summary->setText(QStringLiteral("共 %1 位员工　金额单位：元").arg(m_cells.size()));
    m_status->setText(message.isEmpty()?QStringLiteral("输入已更新，请重新测算。累计为上期，本期增加5000元减除费用，全年最多60000元。"):message);emit ResultChanged();
}
void MonthlyPayrollPanel::Changed(int row,int column)
{
    if(m_refreshing || row<0 || column<0 || column==11)return;
    const int source=m_page*m_pageSize+row;if(source>=m_cells.size())return;
    m_cells[source][column]=m_table->item(row,column)->text();
    if(column==6 || column==7)m_netInput[source]=column==7;
    Invalidate();Refresh();
}
void MonthlyPayrollPanel::ClearColumn(int column)
{
    for(int row=0;row<m_cells.size();++row)m_cells[row][column].clear();Invalidate();Refresh();
}
void MonthlyPayrollPanel::ClearAll(){m_cells.clear();m_netInput.clear();m_page=0;Invalidate(QStringLiteral("已清空以上内容。"));Refresh();}
bool MonthlyPayrollPanel::Inputs(QList<MonthlyEmployeePayroll::Input>& inputs,QString& error) const
{
    for(int row=0;row<m_cells.size();++row) {
        MonthlyEmployeePayroll::Input input;input.name=m_cells[row][0].trimmed();input.netToGross=m_netInput[row];
        qint64* fields[]={nullptr,&input.priorGross,&input.basic,&input.priorSocial,&input.priorSpecial,&input.priorPaid,
                         nullptr,nullptr,&input.social,&input.fund,&input.special};
        for(int col=1;col<11;++col)if(fields[col] && !MonthlyEmployeePayroll::ParseMoney(m_cells[row][col],*fields[col])) {
            error=QStringLiteral("第 %1 行“%2”须填写非负金额，最多两位小数；无金额填0。").arg(row+1).arg(MonthlyEmployeeIo::Headers()[col]);return false;
        }
        if(!MonthlyEmployeePayroll::ParseMoney(m_cells[row][input.netToGross?7:6],input.amount)) {
            error=QStringLiteral("第 %1 行请填写发放工资或到手工资，金额须非负且最多两位小数。").arg(row+1);return false;
        }
        inputs<<input;
    }
    return true;
}
bool MonthlyPayrollPanel::Calculate()
{
    if(!Authorized()){Invalidate(QStringLiteral("智能算税权限已失效，请重新登录。"));Refresh();return false;}
    if(m_import)return false;
    Invalidate();QList<MonthlyEmployeePayroll::Input> inputs;QString error;
    if(!Inputs(inputs,error)){m_status->setText(error);Refresh();return false;}
    m_result=MonthlyEmployeePayroll::Calculate(inputs,m_mode);
    if(!m_result.ok){m_status->setText(m_result.error);Refresh();return false;}
    for(int row=0;row<m_result.rows.size();++row){const auto& output=m_result.rows[row];m_cells[row][6]=Money(output.gross);m_cells[row][7]=Money(output.net);m_cells[row][11]=Money(output.tax);}
    m_summary->setText(QStringLiteral("共 %1 人　发放合计 %2 元　到手合计 %3 元　本期预扣合计 %4 元")
        .arg(m_cells.size()).arg(Money(m_result.gross),Money(m_result.net),Money(m_result.tax)));
    m_status->setText(QStringLiteral("工资与预扣税额按分计算。%1")
        .arg(m_mode==MonthlyEmployeePayroll::PriorPeriodBasic?QStringLiteral("累计为上期，本期减除费用增加5000元，全年最多60000元。"):
             QStringLiteral("累计减除费用为本期累计值。")));
    m_export->setEnabled(true);Refresh();emit ResultChanged();return true;
}
QString MonthlyPayrollPanel::ResultHtml() const {return MonthlyEmployeeIo::Html(m_result,m_mode);}
bool MonthlyPayrollPanel::SaveResult(const QString& path,QString* error) const
{
    if(!Authorized() || !m_result.ok){if(error)*error=QStringLiteral("当前没有可导出的有效结果，请重新测算。");return false;}
    QList<MonthlyEmployeePayroll::Input> inputs;for(const auto& row:m_result.rows)inputs<<row.input;
    const QByteArray bytes=path.endsWith(".xlsx",Qt::CaseInsensitive)?MonthlyEmployeeIo::Workbook(inputs,&m_result,m_mode,error):ResultHtml().toUtf8();
    if(bytes.isEmpty())return false;
    QSaveFile file(path);if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()){if(error)*error=CustomerError::Save();return false;}return true;
}
bool MonthlyPayrollPanel::StartImport(const QString& path)
{
    if(!Authorized() || m_import || !m_active)return false;
    const quint64 revision=++m_revision;auto worker=new ImportThread(path,this);m_import=worker;
    m_importButton->setEnabled(false);m_calculate->setEnabled(false);m_export->setEnabled(false);
    m_status->setText(QStringLiteral("正在读取申报数据，请稍候…"));
    connect(worker,&QThread::finished,this,[this,worker,revision](){
        m_import=nullptr;m_importButton->setEnabled(true);m_calculate->setEnabled(true);
        if(revision!=m_revision || !m_active || !Authorized()){m_export->setEnabled(m_result.ok && Authorized());worker->deleteLater();return;}
        if(worker->ok)SetInputs(worker->inputs);
        else {
            m_status->clear();
            m_export->setEnabled(m_result.ok);
            auto hint = InputFeedback::PayrollGuidance(worker->error);
            if (hint.isEmpty()) hint = CustomerError::Safe(worker->error,
                QStringLiteral("请核对综合所得申报表的表头和行列格式。"));
            CustomerError::Show(this, hint + QStringLiteral("\n原数据已保留。"));
        }
        worker->deleteLater();
    });worker->start();return true;
}
void MonthlyPayrollPanel::Refresh()
{
    m_refreshing=true;const QSignalBlocker blocker(m_table);
    const int available=qMax(90,m_table->viewport()->height());
    QFont nameFont=m_table->font();nameFont.setPixelSize(11);const QFontMetrics nameMetrics(nameFont);
    int rowHeight=30;const int nameWidth=qMax(24,m_table->viewport()->width()*64/1000-8);
    for(const auto& cells:m_cells)rowHeight=qMax(rowHeight,nameMetrics.boundingRect(QRect(0,0,nameWidth,10000),Qt::TextWordWrap,cells[0]).height()+8);
    m_table->verticalHeader()->setDefaultSectionSize(rowHeight);
    m_pageSize=m_allowPagination?qMax(1,available/rowHeight):10;
    const int pages=qMax(1,(m_cells.size()+m_pageSize-1)/m_pageSize);m_page=qBound(0,m_page,pages-1);
    const int first=m_page*m_pageSize,count=qMin(m_pageSize,m_cells.size()-first);
    m_table->setRowCount(qMax(0,count));
    for(int row=0;row<count;++row)for(int col=0;col<12;++col) {
        auto item=new QTableWidgetItem(m_cells[first+row][col]);
        item->setTextAlignment(col==0?Qt::AlignLeft|Qt::AlignVCenter:Qt::AlignRight|Qt::AlignVCenter);
        if(col==11)item->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
        if(col==11 || col==(m_netInput[first+row]?6:7))item->setBackground(QColor("#E8F1FF"));
        m_table->setItem(row,col,item);
    }
    const int weights[]={64,86,86,86,86,86,88,88,78,78,80,94};const int total=1000;
    const int width=m_table->viewport()->width();int used=0;
    for(int col=0;col<12;++col){const int size=col==11?width-used:width*weights[col]/total;m_table->setColumnWidth(col,size);used+=size;}
    m_previous->setEnabled(m_page>0);m_next->setEnabled(m_page+1<pages);
    m_previous->setVisible(pages>1);m_next->setVisible(pages>1);m_pageLabel->setVisible(pages>1);
    m_pageLabel->setText(QStringLiteral("%1 / %2 页").arg(m_page+1).arg(pages));m_table->horizontalScrollBar()->setValue(0);m_table->verticalScrollBar()->setValue(0);
    m_refreshing=false;
}
void MonthlyPayrollPanel::resizeEvent(QResizeEvent* event){QWidget::resizeEvent(event);QTimer::singleShot(0,this,[this](){Refresh();});}
void MonthlyPayrollPanel::showEvent(QShowEvent* event){QWidget::showEvent(event);SetActive(true);}
void MonthlyPayrollPanel::hideEvent(QHideEvent* event){SetActive(false);QWidget::hideEvent(event);}
bool MonthlyPayrollPanel::eventFilter(QObject* object,QEvent* event)
{
    if(object==m_table && event->type()==QEvent::KeyPress){auto key=static_cast<QKeyEvent*>(event);if(key->key()==Qt::Key_Insert && key->modifiers()==Qt::ControlModifier){AddEmployee();return true;}}
    return QWidget::eventFilter(object,event);
}

#pragma once
#include "customermessage.h"
#include "workauthorization.h"
#include "inputfeedback.h"
#include "payslipservice.h"
#include "payslipmaileditor.h"
#include "paysliptaskview.h"
#include "invoicebatchcompletion.h"
#include <QtWidgets>
#include <QJsonDocument>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QProcess>
#include <QTemporaryDir>
#include <QSaveFile>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class PayslipPanel : public QWidget {
public:
    explicit PayslipPanel(QWidget* parent=nullptr) : QWidget(parent) {
        setObjectName("payslipPanel");auto* root=new QVBoxLayout(this);root->setContentsMargins(12,12,12,12);
        auto* intro=new QLabel(QStringLiteral("导入包含所有员工工资信息的 Excel 文件，自动为每位员工生成独立工资条，并作为附件发送邮件。"),this);intro->setWordWrap(true);root->addWidget(intro);
        auto* tools=new QHBoxLayout;root->addLayout(tools);
        import=Button(tools,"选择工资条文件","payslipImport");clear=Button(tools,"清空本批","payslipClear");
        sheets=new QComboBox(this);sheets->setObjectName("payslipSheet");sheets->hide();
        allColumns=new QRadioButton(QStringLiteral("显示全部列"),this);allColumns->setObjectName("payslipAllColumns");
        selectedColumns=new QRadioButton(QStringLiteral("仅显示所选列"),this);selectedColumns->setObjectName("payslipSelectedColumns");selectedColumns->setChecked(true);
        tools->addWidget(allColumns);tools->addWidget(selectedColumns);
        auto* display=Button(tools,"设置显示及附件列","payslipDisplayColumns");tools->addStretch();
        auto* split=new QSplitter(Qt::Vertical,this);split->setObjectName("payslipContentSplitter");root->addWidget(split,1);
        grid=new QTableWidget(split);grid->setObjectName("payslipTable");grid->setAlternatingRowColors(true);grid->setSelectionBehavior(QAbstractItemView::SelectRows);grid->setSortingEnabled(false);grid->setMinimumHeight(100);split->addWidget(grid);
        auto* mailArea=new QWidget(split);auto* mail=new QVBoxLayout(mailArea);mail->setContentsMargins(0,0,0,0);auto* identity=new QHBoxLayout;mail->addLayout(identity);
        auto* settings=new QPushButton(QStringLiteral("发件邮箱设置"),mailArea);settings->setObjectName("payslipSenderSettings");identity->addWidget(settings);
        sender=new QLabel(QStringLiteral("系统统一邮箱：尚未连接服务"),mailArea);sender->setObjectName("payslipSender");sender->setWordWrap(true);sender->setTextFormat(Qt::PlainText);sender->hide();
        sendHint=new QLabel(mailArea);sendHint->setObjectName("payslipSendHint");sendHint->setWordWrap(true);sendHint->setTextFormat(Qt::PlainText);identity->addWidget(sendHint,1);
        refreshService=Button(identity,"刷新状态","payslipRefreshService");
        mailEditor=new PayslipMailEditor(mailArea);mail->addWidget(mailEditor,1);split->addWidget(mailArea);split->setStretchFactor(0,3);split->setStretchFactor(1,2);split->setCollapsible(0,false);split->setCollapsible(1,false);
        company=mailEditor->company;month=mailEditor->month;subject=mailEditor->subject;body=mailEditor->body;displayName=mailEditor->displayName;
        auto* notice=new QLabel(QStringLiteral("注意：支持.xls/.xlsx，文件不能加密；首行标题、一行一位员工，读取首个有效工作表。须包含姓名、邮箱列；所选列同步用于表格和工资条附件。"),this);notice->setObjectName("payslipImportNotice");notice->setWordWrap(true);root->addWidget(notice);
        send=Button(identity,"发送邮件","payslipSend");cancel=Button(identity,"取消发送","payslipCancel");
        // Keep the internal preparation/export operations for regression coverage and recovery.
        preview=new QPushButton(this);preview->setObjectName("payslipPreview");preview->hide();
        exportFiles=new QPushButton(this);exportFiles->setObjectName("payslipExport");exportFiles->hide();
        bind=new QPushButton(this);bind->setObjectName("payslipBindOriginal");bind->hide();
        status=new QLabel(QStringLiteral("请选择 .xls 或 .xlsx 文件；首行标题，一行一位员工。"),this);status->setWordWrap(true);status->setTextFormat(Qt::PlainText);status->setObjectName("payslipStatus");root->addWidget(status);
        task=new PayslipTaskView(this);root->addWidget(task);task->changed=[this](const QJsonObject& result){if(rebuilding&&(!task->Busy()||task->OriginalLoaded()))rebuilding=false;ApplyTask(result);Refresh();};
        task->originalRequested=[this]{if(!Allowed()||process||networkBusy||task->Working())return;rebuilding=true;++epoch;status->setText(QStringLiteral("仅核对原任务：请重新选择原工资表，并还原原批公司、月份、模板、选中员工和附件列；不会新建发送任务。"));Refresh();import->click();};
        connect(import,&QPushButton::clicked,this,[this]{const auto frozen=Capture();const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("选择工资条文件"),QString(),"Excel (*.xlsx *.xls)");if(!path.isEmpty()&&Current(frozen))Load(path);});
        connect(clear,&QPushButton::clicked,this,[this]{if(OperationBusy())return;++epoch;book={};ResetMail();columns.clear();shown.clear();grid->clear();grid->setRowCount(0);sheets->clear();Refresh();status->clear();});
        connect(sheets,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this](int){if(!loading)ChooseMapping();});
        connect(display,&QPushButton::clicked,this,[this]{ChooseColumns(false);});
        connect(allColumns,&QRadioButton::toggled,this,[this](bool all){if(loading||OperationBusy()||book.isEmpty())return;++epoch;if(all){shown.clear();for(int i=0;i<Headers().size();++i)shown<<i;}else shown=customColumns;ApplyColumns();});
        connect(settings,&QPushButton::clicked,this,[this]{ShowSenderSettings();});
        connect(refreshService,&QPushButton::clicked,this,[this]{CheckService(false);});
        connect(preview,&QPushButton::clicked,this,[this]{Preview();});connect(exportFiles,&QPushButton::clicked,this,[this]{Export();});connect(send,&QPushButton::clicked,this,[this]{Send();});
        connect(cancel,&QPushButton::clicked,task,[this]{task->Cancel();});
        connect(bind,&QPushButton::clicked,this,[this]{PrepareMail(true);});
        connect(grid,&QTableWidget::itemChanged,this,[this](QTableWidgetItem* item){if(!loading){++epoch;if(item->column()==2||item->column()==3)ValidateRows();else UpdateMailValidation();}});
        auto changed=[this]{++epoch;UpdateMailValidation();};connect(company,&QLineEdit::textChanged,this,changed);connect(subject,&QLineEdit::textChanged,this,changed);connect(body,&QPlainTextEdit::textChanged,this,changed);connect(month,&QDateEdit::dateChanged,this,changed);connect(displayName,&QLineEdit::textChanged,this,changed);
        timer=new QTimer(this);connect(timer,&QTimer::timeout,this,[this]{
            if(!Allowed() || (process && revision!=auth->Revision())){StopWorker();if(dialog)dialog->reject();serviceReady=false;Refresh();}
            if(!book.isEmpty()&&auth&&loadedRevision!=auth->Revision()){book={};grid->setRowCount(0);loadedRevision=0;task->Invalidate();status->setText(QStringLiteral("账号授权已变化，请重新导入工资表。"));}
        });timer->start(500);Refresh();
    }
    ~PayslipPanel(){StopWorker();}
    void SetAuthorization(WorkAuthorization* value){if(auth!=value){++epoch;StopWorker();book={};grid->setRowCount(0);}auth=value;task->SetAuthorization(value);Refresh();}
    void SetRuntime(const QString& value){runtime=value;}
    void SetService(PayslipService* value){++epoch;service=value;task->SetDispatch(value?PayslipTaskView::Dispatch([this](const QString& action,const QJsonObject& data,const PayslipService::Reply& done){Call(action,data,done);}):PayslipTaskView::Dispatch());CheckService(false);}
    bool Busy() const{return process||networkBusy||task->Busy();}
    void Load(const QString& path){
        if(path.isEmpty()||OperationBusy()||!Allowed())return;
        const auto suffix=QFileInfo(path).suffix().toLower();
        if(suffix!="xlsx" && suffix!="xls"){
            InputFeedback::Show(this, QStringLiteral("请选择 Excel 工资条文件（XLS、XLSX），首行为列名，每人一行。"));
            return;
        }
        const auto frozen=Capture();
        if(!book.isEmpty() && QMessageBox::question(this,QStringLiteral("替换当前工资表"),QStringLiteral("重新导入将替换本批数据，是否继续？"))!=QMessageBox::Yes)return;
        RunFrozen({{"operation","load"},{"path",path}},frozen,[this](const QJsonObject& result){++epoch;ResetMail();if(rebuilding)displayName->setText(task->OriginalDisplayName());book=result;loadedRevision=auth->Revision();loading=true;sheets->clear();for(const auto& s:book["sheets"].toArray())sheets->addItem(s.toObject()["name"].toString());loading=false;ChooseMapping();});
    }
protected:
    void hideEvent(QHideEvent* event)override{
        if(task)task->PauseQueries();StopWorker();if(dialog)dialog->reject();
        QWidget::hideEvent(event);if(task)Refresh();
    }
private:
    struct Snapshot { WorkAuthorization* authority;quint64 revision;quint64 epoch; };
    quint64 epoch=0;
    Snapshot Capture()const{return {auth,auth?auth->Revision():0,epoch};}
    bool Current(const Snapshot& s)const{return auth==s.authority&&Allowed()&&auth->Revision()==s.revision&&epoch==s.epoch;}
#ifdef Q_OS_WIN
    HANDLE job=nullptr;
#endif
    bool CloseJob(){
#ifdef Q_OS_WIN
        if(job){TerminateJobObject(job,1);JOBOBJECT_BASIC_ACCOUNTING_INFORMATION info={};const DWORD started=GetTickCount();bool stopped=false;do{if(!QueryInformationJobObject(job,JobObjectBasicAccountingInformation,&info,sizeof(info),nullptr))break;if(!info.ActiveProcesses){stopped=true;break;}Sleep(5);}while(GetTickCount()-started<1000);CloseHandle(job);job=nullptr;return stopped;}
#endif
        return true;
    }
    void StopWorker(){if(process){auto* old=process;process=nullptr;old->disconnect(this);old->kill();old->waitForFinished(1000);old->deleteLater();}CloseJob();}
    WorkAuthorization* auth=nullptr;QString runtime;PayslipService* service=nullptr;QJsonObject book;QList<int> columns,shown,customColumns;QRadioButton *allColumns,*selectedColumns;int nameColumn=-1,emailColumn=-1;bool loading=false,networkBusy=false,serviceReady=false,rebuilding=false;quint64 revision=0,loadedRevision=0;
    QProcess* process=nullptr;QTemporaryDir staging;QPointer<QDialog> dialog;QTimer* timer;PayslipTaskView* task=nullptr;QTableWidget* grid;QComboBox* sheets;PayslipMailEditor* mailEditor;QLineEdit *company,*subject,*displayName;QString senderAddress,senderRevision;QDateEdit* month;QPlainTextEdit* body;QLabel *status,*sender,*sendHint;QPushButton *import,*clear,*preview,*exportFiles,*send,*cancel,*bind,*refreshService;
    QPushButton* Button(QHBoxLayout* row,const char* label,const char* name){auto* b=new QPushButton(QString::fromUtf8(label),this);b->setObjectName(name);row->addWidget(b);return b;}
    bool Allowed() const{return auth&&auth->Allows("purchase-sales-invoices");}
    bool OperationBusy()const{return process||networkBusy||task->Working()||(task->Busy()&&!rebuilding);}
    QJsonObject Sheet() const{const auto all=book["sheets"].toArray();return sheets->currentIndex()>=0&&sheets->currentIndex()<all.size()?all[sheets->currentIndex()].toObject():QJsonObject();}
    QStringList Headers() const{QStringList h;for(const auto& v:Sheet()["headers"].toArray())h<<v.toString();return h;}
    void Refresh(){const bool enabled=Allowed()&&!OperationBusy();import->setEnabled(enabled);clear->setEnabled(enabled&&!book.isEmpty());sheets->setEnabled(enabled);preview->setEnabled(enabled&&grid->rowCount()>0);exportFiles->setEnabled(enabled&&grid->rowCount()>0);send->setEnabled(enabled&&!task->Busy()&&!rebuilding&&serviceReady&&grid->rowCount()>0);cancel->setEnabled(task->CanCancel()&&!networkBusy&&!process);bind->hide();bind->setEnabled(enabled&&rebuilding&&task->CanBindOriginal()&&grid->rowCount()>0);task->setEnabled(Allowed()&&!process);grid->setEnabled(enabled);mailEditor->setEnabled(enabled);allColumns->setEnabled(enabled);selectedColumns->setEnabled(enabled);
        refreshService->setEnabled(enabled&&!task->Busy()&&service);
        const QString reason=!Allowed()?QStringLiteral("请登录具有票据处理使用权限的账号。"):
            process?QStringLiteral("正在处理工资表，请稍候。"):
            networkBusy?QStringLiteral("正在核对邮件服务或任务，请稍候。"):
            rebuilding?QStringLiteral("请先完成原发送任务的核对。"):
            task->Busy()?QStringLiteral("已有发送任务，请查看下方任务状态。"):
            !serviceReady?QStringLiteral("发送服务暂不可用，请刷新状态；仍不可用请联系管理员。"):
            grid->rowCount()==0?QStringLiteral("发送服务可用，请先导入工资表。"):
            QStringLiteral("发送服务可用。");
        sendHint->setText(reason);send->setToolTip(reason);
    }
    void Error(const QString& message){
        const auto text=CustomerError::Safe(message);
        status->clear();
        auto* box=new QMessageBox(QMessageBox::Warning,QStringLiteral("工资条处理未完成"),text,QMessageBox::Ok,this);
        box->button(QMessageBox::Ok)->setText(QStringLiteral("知道了"));box->setTextFormat(Qt::PlainText);box->setAttribute(Qt::WA_DeleteOnClose);box->open();dialog=box;}
    void Run(QJsonObject request,const std::function<void(const QJsonObject&)>& done){RunFrozen(request,Capture(),done);}
    void RunFrozen(QJsonObject request,const Snapshot& frozen,const std::function<void(const QJsonObject&)>& done){
        if(OperationBusy()||!Current(frozen)){status->setText(QStringLiteral("任务或授权已变化，请重新导入后操作。"));return;}if(rebuilding)task->PauseQueries();const QString base=runtime.isEmpty()?QCoreApplication::applicationDirPath():runtime;
        const QString script=staging.filePath("payslip_worker.py");if(!QFileInfo::exists(script)&&!QFile::copy(":/payslip/payslip_worker.py",script)){Error(QStringLiteral("工资条运行组件缺失。"));return;}
        revision=auth->Revision();const auto expected=frozen;process=new QProcess(this);auto* child=process;request["runtime"]=base;
        auto env=QProcessEnvironment::systemEnvironment();env.remove("PYTHONPATH");env.remove("PYTHONHOME");env.insert("PYTHONDONTWRITEBYTECODE","1");child->setProcessEnvironment(env);
        connect(child,&QProcess::started,this,[this,child,request]{
#ifdef Q_OS_WIN
            job=CreateJobObjectW(nullptr,nullptr);JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits={};limits.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;HANDLE handle=OpenProcess(PROCESS_SET_QUOTA|PROCESS_TERMINATE,FALSE,DWORD(child->processId()));const bool assigned=job&&handle&&SetInformationJobObject(job,JobObjectExtendedLimitInformation,&limits,sizeof(limits))&&AssignProcessToJobObject(job,handle);if(handle)CloseHandle(handle);if(!assigned){StopWorker();Refresh();Error(QStringLiteral("无法建立工资条安全任务，请重试。"));return;}
#endif
            child->write(QJsonDocument(request).toJson(QJsonDocument::Compact));child->closeWriteChannel();});
        connect(child,static_cast<void(QProcess::*)(int,QProcess::ExitStatus)>(&QProcess::finished),this,[this,child,expected,done](int code,QProcess::ExitStatus state){
            const QByteArray bytes=child->readAllStandardOutput();child->readAllStandardError();if(process!=child)return;process=nullptr;child->deleteLater();const bool stopped=CloseJob();Refresh();if(!Current(expected))return;if(!stopped){Error(QStringLiteral("未能确认后台任务停止，未发布输出。"));return;}
            const auto r=QJsonDocument::fromJson(bytes).object();if(code||state!=QProcess::NormalExit||!r["ok"].toBool()){Error(r["error"].toString(QStringLiteral("工资条处理未完成，请重新尝试。")));return;}status->clear();done(r["result"].toObject());Refresh();});
        connect(child,&QProcess::errorOccurred,this,[this,child](QProcess::ProcessError e){if(e==QProcess::FailedToStart&&process==child){process=nullptr;child->deleteLater();Refresh();Error(QStringLiteral("工资条组件无法启动，请使用完整运行包。"));}});
        QTimer::singleShot(60000,child,[this,child]{if(process==child){child->kill();status->setText(QStringLiteral("处理超过60秒，已停止。"));}});
        child->start(base+"/runtime/python/python.exe",{"-B",script});status->setText(QStringLiteral("正在读取或生成工资条……"));Refresh();
    }
    void ChooseMapping(){
        ++epoch;const auto h=Headers();if(h.isEmpty())return;nameColumn=h.count(QStringLiteral("姓名"))==1?h.indexOf(QStringLiteral("姓名")):-1;emailColumn=h.count(QStringLiteral("邮箱"))==1?h.indexOf(QStringLiteral("邮箱")):-1;
        if(nameColumn<0||emailColumn<0){
            QDialog pick(this);
            pick.setWindowTitle(QStringLiteral("选择姓名和邮箱列"));
            auto* l=new QFormLayout(&pick);
            QComboBox names,emails;
            for(int i=0;i<h.size();++i){
                const QString label=QString::number(i+1)+" · "+h[i];
                names.addItem(label);emails.addItem(label);
            }
            names.setCurrentIndex(nameColumn);
            emails.setCurrentIndex(emailColumn);
            l->addRow(QStringLiteral("姓名列"),&names);
            l->addRow(QStringLiteral("邮箱列"),&emails);
            QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
            l->addRow(&buttons);
            connect(&buttons,&QDialogButtonBox::accepted,&pick,[&]{
                if(names.currentIndex()<0 || emails.currentIndex()<0 || names.currentIndex()==emails.currentIndex()){
                    InputFeedback::Show(&pick, QStringLiteral("请分别选择姓名列和邮箱列，两列不能相同。"));
                    return;
                }
                pick.accept();
            });
            connect(&buttons,&QDialogButtonBox::rejected,&pick,&QDialog::reject);
            dialog=&pick;
            const auto frozen=Capture();
            if(pick.exec()!=QDialog::Accepted||!Current(frozen)){
                grid->clear();grid->setRowCount(0);
                if(Current(frozen))status->setText(QStringLiteral("已取消选列，请重新选择工资条文件。"));
                Refresh();return;
            }
            nameColumn=names.currentIndex();emailColumn=emails.currentIndex();
        }
        columns.clear();shown.clear();for(int i=0;i<h.size();++i)shown<<i;customColumns=shown;columns=shown;BuildRows();
    }
    void BuildRows(){
        loading=true;auto h=Headers();grid->clear();grid->setColumnCount(6+h.size());grid->setHorizontalHeaderLabels(QStringList{QStringLiteral("选择"),QStringLiteral("来源行"),QStringLiteral("姓名"),QStringLiteral("邮箱"),QStringLiteral("校验状态"),QStringLiteral("发送状态")}+h);auto rows=Sheet()["rows"].toArray();grid->setRowCount(rows.size());
        for(int r=0;r<rows.size();++r){const auto row=rows[r].toObject();const auto values=row["values"].toArray();for(int c=0;c<grid->columnCount();++c){auto* item=new QTableWidgetItem;item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);grid->setItem(r,c,item);}grid->item(r,0)->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);grid->item(r,0)->setCheckState(Qt::Checked);grid->item(r,1)->setText(QString::number(row["sourceRow"].toInt()));grid->item(r,1)->setData(Qt::UserRole,row["error"]);grid->item(r,2)->setText(values[nameColumn].toString());grid->item(r,3)->setText(values[emailColumn].toString());grid->item(r,2)->setFlags(grid->item(r,2)->flags()|Qt::ItemIsEditable);grid->item(r,3)->setFlags(grid->item(r,3)->flags()|Qt::ItemIsEditable);for(int c=0;c<h.size();++c)grid->item(r,c+6)->setText(values[c].toString());grid->item(r,5)->setText(QStringLiteral("未发送"));}
        ApplyColumns();grid->setColumnWidth(0,45);grid->setColumnWidth(3,210);grid->setColumnWidth(4,180);loading=false;ValidateRows(true);Refresh();
    }
    bool Email(const QString& e) const{return e.size()<=254&&QRegularExpression("^[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*@(?:[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?\\.)+[A-Za-z]{2,63}$").match(e).hasMatch();}
    void LocateIssue(int row){
        grid->setColumnHidden(1,false);
        grid->setCurrentCell(row,4);
        grid->scrollToItem(grid->item(row,4),QAbstractItemView::PositionAtCenter);
    }
    void ValidateRows(bool locateFirst=false){loading=true;QMap<QString,int> emails,names;for(int r=0;r<grid->rowCount();++r){emails[grid->item(r,3)->text().trimmed().toLower()]++;names[grid->item(r,2)->text().trimmed()]++;}int valid=0,firstIssue=-1;for(int r=0;r<grid->rowCount();++r){const auto name=grid->item(r,2)->text().trimmed(),email=grid->item(r,3)->text().trimmed();QString issue=grid->item(r,1)->data(Qt::UserRole).toString();if(name.isEmpty())issue=QStringLiteral("缺少姓名");else if(!Email(email))issue=QStringLiteral("邮箱无效");else if(emails[email.toLower()]>1)issue=QStringLiteral("邮箱重复，请核对后排除重复行或修正");else if(names[name]>1)issue=QStringLiteral("同名员工，请逐人核对");const bool block=!grid->item(r,1)->data(Qt::UserRole).toString().isEmpty()||name.isEmpty()||!Email(email);grid->item(r,4)->setText(issue.isEmpty()?QStringLiteral("可发送"):issue);grid->item(r,4)->setData(Qt::UserRole,block);if(block||emails[email.toLower()]>1) {
            grid->item(r,0)->setCheckState(Qt::Unchecked);
            if (firstIssue<0)firstIssue=r;
        }else ++valid;}
        loading=false;UpdateMailValidation();
        QString summary=QStringLiteral("共%1人，可发送%2人，附件包含%3列。").arg(grid->rowCount()).arg(valid).arg(columns.size());
        if(firstIssue>=0){
            summary+=QStringLiteral("第 %1 行%2，请检查未勾选的 %3 行。")
                .arg(grid->item(firstIssue,1)->text(),
                     grid->item(firstIssue,1)->data(Qt::UserRole).toString().isEmpty()
                     ?grid->item(firstIssue,4)->text():QStringLiteral("含无效单元格")).arg(grid->rowCount()-valid);
            if(locateFirst)LocateIssue(firstIssue);
        }
        status->setText(summary);
    }
    void ApplyColumns(){
        columns=shown;
        grid->setColumnHidden(1,true);grid->setColumnHidden(2,true);grid->setColumnHidden(3,true);
        for(int c=0;c<Headers().size();++c)grid->setColumnHidden(c+6,!shown.contains(c));
        for(int i=0;i<shown.size();++i){const int logical=shown[i]+6;grid->horizontalHeader()->moveSection(grid->horizontalHeader()->visualIndex(logical),6+i);}
    }
    void ChooseColumns(bool){
        if(OperationBusy()||!Allowed())return;
        if(book.isEmpty()){
            InputFeedback::Show(this, QStringLiteral("还未选择有效的工资条文件。请先点击“选择工资条文件”导入 Excel 表格。"));
            return;
        }
        QDialog pick(this);pick.setObjectName("payslipColumnsDialog");pick.setWindowTitle(QStringLiteral("设置显示及附件列"));auto* layout=new QVBoxLayout(&pick);
        auto* note=new QLabel(QStringLiteral("勾选的列同时显示在表格和员工附件中；姓名、邮箱始终用于识别收件人。"),&pick);note->setWordWrap(true);layout->addWidget(note);
        QListWidget list;list.setObjectName("payslipColumnList");list.setDragDropMode(QAbstractItemView::InternalMove);
        const auto headers=Headers();QList<int> order=shown;for(int i=0;i<headers.size();++i)if(!order.contains(i))order<<i;
        for(int i:order){auto* item=new QListWidgetItem(headers[i],&list);item->setData(Qt::UserRole,i);item->setCheckState(shown.contains(i)?Qt::Checked:Qt::Unchecked);}layout->addWidget(&list);
        QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(&buttons);
        connect(&buttons,&QDialogButtonBox::accepted,&pick,[&]{
            for(int i=0;i<list.count();++i)if(list.item(i)->checkState()==Qt::Checked){pick.accept();return;}
            InputFeedback::Show(&pick, QStringLiteral("请至少选择一列工资条内容。"));
        });
        connect(&buttons,&QDialogButtonBox::rejected,&pick,&QDialog::reject);dialog=&pick;const auto frozen=Capture();
        if(pick.exec()!=QDialog::Accepted||!Current(frozen))return;
        ++epoch;shown.clear();for(int i=0;i<list.count();++i)if(list.item(i)->checkState()==Qt::Checked)shown<<list.item(i)->data(Qt::UserRole).toInt();
        customColumns=shown;loading=true;selectedColumns->setChecked(true);loading=false;ApplyColumns();ValidateRows();
    }
    QStringList UpdateMailValidation(){
        if(loading)return {};QStringList issues;
        const QString displayIssue=PayslipMailEditor::DisplayError(displayName->text());if(!displayIssue.isEmpty())issues<<displayIssue;
        for(int row=0;row<grid->rowCount();++row){if(!grid->item(row,0)||grid->item(row,0)->checkState()!=Qt::Checked)continue;
            const QMap<QString,QString> values{{QStringLiteral("姓名"),grid->item(row,2)->text().trimmed()},{QStringLiteral("公司名称"),company->text().trimmed()},{QStringLiteral("工资所属月份"),month->date().toString("yyyy年MM月")}};
            QString error;PayslipMailEditor::Expand(subject->text(),values,50,QStringLiteral("邮件标题"),&error,true);if(!error.isEmpty())issues<<QStringLiteral("第%1行：%2").arg(grid->item(row,1)->text(),error);
            error.clear();PayslipMailEditor::Expand(body->toPlainText(),values,500,QStringLiteral("邮件正文"),&error);if(!error.isEmpty())issues<<QStringLiteral("第%1行：%2").arg(grid->item(row,1)->text(),error);
        }
        mailEditor->SetIssues(issues);return issues;
    }
    QJsonObject Request(bool one=false,const QString& purpose="preview"){if(!Allowed()||book.isEmpty()||auth->Revision()!=loadedRevision){Error(QStringLiteral("账号或授权已变化，请重新导入工资表。"));return {};}QJsonArray selected,cols;QJsonObject edits;for(int c:columns)cols.append(c);for(int r=0;r<grid->rowCount();++r){if(one?r!=qMax(0,grid->currentRow()):grid->item(r,0)->checkState()!=Qt::Checked)continue;if((purpose!="export"&&grid->item(r,4)->data(Qt::UserRole).toBool())||!grid->item(r,1)->data(Qt::UserRole).toString().isEmpty()||grid->item(r,2)->text().trimmed().isEmpty()){const bool missingName=grid->item(r,2)->text().trimmed().isEmpty();
            const bool invalidCell=!grid->item(r,1)->data(Qt::UserRole).toString().isEmpty();
            LocateIssue(r);
            Error(InputFeedback::PayslipIssue(grid->item(r,1)->text().toInt(),missingName,invalidCell));return {};}const int source=grid->item(r,1)->text().toInt();selected.append(source);edits[QString::number(source)]=QJsonObject{{"name",grid->item(r,2)->text()},{"email",grid->item(r,3)->text()}};}
        return {{"purpose",purpose},{"displayName",displayName->text().trimmed()},{"sender",senderAddress},{"senderRevision",senderRevision},{"operation","prepare"},{"path",book["path"]},{"sha256",book["sha256"]},{"sheet",sheets->currentIndex()},{"nameColumn",nameColumn},{"emailColumn",emailColumn},{"columns",cols},{"selected",selected},{"edits",edits},{"company",company->text()},{"month",month->date().toString("yyyy年MM月")},{"subject",subject->text()},{"body",body->toPlainText()}};
    }
    void Preview(){const auto req=Request(true);if(req.isEmpty())return;Run(req,[this](const QJsonObject& r){const auto m=r["messages"].toArray().first().toObject();auto* view=new QDialog(this);view->setAttribute(Qt::WA_DeleteOnClose);view->setObjectName("payslipPreviewDialog");view->setWindowTitle(QStringLiteral("工资条及邮件预览"));view->resize(700,570);auto* l=new QVBoxLayout(view);auto* text=new QTextBrowser(view);QString html="<h3>"+m["subject"].toString().toHtmlEscaped()+"</h3><p>发件人："+displayName->text().trimmed().toHtmlEscaped()+" &lt;"+(senderAddress.isEmpty()?QStringLiteral("系统邮箱尚未配置"):senderAddress.toHtmlEscaped())+"&gt;</p><p>收件人："+m["recipient"].toString().toHtmlEscaped()+QStringLiteral("</p><p>成文：标题%1/50字，正文%2/500字</p>").arg(PayslipMailEditor::Count(m["subject"].toString())).arg(PayslipMailEditor::Count(m["body"].toString()))+"<div style=\"white-space:pre-wrap;word-wrap:break-word\">"+m["body"].toString().toHtmlEscaped()+"</div><p>附件："+m["filename"].toString().toHtmlEscaped()+"</p><table border='1' cellpadding='6'>";const int row=qMax(0,grid->currentRow());for(const auto& value:r["previews"].toArray().first().toObject()["fields"].toArray()){const auto field=value.toArray();html+="<tr><td>"+field[0].toString().toHtmlEscaped()+"</td><td>"+field[1].toString().toHtmlEscaped()+"</td></tr>";};QStringList errors;for(const auto& e:r["mailErrors"].toArray())errors<<e.toString();text->setObjectName("payslipPreviewText");text->setHtml(html+"</table><p>"+errors.join("\n").toHtmlEscaped().replace("\n","<br>")+"</p>");l->addWidget(text);auto* close=new QDialogButtonBox(QDialogButtonBox::Close,view);close->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));l->addWidget(close);auto* previous=close->addButton(QStringLiteral("上一人"),QDialogButtonBox::ActionRole);auto* next=close->addButton(QStringLiteral("下一人"),QDialogButtonBox::ActionRole);previous->setEnabled(row>0);next->setEnabled(row+1<grid->rowCount());connect(previous,&QPushButton::clicked,view,[this,view,row]{view->reject();grid->setCurrentCell(row-1,2);Preview();});connect(next,&QPushButton::clicked,view,[this,view,row]{view->reject();grid->setCurrentCell(row+1,2);Preview();});connect(close,&QDialogButtonBox::rejected,view,&QDialog::reject);view->open();dialog=view;});}
    bool SaveMessages(const QJsonObject& r,const QString& destination,const Snapshot& frozen){QTemporaryDir stage(QDir(destination).filePath(".payslip-XXXXXX"));if(!stage.isValid())return false;for(const auto& v:r["messages"].toArray()){const auto m=v.toObject();const QString name=m["filename"].toString();if(QFileInfo(name).fileName()!=name)return false;QSaveFile file(stage.filePath(name));const auto bytes=QByteArray::fromBase64(m["attachment"].toString().toLatin1());if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit())return false;}if(!Current(frozen))return false;const QString target=QDir(destination).filePath(QStringLiteral("工资条_%1").arg(QUuid::createUuid().toString().mid(1,8)));if(!QDir().rename(stage.path(),target))return false;stage.setAutoRemove(false);dialog=InvoiceBatchAskOpen(this,target,[this,frozen]{return Current(frozen);},[target]{QDesktopServices::openUrl(QUrl::fromLocalFile(target));});status->setText(QDir::toNativeSeparators(target));return true;}
    void Export(){const auto frozen=Capture();const auto req=Request(false,"export");if(req.isEmpty())return;const QString destination=QFileDialog::getExistingDirectory(this,QStringLiteral("选择工资条保存文件夹"));if(destination.isEmpty())return;RunFrozen(req,frozen,[this,destination,frozen](const QJsonObject& r){if(!SaveMessages(r,destination,frozen))Error(QStringLiteral("保存失败，请选择可写文件夹。"));});}
    void Call(const QString& action,const QJsonObject& data,const PayslipService::Reply& done){if(!service){status->setText(QStringLiteral("系统工资条邮件服务尚未配置，请联系管理员。"));return;}networkBusy=true;const auto token=Capture();QPointer<PayslipPanel> self(this);service->Request(action,data,[this,self,token,done](const QJsonObject& r,const QString& e){if(!self)return;networkBusy=false;if(!Current(token)){Refresh();return;}done(r,e);Refresh();});Refresh();}
    void ResetMail(){mailEditor->Reset();}

    void ShowSenderSettings(){
        if(OperationBusy())return;
        auto* settings=new QDialog(this);settings->setAttribute(Qt::WA_DeleteOnClose);settings->setObjectName("payslipSenderDialog");settings->setWindowTitle(QStringLiteral("发件邮箱设置"));
        auto* layout=new QFormLayout(settings);auto* name=new QLineEdit(displayName->text(),settings);name->setObjectName("payslipOptionalDisplayName");name->setMinimumWidth(280);name->setPlaceholderText(QStringLiteral("可不填，直接使用系统发件邮箱"));
        layout->addRow(QStringLiteral("发件显示名称（可选）"),name);auto* error=new QLabel(settings);error->setWordWrap(true);layout->addRow(error);
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,settings);buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addRow(buttons);
        const auto frozen=Capture();connect(buttons,&QDialogButtonBox::accepted,settings,[this,settings,name,error,frozen]{const auto issue=PayslipMailEditor::DisplayError(name->text());if(!issue.isEmpty()){error->setText(issue);return;}if(Current(frozen))displayName->setText(name->text().trimmed());settings->accept();});
        connect(buttons,&QDialogButtonBox::rejected,settings,&QDialog::reject);settings->open();dialog=settings;
    }
    void CheckService(bool show){
        if(process||networkBusy||task->Working()){status->setText(QStringLiteral("正在核对工资条任务，请稍候再查看发件设置。"));return;}
        if(!service){serviceReady=false;senderAddress.clear();senderRevision.clear();sender->setText(QStringLiteral("系统统一邮箱：服务尚未配置"));if(show)ShowSenderSettings();Refresh();return;}
        Call("status",{},[this,show](const QJsonObject& r,const QString& e){
            const auto address=r["sender"].toString(),version=r["senderRevision"].toString();
            if(senderAddress!=address||senderRevision!=version){++epoch;senderAddress=address;senderRevision=version;}
            serviceReady=e.isEmpty()&&r["available"].toBool()&&Email(address);
            sender->setText(QStringLiteral("系统统一邮箱：%1 · %2").arg(Email(address)?address:QStringLiteral("尚未配置"),serviceReady?QStringLiteral("连接可用"):r["message"].toString(QStringLiteral("服务尚未配置或未通过验证"))));if(show&&isVisible())ShowSenderSettings();
            if(!task->Busy()){task->Recover();if(!isVisible())task->PauseQueries();}
        });
    }

    void Send(){PrepareMail(false);}
    void PrepareMail(bool binding){
        if(binding?(!rebuilding||!task->CanBindOriginal()):(rebuilding||task->Busy()))return;
        const auto frozen=Capture();if(!binding&&!serviceReady){Error(QStringLiteral("系统邮件服务尚不可用，请联系管理员。"));return;}
        const auto errors=UpdateMailValidation();if(!errors.isEmpty()){Error(errors.mid(0,8).join('\n'));return;}
        const auto req=Request(false,"send");if(req.isEmpty())return;
        RunFrozen(req,frozen,[this,binding](const QJsonObject& r){
            const auto checked=Capture();QStringList fields,reasons;for(int c:columns)fields<<Headers()[c];
            for(int row=0;row<grid->rowCount();++row)if(grid->item(row,0)->checkState()!=Qt::Checked)reasons<<QStringLiteral("第%1行：%2").arg(grid->item(row,1)->text(),grid->item(row,4)->text()==QStringLiteral("可发送")?QStringLiteral("未选择"):grid->item(row,4)->text());
            QMessageBox confirm(QMessageBox::Question,QStringLiteral("确认发送工资条"),QStringLiteral("实际发件邮箱：%1\n发件显示名称：%2\n公司：%3\n月份：%4\n发送%5人，排除%6人\n附件字段：%7\n确认后上传逐人工资条和邮件内容。是否发送？").arg(senderAddress,displayName->text().trimmed(),company->text(),month->date().toString("yyyy年MM月")).arg(r["messages"].toArray().size()).arg(reasons.size()).arg(fields.join("、")),QMessageBox::Yes|QMessageBox::No,this);
            if(binding){confirm.setWindowTitle(QStringLiteral("核对原任务工资条"));confirm.setText(QStringLiteral("仅核对原任务，不上传或发送邮件。实际发件邮箱：%1\n发件显示名称：%2\n公司：%3\n月份：%4\n核对%5人，请展开详情逐人确认成文、附件名和字段。\n附件实际字节须与原批一致；不一致将保留原任务且拒绝绑定。").arg(senderAddress,displayName->text().trimmed(),company->text(),month->date().toString("yyyy年MM月")).arg(r["messages"].toArray().size()));}
            confirm.setObjectName(binding?"payslipOriginalConfirmation":"payslipSendConfirmation");confirm.setTextFormat(Qt::PlainText);QStringList details;
            for(const auto& value:r["messages"].toArray()){
                const auto m=value.toObject();QStringList attachmentFields;
                for(const auto& preview:r["previews"].toArray())if(preview.toObject()["sourceRow"]==m["sourceRow"])
                    for(const auto& field:preview.toObject()["fields"].toArray()){const auto pair=field.toArray();attachmentFields<<pair[0].toString()+QStringLiteral("：")+pair[1].toString();}
                details<<QStringLiteral("来源行：%1\n员工：%2\n收件人：%3\n邮件标题：%4\n邮件正文：\n%5\n附件文件名：%6\n附件字段与值：\n%7").arg(m["sourceRow"].toInt()).arg(m["name"].toString(),m["recipient"].toString(),m["subject"].toString(),m["body"].toString(),m["filename"].toString(),attachmentFields.join('\n'));
            }
            details<<QStringLiteral("排除记录：\n")+(reasons.isEmpty()?QStringLiteral("本批没有排除记录。"):reasons.join('\n'));
            confirm.setInformativeText(QStringLiteral("展开详情可逐人核对收件人、成文标题与正文、附件名称及字段。"));confirm.setDetailedText(details.join(QStringLiteral("\n\n----------------\n\n")));confirm.setButtonText(QMessageBox::Yes,binding?QStringLiteral("核对原稿"):QStringLiteral("确认发送"));confirm.setButtonText(QMessageBox::No,QStringLiteral("返回核对"));confirm.setDefaultButton(QMessageBox::No);dialog=&confirm;
            for(auto* button:confirm.buttons())if(confirm.buttonRole(button)==QMessageBox::ActionRole){
                button->setText(QStringLiteral("展开详情…"));
                connect(button,&QAbstractButton::clicked,&confirm,[&confirm,button]{
                    QTimer::singleShot(0,&confirm,[&confirm,button]{
                        auto* details=confirm.findChild<QTextEdit*>();
                        button->setText(details&&details->isVisible()?QStringLiteral("收起详情"):QStringLiteral("展开详情…"));
                    });
                });
            }
            if(confirm.exec()!=QMessageBox::Yes||!Current(checked))return;
            QJsonObject pending{{"messages",r["messages"]},{"displayName",displayName->text().trimmed()},{"senderRevision",senderRevision},{"sender",senderAddress}};
            const QByteArray stable=QJsonDocument(pending).toJson(QJsonDocument::Compact);pending["key"]=QString::fromLatin1(QCryptographicHash::hash(stable,QCryptographicHash::Sha256).toHex());
            if(binding)task->BindOriginal(pending,r["previews"].toArray());else task->Submit(pending,r["previews"].toArray());
        });
    }

    void ApplyTask(const QJsonObject& r){loading=true;for(const auto& v:r["items"].toArray()){const auto m=v.toObject();for(int row=0;row<grid->rowCount();++row)if(grid->item(row,1)->text().toInt()==m["sourceRow"].toInt())grid->item(row,5)->setText(PayslipTaskStateLabel(m["state"].toString()));}loading=false;}
};

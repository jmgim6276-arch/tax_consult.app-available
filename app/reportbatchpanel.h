#ifndef REPORTBATCHPANEL_H
#define REPORTBATCHPANEL_H
#include "reportbatchimport.h"
#include "workauthorization.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QThread>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <atomic>

class ReportBatchTask : public QThread {
public:
    QJsonObject request,result;QString runtime,error;
    std::shared_ptr<QTemporaryDir> storage;
    std::shared_ptr<std::atomic<bool>> cancelled{new std::atomic<bool>(false)};
    WorkAuthorization* authorization=nullptr;quint64 revision=0;QStringList requiredModules;
    bool succeeded=false;
    explicit ReportBatchTask(QObject* parent):QThread(parent){}
    bool Active()const{
        if(cancelled->load()||!authorization||authorization->Revision()!=revision||requiredModules.isEmpty())return false;
        for(const auto& module:requiredModules)if(!authorization->Allows(module))return false;return true;
    }
protected:
    void run() override {
        succeeded=ReportBatchImport::Run(request,runtime,storage,[this]{return Active();},result,error);
    }
};

class ReportBatchPanel : public QWidget {
    QTableWidget* summary=nullptr;QLabel* status=nullptr;
    QPushButton *folder=nullptr,*zip=nullptr,*add=nullptr,*review=nullptr,*clear=nullptr,*cancel=nullptr;
    QJsonObject catalog,selection;QStringList sources;QString runtime,error;
    ReportBatchTask* task=nullptr;std::shared_ptr<QTemporaryDir> storage;
    WorkAuthorization* authorization=nullptr;
    bool MayInspect()const{return authorization&&(authorization->Allows("financial-statements")||authorization->Allows("purchase-sales-invoices"));}
    std::function<void()> changed;
    const QStringList roles{"balance","profit","cashflow","ledger","purchase","sales"};
    const QStringList titles{QStringLiteral("资产负债表"),QStringLiteral("利润表"),QStringLiteral("现金流量表"),QStringLiteral("余额及其他附件"),QStringLiteral("进项发票"),QStringLiteral("销项发票")};
    QString Name(int index) const {
        const auto files=catalog.value("files").toArray();if(index<0||index>=files.size())return QString();
        const auto names=files[index].toObject().value("sources").toArray();
        return names.isEmpty()?QStringLiteral("资料%1").arg(index+1):names[0].toString();
    }
    void Refresh(){
        const auto candidates=selection.value("candidates").toObject(),selected=selection.value("selected").toObject();
        const auto files=catalog.value("files").toArray();
        for(int row=0;row<roles.size();++row){
            int count=candidates.value(roles[row]).toArray().size(),used=selected.value(roles[row]).toArray().size();
            if(roles[row]=="ledger")for(int i=0;i<files.size();++i)if(files[i].toObject().value("status").toString()=="attachment"){
                if(!selection.value("excluded").toArray().contains(i))++count;
                if(selection.value("appendix").toArray().contains(i))++used;
            }
            QString read=count?QStringLiteral("%1份资料").arg(count):QStringLiteral("未提供");
            if(count&&(roles[row]=="purchase"||roles[row]=="sales")){
                int lines=0;for(const auto& index:candidates.value(roles[row]).toArray())lines+=files[index.toInt()].toObject().value("inspection").toObject().value("invoice").toObject().value("rowCount").toInt();
                read=QStringLiteral("%1份 / %2条").arg(count).arg(lines);
            }
            summary->setItem(row,0,new QTableWidgetItem(titles[row]));
            summary->setItem(row,1,new QTableWidgetItem(read));
            summary->setItem(row,2,new QTableWidgetItem(count>used?(selection.value("ready").toBool()?QStringLiteral("已核对 / 采用%1份").arg(used):QStringLiteral("待核对 / 已选%1份").arg(used)):used?QStringLiteral("已归类"):QStringLiteral("—")));
        }
        const bool busy=task!=nullptr;for(auto* button:{folder,zip,add,review,clear})button->setEnabled(!busy);
        const bool financial=authorization&&authorization->Allows("financial-statements"),invoices=authorization&&authorization->Allows("purchase-sales-invoices");
        folder->setEnabled(!busy&&financial&&invoices);zip->setEnabled(!busy&&financial&&invoices);add->setEnabled(!busy&&(financial||invoices));
        const QString scopeHint=QStringLiteral("混合文件夹/ZIP需要财税体检和进销项两项权限；单项权限请明确选择对应资料文件。");
        folder->setToolTip(scopeHint);zip->setToolTip(scopeHint);
        add->setText(financial&&!invoices?QStringLiteral("选择财务资料"):invoices&&!financial?QStringLiteral("选择发票资料"):QStringLiteral("添加文件"));
        review->setEnabled(!busy&&!catalog.isEmpty());cancel->setVisible(busy);
        if(busy)status->setText(QStringLiteral("正在读取并核对资料…"));
        else if(!error.isEmpty())status->setText(error);
        else if(catalog.isEmpty())status->setText(QStringLiteral("支持XLS、XLSX、文本PDF。文件夹或ZIP最多200份资料、512MB。"));
        else status->setText(selection.value("ready").toBool()?QStringLiteral("资料已就绪，可生成报告。缺失章节将在报告中标注。"):
                            QStringLiteral("存在重复财报、方向待确认或读取失败，请点击“核对资料”。"));
    }
    void Run(QJsonObject request,bool scan,const QStringList& nextSources=QStringList()){
        if(task)return;
        if(!MayInspect()){error=QStringLiteral("当前账号未获财税体检或进销项资料导入权限，未读取资料。");Refresh();if(changed)changed();return;}
        const bool financial=authorization->Allows("financial-statements"),invoices=authorization->Allows("purchase-sales-invoices");
        QStringList modules;if(financial)modules<<"financial-statements";if(invoices)modules<<"purchase-sales-invoices";
        if(scan&&!(financial&&invoices)){
            for(const auto& value:request.value("sources").toArray()){
                const QFileInfo file(value.toString());const QString extension=file.suffix().toLower();
                if(!file.isFile()||!QStringList{"xls","xlsx","pdf"}.contains(extension)){
                    error=QStringLiteral("当前为单模块权限，请清空混合资料后，仅选择按钮所示类型的Excel或PDF文件；未读取文件夹或ZIP。");Refresh();if(changed)changed();return;
                }
            }
            request["declaredModule"]=modules.first();
        }
        error.clear();auto* job=new ReportBatchTask(this);task=job;job->request=request;job->runtime=runtime;
        job->authorization=authorization;job->revision=authorization->Revision();job->requiredModules=modules;
        job->storage=scan?std::make_shared<QTemporaryDir>():storage;Refresh();if(changed)changed();
        connect(job,&QThread::finished,this,[this,job,scan,nextSources]{
            task=nullptr;
            if(job->succeeded&&job->Active()){
                if(scan){catalog=job->result;storage=job->storage;sources=nextSources;}
                selection=job->result.value("selection").toObject();
            }else error=!job->Active()?QStringLiteral("导入已取消或授权已改变，未采用本次结果。"):job->error;
            job->deleteLater();Refresh();if(changed)changed();
        });job->start();
    }
    void Review(){
        if(task||catalog.isEmpty())return;
        auto* dialog=new QDialog(this);dialog->setWindowTitle(QStringLiteral("核对资料版本与发票方向"));
        dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowModality(Qt::WindowModal);dialog->resize(920,560);
        auto* layout=new QVBoxLayout(dialog);auto* instruction=new QLabel(QStringLiteral("每类财报选择一个分析版本；其余可读文件仍保留为附件。读取失败的资料可排除后继续。"),dialog);
        instruction->setWordWrap(true);layout->addWidget(instruction);
        auto* form=new QFormLayout;QList<QComboBox*> financial;
        const auto candidates=selection.value("candidates").toObject(),selected=selection.value("selected").toObject();
        for(int role=0;role<3;++role){
            auto* combo=new QComboBox(dialog);combo->setMinimumContentsLength(35);combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            combo->addItem(QStringLiteral("不用于分析"),-1);
            for(const auto& index:candidates.value(roles[role]).toArray())combo->addItem(Name(index.toInt()),index.toInt());
            const auto current=selected.value(roles[role]).toArray();if(current.size()==1)combo->setCurrentIndex(combo->findData(current[0].toInt()));
            financial<<combo;form->addRow(titles[role],combo);
        }layout->addLayout(form);
        const auto files=catalog.value("files").toArray();auto* table=new QTableWidget(files.size(),3,dialog);
        table->setHorizontalHeaderLabels({QStringLiteral("资料文件"),QStringLiteral("发票方向 / 类型"),QStringLiteral("排除资料")});
        table->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);table->setColumnWidth(1,170);table->setColumnWidth(2,90);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);QList<QComboBox*> directions;QList<QCheckBox*> excluded;
        for(int i=0;i<files.size();++i){
            const auto file=files[i].toObject();const auto info=file.value("inspection").toObject();
            QStringList details{Name(i)};for(const auto& company:info.value("companies").toArray())details<<company.toString();
            if(!info.value("period").toString().isEmpty())details<<info.value("period").toString();
            auto* name=new QTableWidgetItem(details.join(" ｜ "));name->setToolTip(details.join('\n'));table->setItem(i,0,name);
            if(!file.value("message").toString().isEmpty())name->setToolTip(details.join('\n')+'\n'+file.value("message").toString());
            auto* direction=new QComboBox(table);direction->addItem(QStringLiteral("非发票 / 待确认"),"");
            if(file.value("inspection").toObject().contains("invoice")){
                direction->addItem(QStringLiteral("进项发票"),"purchase");direction->addItem(QStringLiteral("销项发票"),"sales");
                for(const QString side:{QString("purchase"),QString("sales")})if(selected.value(side).toArray().contains(i))direction->setCurrentIndex(direction->findData(side));
            }else direction->setEnabled(false);
            auto* exclude=new QCheckBox(table);exclude->setAccessibleName(QStringLiteral("排除第%1份资料").arg(i+1));
            exclude->setChecked(selection.value("excluded").toArray().contains(i));
            if(file.value("status").toString()=="error")name->setText(Name(i)+QStringLiteral("（读取失败）"));
            table->setCellWidget(i,1,direction);table->setCellWidget(i,2,exclude);directions<<direction;excluded<<exclude;
        }layout->addWidget(table,1);
        QStringList issues;
        for(const auto& value:selection.value("problems").toArray()){
            const auto problem=value.toObject();QStringList related;
            if(problem.contains("file")){
                const int index=problem.value("file").toInt();related<<Name(index);
                const QString message=files[index].toObject().value("message").toString();if(!message.isEmpty())related<<message;
            }
            for(const auto& index:problem.value("candidates").toArray())related<<Name(index.toInt());
            issues<<problem.value("reason").toString()+QStringLiteral("\n对应资料：")+related.join(QStringLiteral("；"));
        }
        for(const auto& value:catalog.value("skipped").toArray()){
            const auto item=value.toObject();const QString reason=item.value("reason").toString();
            const QString action=reason.contains(QStringLiteral("完全相同"))||reason.contains(QStringLiteral("锁文件"))
                    ?QStringLiteral("无需处理。") : QStringLiteral("如需纳入报告，请解压或另存为支持的实际资料文件后添加。");
            issues<<QStringLiteral("已跳过：")+item.value("source").toString()+QStringLiteral("\n")+reason+QStringLiteral("。")+action;
        }
        if(!issues.isEmpty()){
            layout->addWidget(new QLabel(QStringLiteral("需核对与已跳过的资料（%1项）").arg(issues.size()),dialog));
            auto* notes=new QTextEdit(dialog);notes->setObjectName("reportReviewIssues");notes->setReadOnly(true);
            notes->setPlainText(issues.join("\n\n"));notes->setMinimumHeight(100);notes->setMaximumHeight(150);layout->addWidget(notes);
        }
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,dialog);layout->addWidget(buttons);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确认核对"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        connect(buttons,&QDialogButtonBox::rejected,dialog,&QDialog::reject);
        connect(buttons,&QDialogButtonBox::accepted,dialog,[this,dialog,financial,directions,excluded,files]{
            QJsonObject choices;for(int r=0;r<3;++r){QJsonArray values;const int i=financial[r]->currentData().toInt();if(i>=0)values.append(i);choices[roles[r]]=values;}
            QJsonArray purchase,sales,removed;
            for(int i=0;i<directions.size();++i){
                if(excluded[i]->isChecked()){removed.append(i);continue;}
                const QString side=directions[i]->currentData().toString();if(side=="purchase")purchase.append(i);else if(side=="sales")sales.append(i);
            }
            choices["purchase"]=purchase;choices["sales"]=sales;choices["excluded"]=removed;
            for(int r=0;r<3;++r){QJsonArray values;for(const auto& value:choices.value(roles[r]).toArray())if(!removed.contains(value))values.append(value);choices[roles[r]]=values;}
            dialog->accept();Run(QJsonObject{{"action","select"},{"files",files},{"choices",choices}},false);
        });dialog->open();
    }
public:
    explicit ReportBatchPanel(QWidget* parent=nullptr):QWidget(parent){
        setObjectName("reportBatchPanel");auto* layout=new QVBoxLayout(this);layout->setContentsMargins(0,0,0,0);layout->setSpacing(10);
        auto* buttons=new QHBoxLayout;folder=new QPushButton(QStringLiteral("选择文件夹"),this);folder->setObjectName("reportImportFolder");
        zip=new QPushButton(QStringLiteral("导入ZIP"),this);zip->setObjectName("reportImportZip");add=new QPushButton(QStringLiteral("添加文件"),this);add->setObjectName("reportImportFiles");
        for(auto* button:{folder,zip,add})buttons->addWidget(button);layout->addLayout(buttons);
        summary=new QTableWidget(6,3,this);summary->setObjectName("reportImportSummary");summary->setHorizontalHeaderLabels({QStringLiteral("资料类别"),QStringLiteral("已读取"),QStringLiteral("采用状态")});
        summary->verticalHeader()->hide();summary->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);summary->setEditTriggers(QAbstractItemView::NoEditTriggers);
        summary->setSelectionMode(QAbstractItemView::NoSelection);summary->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);summary->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        summary->verticalHeader()->setDefaultSectionSize(34);summary->setMinimumHeight(240);layout->addWidget(summary);
        auto* actions=new QHBoxLayout;review=new QPushButton(QStringLiteral("核对资料"),this);review->setObjectName("reportReviewFiles");clear=new QPushButton(QStringLiteral("清空资料"),this);cancel=new QPushButton(QStringLiteral("取消导入"),this);
        actions->addWidget(review);actions->addWidget(clear);actions->addWidget(cancel);actions->addStretch();layout->addLayout(actions);
        status=new QLabel(this);status->setObjectName("reportImportStatus");status->setWordWrap(true);layout->addWidget(status);layout->addStretch();
        connect(folder,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getExistingDirectory(this,QStringLiteral("选择资料文件夹"));if(!path.isEmpty())ImportSources({path});});
        connect(zip,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入资料ZIP"),QString(),"ZIP (*.zip)");if(!path.isEmpty())ImportSources({path});});
        connect(add,&QPushButton::clicked,this,[this]{const auto paths=QFileDialog::getOpenFileNames(this,QStringLiteral("添加资料文件"),QString(),"Excel / PDF (*.xls *.xlsx *.pdf)");if(!paths.isEmpty())ImportSources(paths,false);});
        connect(review,&QPushButton::clicked,this,[this]{Review();});connect(cancel,&QPushButton::clicked,this,[this]{Cancel();});
        connect(clear,&QPushButton::clicked,this,[this]{if(task)return;catalog=QJsonObject();selection=QJsonObject();storage.reset();sources.clear();error.clear();Refresh();if(changed)changed();});Refresh();
    }
    ~ReportBatchPanel() override{if(task){task->cancelled->store(true);task->wait();}}
    void SetRuntime(const QString& value){runtime=value;}
    void SetAuthorization(WorkAuthorization* value){authorization=value;Refresh();}
    void RefreshAuthorization(){Refresh();}
    void SetChanged(const std::function<void()>& callback){changed=callback;}
    void Cancel(){if(task)task->cancelled->store(true);}
    bool Busy()const{return task!=nullptr;}
    bool Ready()const{return !task&&error.isEmpty()&&selection.value("ready").toBool();}
    bool HasFiles()const{return !catalog.value("files").toArray().isEmpty();}
    const QJsonObject& Catalog()const{return catalog;}
    const QJsonObject& Selection()const{return selection;}
    std::shared_ptr<QTemporaryDir> Storage()const{return storage;}
    QStringList Paths(const QString& role)const{
        const auto indices=role=="financial"||role=="appendix"?selection.value(role).toArray():selection.value("selected").toObject().value(role).toArray();
        const auto files=catalog.value("files").toArray();QStringList paths;
        for(const auto& index:indices)if(index.toInt()>=0&&index.toInt()<files.size())paths<<files[index.toInt()].toObject().value("path").toString();return paths;
    }
    void ImportSources(const QStringList& paths,bool replace=true){
        if(task)return;QStringList next=replace?paths:sources+paths;next.removeDuplicates();
        Run(QJsonObject{{"sources",QJsonArray::fromStringList(next)}},true,next);
    }
};
#endif

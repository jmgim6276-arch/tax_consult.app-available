#ifndef REPORTBATCHPANEL_H
#define REPORTBATCHPANEL_H
#include "reportbatchimport.h"
#include "workauthorization.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QMenu>
#include <QTimer>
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
    bool CatalogPermitted()const{
        if(!authorization)return false;const auto files=catalog.value("files").toArray();
        for(int i=0;i<files.size();++i){if(selection.value("excluded").toArray().contains(i))continue;
            const auto info=files[i].toObject().value("inspection").toObject();const auto types=info.value("roles").toArray();
            const bool invoice=info.contains("invoice");bool financial=types.isEmpty();
            for(const auto& role:types)financial=financial||role.toString()!="invoice";
            if((invoice&&!authorization->Allows("purchase-sales-invoices"))||(financial&&!authorization->Allows("financial-statements")))return false;
        }return true;
    }
    std::function<void()> changed;
    const QStringList roles{"balance","profit","cashflow","ledger","purchase","sales"};
    const QStringList titles{QStringLiteral("资产负债表"),QStringLiteral("利润表"),QStringLiteral("现金流量表"),QStringLiteral("科目余额表及其他"),QStringLiteral("进项发票"),QStringLiteral("销项发票")};
    QJsonArray analysisRoles=QJsonArray{"balance","profit","purchase","sales"};QJsonObject choices;
    QList<QMenu*> importMenus;
    QPushButton* ImportMenu(QWidget* parent){
        auto* button=new QPushButton(QStringLiteral("导入资料"),parent);auto* menu=new QMenu(button);button->setMenu(menu);importMenus<<menu;
        for(auto* source:{folder,zip,add}){auto* action=menu->addAction(source->text());connect(action,&QAction::triggered,source,&QPushButton::click);}
        return button;
    }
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
            const QStringList purposes{QStringLiteral("财务 / 税务 / 科目建议共用"),QStringLiteral("财务 / 税务共用"),QStringLiteral("仅附件"),QStringLiteral("仅附件"),QStringLiteral("进销项分析 / 附件"),QStringLiteral("进销项分析 / 附件")};
            summary->setItem(row,1,new QTableWidgetItem(purposes[row]));
            const QString state=count>used?(selection.value("ready").toBool()?QStringLiteral("已核对 / 采用%1份").arg(used):QStringLiteral("待核对 / 已选%1份").arg(used)):used?QStringLiteral("已归类"):QStringLiteral("—");
            auto* item=new QTableWidgetItem(read+QStringLiteral(" · ")+state);QStringList origins;
            for(const auto& index:candidates.value(roles[row]).toArray())origins<<Name(index.toInt());item->setToolTip(origins.join('\n'));summary->setItem(row,2,item);
        }
        const bool busy=task!=nullptr;for(auto* button:{folder,zip,add,review,clear})button->setEnabled(!busy);
        const bool financial=authorization&&authorization->Allows("financial-statements"),invoices=authorization&&authorization->Allows("purchase-sales-invoices");
        folder->setEnabled(!busy&&financial&&invoices);zip->setEnabled(!busy&&financial&&invoices);add->setEnabled(!busy&&(financial||invoices));
        const QString scopeHint=QStringLiteral("混合文件夹/ZIP需要财税体检和进销项两项权限；单项权限请明确选择对应资料文件。");
        folder->setToolTip(scopeHint);zip->setToolTip(scopeHint);
        add->setText(financial&&!invoices?QStringLiteral("选择财务资料"):invoices&&!financial?QStringLiteral("选择发票资料"):QStringLiteral("添加文件"));
        for(auto* menu:importMenus){menu->parentWidget()->setEnabled(!busy&&MayInspect());const auto actions=menu->actions();const QList<QPushButton*> buttons{folder,zip,add};for(int i=0;i<3;++i){actions[i]->setText(buttons[i]->text());actions[i]->setEnabled(buttons[i]->isEnabled());actions[i]->setToolTip(buttons[i]->toolTip());}}
        review->setEnabled(!busy&&!catalog.isEmpty());cancel->setVisible(busy);
        if(busy)status->setText(QStringLiteral("正在读取并核对资料…"));
        else if(!error.isEmpty())status->setText(error);
        else if(!catalog.isEmpty()&&!CatalogPermitted())status->setText(QStringLiteral("现有资料包含未授权类型，请移除相关资料或重新导入当前授权范围的文件。"));
        else if(catalog.isEmpty())status->setText(QStringLiteral("支持XLS、XLSX、文本PDF。文件夹或ZIP最多200份资料、512MB。"));
        else if(selection.value("ready").toBool()){
            int sheets=0;for(const auto& index:selection.value("appendix").toArray())sheets+=files[index.toInt()].toObject().value("inspection").toObject().value("sheets").toArray().size();
            status->setText(QStringLiteral("已识别%1个工作表；全部保留资料进入附件，勾选只控制分析正文。").arg(sheets));
            if(!selection.value("identityWarnings").toArray().isEmpty())status->setText(status->text()+QStringLiteral("部分本方税号缺失，主体尚未完全核验。"));
        }else status->setText(QStringLiteral("存在重复财报、方向待确认或读取失败，请点击“核对资料”。"));
        status->setToolTip(status->text());
    }
    void Run(QJsonObject request,bool scan,const QStringList& nextSources=QStringList()){
        if(task)return;
        if(scan&&request.value("preserveChoices").toBool()&&!catalog.isEmpty()){QJsonArray hashes;QJsonObject available;for(const auto& value:catalog.value("files").toArray()){const auto file=value.toObject();hashes.append(file.value("sha256"));for(const auto& role:file.value("inspection").toObject().value("roles").toArray())available[role.toString()]=true;}request["previousSelection"]=QJsonObject{{"hashes",hashes},{"choices",choices},{"available",available}};}
        request["analysisRoles"]=analysisRoles;if(!scan)choices=request.value("choices").toObject();
        if(!scan)request["sourceFingerprints"]=catalog.value("sourceFingerprints");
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
                if(scan){catalog=job->result;storage=job->storage;sources=nextSources;choices=job->result.value("choices").toObject();}
                selection=job->result.value("selection").toObject();
            }else error=!job->Active()?QStringLiteral("导入已取消或授权已改变，未采用本次结果。"):job->error;
            job->deleteLater();Refresh();if(changed)changed();
            if(job->succeeded&&job->Active()&&!catalog.isEmpty()&&job->request.value("analysisRoles").toArray()!=analysisRoles)
                QTimer::singleShot(0,this,[this]{Run(QJsonObject{{"action","select"},{"files",catalog.value("files")},{"choices",choices}},false);});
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
        for(int role=0;role<2;++role){
            auto* combo=new QComboBox(dialog);combo->setMinimumContentsLength(35);combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            combo->addItem(QStringLiteral("不用于分析"),-1);
            for(const auto& index:candidates.value(roles[role]).toArray()){
                const auto file=catalog.value("files").toArray()[index.toInt()].toObject();const auto sheets=file.value("inspection").toObject().value("sheets").toArray();bool added=false;
                if(file.value("extension").toString()!=".pdf")for(int s=0;s<sheets.size();++s)if(sheets[s].toObject().value("roles").toArray().contains(roles[role])){combo->addItem(Name(index.toInt())+" / "+sheets[s].toObject().value("name").toString(),index.toInt());combo->setItemData(combo->count()-1,s,Qt::UserRole+1);added=true;}
                if(!added)combo->addItem(Name(index.toInt()),index.toInt());
            }
            const auto current=selected.value(roles[role]).toArray();if(current.size()==1){const auto selectedSheets=selection.value("selectedSheets").toObject().value(roles[role]).toObject();const QString key=QString::number(current[0].toInt());for(int option=1;option<combo->count();++option)if(combo->itemData(option).toInt()==current[0].toInt()&&(!combo->itemData(option,Qt::UserRole+1).isValid()||(selectedSheets.contains(key)&&combo->itemData(option,Qt::UserRole+1).toInt()==selectedSheets.value(key).toInt())))combo->setCurrentIndex(option);}
            financial<<combo;form->addRow(titles[role],combo);
        }layout->addLayout(form);
        const auto files=catalog.value("files").toArray();auto* table=new QTableWidget(0,4,dialog);
        table->setHorizontalHeaderLabels({QStringLiteral("资料文件 / 工作表"),QStringLiteral("发票方向"),QStringLiteral("用于分析"),QStringLiteral("排除整文件")});
        table->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);table->setColumnWidth(1,150);table->setColumnWidth(2,80);table->setColumnWidth(3,95);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);QList<QComboBox*> directions;QList<QCheckBox*> excluded,analyzed;QList<int> rowFiles,rowSheets;
        for(int i=0;i<files.size();++i){
            const auto file=files[i].toObject();const auto info=file.value("inspection").toObject();
            auto invoiceTables=info.value("invoice").toObject().value("tables").toArray();if(invoiceTables.isEmpty())invoiceTables.append(QJsonObject());
            for(const auto& unit:invoiceTables){const auto data=unit.toObject();const int sheet=data.contains("sheetIndex")?data.value("sheetIndex").toInt():-1;const int row=table->rowCount();table->insertRow(row);
            QStringList details{Name(i)};for(const auto& company:info.value("companies").toArray())details<<company.toString();
            if(!data.value("sheet").toString().isEmpty())details<<data.value("sheet").toString();
            if(!info.value("period").toString().isEmpty())details<<info.value("period").toString();
            auto* name=new QTableWidgetItem(details.join(" ｜ "));name->setToolTip(details.join('\n'));table->setItem(row,0,name);
            if(!file.value("message").toString().isEmpty())name->setToolTip(details.join('\n')+'\n'+file.value("message").toString());
            auto* direction=new QComboBox(table);direction->addItem(QStringLiteral("非发票 / 待确认"),"");
            if(file.value("inspection").toObject().contains("invoice")){
                direction->addItem(QStringLiteral("进项发票"),"purchase");direction->addItem(QStringLiteral("销项发票"),"sales");
                QString side=choices.value("invoiceDirections").toObject().value(QString::number(i)+":"+QString::number(sheet)).toString();if(side.isEmpty())side=data.value("direction").toString();if(side.isEmpty())side=file.value("direction").toString();const int option=direction->findData(side);if(option>=0)direction->setCurrentIndex(option);
            }else direction->setEnabled(false);
            auto* analyze=new QCheckBox(table);analyze->setEnabled(info.contains("invoice"));bool use=invoiceTables.size()==1;
            for(const QString side:{QString("purchase"),QString("sales")}){const auto selectedSheet=selection.value("selectedSheets").toObject().value(side).toObject();if(selectedSheet.contains(QString::number(i))&&selectedSheet.value(QString::number(i)).toInt()==sheet)use=true;}analyze->setChecked(use&&info.contains("invoice"));
            auto* exclude=new QCheckBox(table);exclude->setAccessibleName(QStringLiteral("排除第%1份资料").arg(i+1));
            exclude->setChecked(selection.value("excluded").toArray().contains(i));
            if(file.value("status").toString()=="error")name->setText(Name(i)+QStringLiteral("（读取失败）"));
            table->setCellWidget(row,1,direction);table->setCellWidget(row,2,analyze);table->setCellWidget(row,3,exclude);directions<<direction;excluded<<exclude;analyzed<<analyze;rowFiles<<i;rowSheets<<sheet;
            }
        }for(int row=0;row<excluded.size();++row)connect(excluded[row],&QCheckBox::toggled,dialog,[excluded,rowFiles,row](bool checked){for(int other=0;other<excluded.size();++other)if(rowFiles[other]==rowFiles[row])excluded[other]->setChecked(checked);});layout->addWidget(table,1);
        QStringList issues;
        for(const auto& warning:selection.value("identityWarnings").toArray())issues<<warning.toString();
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
        connect(buttons,&QDialogButtonBox::accepted,dialog,[this,dialog,financial,directions,excluded,analyzed,rowFiles,rowSheets,files]{
            QJsonObject choices,sheetChoices;for(int r=0;r<2;++r){QJsonArray values;const int i=financial[r]->currentData().toInt();if(i>=0){values.append(i);if(financial[r]->currentData(Qt::UserRole+1).isValid())sheetChoices[roles[r]]=QJsonObject{{QString::number(i),financial[r]->currentData(Qt::UserRole+1).toInt()}};}choices[roles[r]]=values;}choices["sheets"]=sheetChoices;
            QJsonArray purchase,sales,removed,analysis;QJsonObject invoiceDirections;
            for(int i=0;i<directions.size();++i){
                const int file=rowFiles[i];if(excluded[i]->isChecked()){if(!removed.contains(file))removed.append(file);continue;}
                const QString key=QString::number(file)+":"+QString::number(rowSheets[i]);const QString side=directions[i]->currentData().toString();invoiceDirections[key]=side;
                if(side=="purchase"&&!purchase.contains(file))purchase.append(file);else if(side=="sales"&&!sales.contains(file))sales.append(file);if(analyzed[i]->isChecked())analysis.append(key);
            }
            choices["invoiceDirections"]=invoiceDirections;choices["invoiceAnalysis"]=analysis;
            QJsonArray analysisFiles;for(int file:rowFiles)if(!analysisFiles.contains(file))analysisFiles.append(file);choices["invoiceAnalysisFiles"]=analysisFiles;
            choices["purchase"]=purchase;choices["sales"]=sales;choices["excluded"]=removed;
            for(int r=0;r<2;++r){QJsonArray values;for(const auto& value:choices.value(roles[r]).toArray())if(!removed.contains(value))values.append(value);choices[roles[r]]=values;}
            dialog->accept();Run(QJsonObject{{"action","select"},{"files",files},{"choices",choices}},false);
        });dialog->open();
    }
public:
    explicit ReportBatchPanel(QWidget* parent=nullptr):QWidget(parent){
        setObjectName("reportBatchPanel");auto* layout=new QVBoxLayout(this);layout->setContentsMargins(6,6,6,6);layout->setSpacing(4);
        auto* buttons=new QHBoxLayout;folder=new QPushButton(QStringLiteral("选择文件夹"),this);folder->setObjectName("reportImportFolder");
        zip=new QPushButton(QStringLiteral("导入ZIP"),this);zip->setObjectName("reportImportZip");add=new QPushButton(QStringLiteral("添加文件"),this);add->setObjectName("reportImportFiles");
        for(auto* button:{folder,zip,add})button->hide();auto* import=ImportMenu(this);import->setObjectName("reportImportUnified");buttons->addWidget(import);
        review=new QPushButton(QStringLiteral("核对资料"),this);review->setObjectName("reportReviewFiles");clear=new QPushButton(QStringLiteral("清空资料"),this);clear->setObjectName("reportClearFiles");cancel=new QPushButton(QStringLiteral("取消导入"),this);
        buttons->addWidget(review);buttons->addWidget(clear);buttons->addWidget(cancel);
        status=new QLabel(this);status->setObjectName("reportImportStatus");status->setWordWrap(true);status->setMaximumHeight(36);buttons->addWidget(status,1);layout->addLayout(buttons);
        summary=new QTableWidget(6,4,this);summary->setObjectName("reportImportSummary");summary->setHorizontalHeaderLabels({QStringLiteral("资料类别"),QStringLiteral("分析用途"),QStringLiteral("已读取 / 采用状态"),QStringLiteral("操作")});
        summary->verticalHeader()->hide();summary->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);summary->setEditTriggers(QAbstractItemView::NoEditTriggers);
        summary->setSelectionMode(QAbstractItemView::NoSelection);summary->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);summary->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        summary->verticalHeader()->setMinimumSectionSize(24);summary->verticalHeader()->setDefaultSectionSize(26);summary->horizontalHeader()->setFixedHeight(24);summary->setFixedHeight(182);
        summary->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);summary->horizontalHeader()->setSectionResizeMode(3,QHeaderView::ResizeToContents);
        for(int row=0;row<roles.size();++row){auto* button=ImportMenu(summary);button->setObjectName("reportImport_"+roles[row]);button->setProperty("sourceRole",roles[row]);summary->setCellWidget(row,3,button);}layout->addWidget(summary);
        setStyleSheet("QWidget#reportBatchPanel{background:#f3f7fc;border:1px solid #ceddec;border-radius:6px}QTableWidget#reportImportSummary{background:#fff;border:1px solid #d6dce3}QTableWidget#reportImportSummary QPushButton{padding:2px 8px;min-height:20px}");
        connect(folder,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getExistingDirectory(this,QStringLiteral("选择资料文件夹"));if(!path.isEmpty())ImportSources({path},false);});
        connect(zip,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入资料ZIP"),QString(),"ZIP (*.zip)");if(!path.isEmpty())ImportSources({path},false);});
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
    bool Ready()const{return !task&&error.isEmpty()&&selection.value("ready").toBool()&&CatalogPermitted();}
    bool HasFiles()const{return !catalog.value("files").toArray().isEmpty();}
    void SetAnalysisRoles(const QStringList& needed){
        const auto next=QJsonArray::fromStringList(needed);if(next==analysisRoles)return;analysisRoles=next;
        if(!task&&!catalog.isEmpty())Run(QJsonObject{{"action","select"},{"files",catalog.value("files")},{"choices",choices}},false);
    }
    const QJsonObject& Catalog()const{return catalog;}
    const QJsonObject& Selection()const{return selection;}
    std::shared_ptr<QTemporaryDir> Storage()const{return storage;}
    QStringList Paths(const QString& role)const{
        if(role!="appendix"&&selection.value("analysisPaths").toObject().contains(role)){QStringList paths;for(const auto& path:selection.value("analysisPaths").toObject().value(role).toArray())paths<<path.toString();return paths;}
        const auto indices=role=="financial"||role=="appendix"?selection.value(role).toArray():selection.value("selected").toObject().value(role).toArray();
        const auto files=catalog.value("files").toArray();QStringList paths;
        for(const auto& index:indices)if(index.toInt()>=0&&index.toInt()<files.size())paths<<files[index.toInt()].toObject().value("path").toString();return paths;
    }
    void ImportSources(const QStringList& paths,bool replace=true){
        if(task)return;QStringList next=replace?paths:sources+paths;next.removeDuplicates();
        Run(QJsonObject{{"sources",QJsonArray::fromStringList(next)},{"preserveChoices",!replace}},true,next);
    }
};
#endif

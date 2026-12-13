#ifndef REPORTBATCHPANEL_H
#define REPORTBATCHPANEL_H
#include "reportbatchimport.h"
#include "inputfeedback.h"
#include "reportbatchnotes.h"
#include <QSignalBlocker>
#include "workauthorization.h"
#include "reportchoicecombo.h"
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
#include <QToolButton>
#include <QScrollArea>
#include <QPointer>
#include <QSet>
#include <QGridLayout>
#include <QMessageBox>
#include <QStyle>
#include <QTableWidget>
#include <QTextEdit>
#include <QThread>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <atomic>
#include <QMutex>
#include <QMutexLocker>

class ReportBatchTask : public QThread {
public:
    QJsonObject request,result;QString runtime,error;
    std::shared_ptr<QTemporaryDir> storage;
    std::shared_ptr<std::atomic<bool>> cancelled{new std::atomic<bool>(false)};
    WorkAuthorization* authorization=nullptr;quint64 revision=0;QStringList requiredModules;
    bool succeeded=false;
    QMutex progressMutex;QString progressText;
    QString Progress(){QMutexLocker lock(&progressMutex);return progressText;}
    explicit ReportBatchTask(QObject* parent):QThread(parent){}
    bool Active()const{
        if(cancelled->load()||!authorization||authorization->Revision()!=revision||requiredModules.isEmpty())return false;
        for(const auto& module:requiredModules)if(!authorization->Allows(module))return false;return true;
    }
protected:
    void run() override {
        succeeded=ReportBatchImport::Run(request,runtime,storage,[this]{return Active();},result,error,[this](const QJsonObject& state){
            QString text;const QString phase=state.value("phase").toString();
            if(phase=="staging")text=QStringLiteral("正在读取并核验原文件…");
            else if(phase=="recognize")text=QStringLiteral("正在识别 %1/%2").arg(state.value("completed").toInt()+1).arg(state.value("total").toInt());
            else if(phase=="identity")text=QStringLiteral("已读取全部文件，正在核对企业与资料期间…");
            else if(phase=="prepare")text=QStringLiteral("正在准备分析资料，全部原表将保留为附件…");
            QMutexLocker lock(&progressMutex);progressText=text;
        });
    }
};

class ReportBatchPanel : public QWidget {
    QLabel *status=nullptr,*heading=nullptr,*emptyHint=nullptr;
    QWidget* materialBody=nullptr;QList<QLabel*> materialStatus;QToolButton* upload=nullptr;
    QPointer<QDialog> reviewDialog;
    QJsonObject reviewDraft;
    ReportBatchNotes localNotes;
    QPushButton* notesButton=nullptr;
    QStringList requestedMaterials;
    QPushButton *folder=nullptr,*zip=nullptr,*add=nullptr,*review=nullptr,*clear=nullptr,*cancel=nullptr;
    QJsonObject catalog,selection;QStringList sources;QString runtime,error,importFeedback;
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
    bool HasUnclassified()const{
        const auto files=catalog.value("files").toArray();const auto labels=choices.value("sheetRoles").toObject();
        for(int i=0;i<files.size();++i){const auto file=files[i].toObject();if(file.value("status").toString()=="error"||selection.value("excluded").toArray().contains(i))continue;const auto sheets=file.value("inspection").toObject().value("sheets").toArray();
            for(int s=0;s<sheets.size();++s)if(sheets[s].toObject().value("roles").toArray().isEmpty()&&!labels.contains(QString::number(i)+":"+QString::number(s)))return true;
        }return false;
    }
    QList<QMenu*> importMenus;
    QToolButton* ImportMenu(QWidget* parent){
        auto* button=new QToolButton(parent);auto* menu=new QMenu(button);button->setMenu(menu);button->setPopupMode(QToolButton::MenuButtonPopup);importMenus<<menu;
        for(auto* source:{folder,zip}){auto* action=menu->addAction(source->text());connect(action,&QAction::triggered,source,&QPushButton::click);}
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
            bool appendixOnly=false;QString unavailableReason;for(const auto& value:selection.value("availabilityProblems").toArray()){const auto problem=value.toObject();if(problem.value("direction").toString()==roles[row]){appendixOnly=true;unavailableReason=problem.value("reason").toString();}}
            const QString state=used?QStringLiteral("已采用%1份").arg(used):appendixOnly?QStringLiteral("仅附件"):count?QStringLiteral("待确认"):QStringLiteral("未提供");
            const bool required=requestedMaterials.contains(roles[row]);
            const bool invoiceChoice=(roles[row]=="purchase"||roles[row]=="sales") && requestedMaterials.contains("invoice");
            const bool anyInvoice=!selected.value("purchase").toArray().isEmpty()||!selected.value("sales").toArray().isEmpty();
            const QString need=required?(used?QStringLiteral("必需 · "):QStringLiteral("必需缺失／待确认 · ")):
                invoiceChoice?(!anyInvoice?QStringLiteral("进销项至少一类 · "):QStringLiteral("可补充 · ")):QStringLiteral("可选 · ");
            auto* label=materialStatus[row];label->setText(need+state);QStringList origins;
            for(const auto& index:candidates.value(roles[row]).toArray())origins<<Name(index.toInt());if(!unavailableReason.isEmpty())origins<<unavailableReason;label->setToolTip(origins.join('\n'));
            label->setStyleSheet(used?"color:#176b35":count?"color:#7a5700":"color:#596572");
        }
        const bool busy=task!=nullptr;for(auto* button:{folder,zip,add,review,clear})button->setEnabled(!busy);
        const bool financial=authorization&&authorization->Allows("financial-statements"),invoices=authorization&&authorization->Allows("purchase-sales-invoices");
        folder->setEnabled(!busy&&financial&&invoices);zip->setEnabled(!busy&&financial&&invoices);add->setEnabled(!busy&&(financial||invoices));
        const QString scopeHint=QStringLiteral("混合文件夹/ZIP需要财税体检和进销项两项权限；单项权限请明确选择对应资料文件。");
        folder->setToolTip(scopeHint);zip->setToolTip(scopeHint);
        add->setText(financial&&!invoices?QStringLiteral("选择财务资料"):invoices&&!financial?QStringLiteral("选择发票资料"):QStringLiteral("添加文件"));
        for(auto* menu:importMenus){menu->parentWidget()->setEnabled(!busy&&MayInspect());const auto actions=menu->actions();const QList<QPushButton*> buttons{folder,zip};for(int i=0;i<buttons.size();++i){actions[i]->setText(buttons[i]->text());actions[i]->setEnabled(buttons[i]->isEnabled());actions[i]->setToolTip(buttons[i]->toolTip());}}
        review->setEnabled(!busy&&!catalog.isEmpty());cancel->setVisible(busy);
        const int pending=selection.value("problems").toArray().size();review->setText(pending?QStringLiteral("处理待确认（%1）").arg(pending):QStringLiteral("查看资料"));
        const bool has=!catalog.isEmpty();materialBody->setVisible(true);emptyHint->setVisible(!has);
        notesButton->setVisible(has);notesButton->setEnabled(!busy&&has);
        upload->setText(has?QStringLiteral("补充资料"):QStringLiteral("上传资料"));upload->setEnabled(!busy&&MayInspect());
        upload->setProperty("empty",!has);upload->style()->unpolish(upload);upload->style()->polish(upload);
        heading->setText(busy?QStringLiteral("正在识别资料…"):!has?QStringLiteral("先上传企业资料"):pending?QStringLiteral("有%1项需要确认").arg(pending):QStringLiteral("资料已读取"));
        review->setVisible(has);clear->setVisible(has);
        if(busy)status->setText(importFeedback.isEmpty()?QStringLiteral("自动识别中，不用逐表选择。"):importFeedback);
        else if(!error.isEmpty())status->setText(error);
        else if(has&&!CatalogPermitted())status->setText(QStringLiteral("包含未授权资料，请移除相关文件。"));
        else if(!has)status->setText(QStringLiteral("Excel / 文本PDF · 可多选文件"));
        else if(selection.value("ready").toBool()){
            int sheets=0;for(const auto& index:selection.value("appendix").toArray())sheets+=files[index.toInt()].toObject().value("inspection").toObject().value("sheets").toArray().size();
            status->setText(QStringLiteral("已读取%1个工作表 · 原表保留在附件").arg(sheets));
            if(!selection.value("identityWarnings").toArray().isEmpty())status->setText(status->text()+QStringLiteral(" · 部分企业税号缺失"));
        }else status->setText(QStringLiteral("其余资料已自动处理，请点击“处理待确认”。"));
        status->setToolTip(status->text());
    }
    void Run(QJsonObject request,bool scan,const QStringList& nextSources=QStringList()){
        if(task)return;
        if(scan&&request.value("preserveChoices").toBool())request["inspectionCache"]=catalog.value("inspectionCache");
        if(scan&&request.value("preserveChoices").toBool()&&!catalog.isEmpty()){QJsonArray hashes;QJsonObject available;for(const auto& value:catalog.value("files").toArray()){const auto file=value.toObject();hashes.append(file.value("sha256"));for(const auto& role:file.value("inspection").toObject().value("roles").toArray())available[role.toString()]=true;}request["previousSelection"]=QJsonObject{{"hashes",hashes},{"choices",choices},{"available",available}};}
        request["analysisRoles"]=analysisRoles;if(!scan)choices=request.value("choices").toObject();
        if(!scan)request["sourceFingerprints"]=catalog.value("sourceFingerprints");
        if(!MayInspect()){error=QStringLiteral("当前账号未获财税体检或进销项资料导入权限，未读取资料。");Refresh();if(changed)changed();return;}
        const bool financial=authorization->Allows("financial-statements"),invoices=authorization->Allows("purchase-sales-invoices");
        if(!(financial&&invoices))request["declaredModule"]=financial?"financial-statements":"purchase-sales-invoices";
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
            task=nullptr;const bool active=job->Active();const bool accepted=job->succeeded&&active;const auto completedRoles=job->request.value("analysisRoles").toArray();
            if(accepted){
                reviewDraft=QJsonObject();
                if(scan){catalog=job->result;catalog["replaced"]=!job->request.value("preserveChoices").toBool();storage=job->storage;sources=nextSources;choices=job->result.value("choices").toObject();}
                else if(job->result.contains("files")){catalog["files"]=job->result.value("files");choices=job->result.value("choices").toObject();}
                selection=job->result.value("selection").toObject();
                localNotes.Reconcile(catalog.value("files").toArray(),selection.value("excluded").toArray(),scan&&!job->request.value("preserveChoices").toBool());
            }else {
                error=!active?QStringLiteral("导入已取消或授权已改变，未采用本次结果。"):job->error;
                if (scan && active && !reviewDialog)
                    InputFeedback::Show(this, InputFeedback::Guidance(error,
                        QStringLiteral("资料未导入。请检查文件是否能打开，选择 Excel 或可选中文字的 PDF 后重试。")));
            }
            job->deleteLater();Refresh();if(changed)changed();
            if(accepted&&!catalog.isEmpty()&&completedRoles!=analysisRoles)
                QTimer::singleShot(0,this,[this]{Run(QJsonObject{{"action","select"},{"files",catalog.value("files")},{"choices",choices}},false);});
            else if(accepted&&scan&&(!selection.value("problems").toArray().isEmpty()||HasUnclassified()))
                QTimer::singleShot(0,this,[this]{if(!task&&!reviewDialog&&(!selection.value("problems").toArray().isEmpty()||HasUnclassified()))Review(false,true);});
        });job->start();
    }
    void EditNotes(){
        if(task)return;
        auto* dialog=new QDialog(this);dialog->setObjectName("reportFileNotes");dialog->setWindowTitle(QStringLiteral("本批次文件备注"));
        dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowModality(Qt::WindowModal);dialog->resize(820,480);
        auto* layout=new QVBoxLayout(dialog);
        auto* hint=new QLabel(QStringLiteral("每个文件可选填500字备注，仅保留在本次本地导入批次；不参与计算，也不进入报告正文。"),dialog);hint->setWordWrap(true);layout->addWidget(hint);
        auto* table=new QTableWidget(0,3,dialog);table->setObjectName("reportFileNotesTable");
        table->setHorizontalHeaderLabels({QStringLiteral("文件"),QStringLiteral("内容识别结果"),QStringLiteral("可选备注（最多500字）")});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);table->verticalHeader()->hide();layout->addWidget(table);
        QList<QTextEdit*> editors;QStringList keys;
        const auto files=catalog.value("files").toArray();
        for(int i=0;i<files.size();++i){
            if(selection.value("excluded").toArray().contains(i))continue;
            const auto file=files[i].toObject(),info=file.value("inspection").toObject();const QString key=ReportBatchNotes::Key(file);
            const int row=table->rowCount();table->insertRow(row);table->setRowHeight(row,90);
            auto* name=new QTableWidgetItem(Name(i));name->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);table->setItem(row,0,name);
            QStringList companies,types;for(const auto& value:info.value("companies").toArray())companies<<value.toString();
            for(const auto& value:info.value("roles").toArray()){const int n=roles.indexOf(value.toString());types<< (n>=0?titles[n]:value.toString()=="invoice"?QStringLiteral("发票（方向见资料确认）"):QStringLiteral("待确认"));}
            const QString period=info.value("period").toString();
            auto* context=new QTableWidgetItem(QStringLiteral("企业：%1\n期间：%2\n类型：%3").arg(companies.isEmpty()?QStringLiteral("待确认"):companies.join(QStringLiteral("、"))).arg(period.isEmpty()?QStringLiteral("待确认"):period).arg(types.isEmpty()?QStringLiteral("待确认"):types.join(QStringLiteral("、"))));
            context->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);table->setItem(row,1,context);
            auto* edit=new QTextEdit(table);edit->setAcceptRichText(false);edit->setPlainText(localNotes.Get(key));edit->setAccessibleName(Name(i)+QStringLiteral("的可选备注"));edit->setEnabled(!key.isEmpty());
            connect(edit,&QTextEdit::textChanged,edit,[edit]{const auto text=edit->toPlainText(),limited=ReportBatchNotes::Limit(text);if(text!=limited){const QSignalBlocker block(edit);edit->setPlainText(limited);edit->moveCursor(QTextCursor::End);}});
            table->setCellWidget(row,2,edit);editors<<edit;keys<<key;
        }
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dialog);layout->addWidget(buttons);
        buttons->button(QDialogButtonBox::Save)->setText(QStringLiteral("保存本批次备注"));buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        connect(buttons,&QDialogButtonBox::rejected,dialog,&QDialog::reject);
        connect(buttons,&QDialogButtonBox::accepted,dialog,[this,dialog,editors,keys]{for(int i=0;i<editors.size();++i)localNotes.Set(keys[i],editors[i]->toPlainText());dialog->accept();});dialog->open();
    }
    void ShowMaterials(){
        auto* dialog=new QDialog(this);dialog->setObjectName("reportMaterialDetails");dialog->setWindowTitle(QStringLiteral("资料与采用情况"));dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowModality(Qt::WindowModal);dialog->resize(880,480);
        auto* layout=new QVBoxLayout(dialog);auto* table=new QTableWidget(0,3,dialog);table->setObjectName("reportMaterialDetailsTable");table->setHorizontalHeaderLabels({QStringLiteral("文件"),QStringLiteral("工作表"),QStringLiteral("处理方式")});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);table->verticalHeader()->hide();table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        const auto files=catalog.value("files").toArray();const auto selected=selection.value("selectedSheets").toObject();const auto selectedFiles=selection.value("selected").toObject();
        for(int file=0;file<files.size();++file){
            if(selection.value("excluded").toArray().contains(file))continue;
            const auto sheets=files[file].toObject().value("inspection").toObject().value("sheets").toArray();
            for(int sheet=0;sheet<sheets.size();++sheet){QStringList used;
                const QStringList keys{"balance","profit","purchase","sales"},labels{QStringLiteral("财务资料"),QStringLiteral("财务资料"),QStringLiteral("进项分析"),QStringLiteral("销项分析")};
                for(int role=0;role<keys.size();++role){const auto mapping=selected.value(keys[role]).toObject();const bool wholePdf=files[file].toObject().value("extension").toString()==".pdf"&&selectedFiles.value(keys[role]).toArray().contains(file);if((wholePdf||(mapping.contains(QString::number(file))&&mapping.value(QString::number(file)).toInt()==sheet))&&!used.contains(labels[role]))used<<labels[role];}
                const auto info=sheets[sheet].toObject();QString state=used.isEmpty()?QStringLiteral("仅附件"):QStringLiteral("已采用：")+used.join(QStringLiteral("、"));if(info.value("roles").toArray().isEmpty())state+=QStringLiteral("（未识别为分析表）");
                const int row=table->rowCount();table->insertRow(row);const QStringList text{QFileInfo(Name(file)).fileName(),info.value("name").toString(),state};
                for(int col=0;col<3;++col){auto* item=new QTableWidgetItem(text[col]);item->setToolTip(text[col]);table->setItem(row,col,item);}
            }
        }
        layout->addWidget(table);auto* actions=new QHBoxLayout;auto* adjust=new QPushButton(QStringLiteral("调整资料"),dialog);auto* close=new QPushButton(QStringLiteral("关闭"),dialog);actions->addWidget(adjust);actions->addStretch();actions->addWidget(close);layout->addLayout(actions);
        connect(close,&QPushButton::clicked,dialog,&QDialog::accept);connect(adjust,&QPushButton::clicked,dialog,[this,dialog]{dialog->close();Review(true);});dialog->open();
    }
    void Review(bool adjust=false,bool recognition=false){
        if(task||catalog.isEmpty())return;
        if(reviewDialog){reviewDialog->raise();reviewDialog->activateWindow();return;}
        if(Ready()&&!adjust&&!recognition){ShowMaterials();return;}
        auto* dialog=new QDialog(this);reviewDialog=dialog;dialog->setObjectName("reportReviewDialog");dialog->setWindowTitle(QStringLiteral("识别完成 · 确认剩余资料"));
        dialog->setStyleSheet("QDialog#reportReviewDialog{background:#ffffff}QLabel#reportReviewHeading{background:#eaf2ff;color:#17467b;padding:14px;font-size:18px;font-weight:600;border-radius:6px}QTableWidget,QTextEdit{background:#f5f8fc;border:1px solid #cad8e8;selection-background-color:#dceaff;selection-color:#163a5f}QHeaderView::section{background:#eaf2ff;color:#17467b;border:0;padding:7px}QPushButton{background:#1f6feb;color:white;border:1px solid #1f6feb;border-radius:5px;padding:7px 16px}QPushButton:hover{background:#195fc9}QPushButton:disabled{background:#e1e5ea;color:#596572;border-color:#d6dce3}QComboBox{background:white;min-height:28px;border:1px solid #a5bad2;border-radius:4px;padding-left:6px}");
        dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowModality(Qt::WindowModal);dialog->resize(920,560);
        ReviewContents(dialog,adjust);dialog->open();
    }
    void ReviewContents(QDialog* dialog,bool adjust=false){
        auto* layout=new QVBoxLayout(dialog);layout->setContentsMargins(18,16,18,16);layout->setSpacing(10);
        auto* heading=new QLabel(QStringLiteral("识别完成，只需确认以下资料"),dialog);heading->setObjectName("reportReviewHeading");layout->addWidget(heading);
        auto* instruction=new QLabel(QStringLiteral("其余资料已自动处理，原表保留在附件。"),dialog);
        for (const auto& file : catalog.value("files").toArray()) {
            if (file.toObject().value("status").toString() == "error") {
                instruction->setText(QStringLiteral("有资料读取失败。请查看下方原因，移除出错文件，检查文件格式和内容后重新上传。"));
                break;
            }
        }
        instruction->setWordWrap(true);layout->addWidget(instruction);
        const auto problems=selection.value("problems").toArray();QSet<QString> pendingRoles;QSet<int> pendingFiles;
        for(const auto& value:problems){const auto problem=value.toObject();const auto role=problem.value("role").toString();if(role=="balance"||role=="profit"){pendingRoles.insert(role);continue;}if(!problem.value("direction").toString().isEmpty())continue;if(problem.contains("file"))pendingFiles.insert(problem.value("file").toInt());for(const auto& i:problem.value("candidates").toArray())pendingFiles.insert(i.toInt());}
        auto* questionScroll=new QScrollArea(dialog);questionScroll->setWidgetResizable(true);questionScroll->setFrameShape(QFrame::NoFrame);questionScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);questionScroll->setMaximumHeight(210);
        auto* questionWidget=new QWidget(questionScroll);auto* form=new QFormLayout(questionWidget);form->setContentsMargins(0,0,0,0);form->setRowWrapPolicy(QFormLayout::WrapLongRows);questionScroll->setWidget(questionWidget);layout->addWidget(questionScroll);
        QList<QComboBox*> financial;
        const auto candidates=selection.value("candidates").toObject(),selected=selection.value("selected").toObject();
        for(int role=0;role<2;++role){
            auto* combo=new ReportChoiceCombo(questionWidget);combo->setObjectName("reportReview_"+roles[role]);combo->setMinimumContentsLength(28);combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            combo->addItem(QStringLiteral("请选择用于正文的版本"),-2);
            combo->addItem(QStringLiteral("不用于分析"),-1);
            for(const auto& index:candidates.value(roles[role]).toArray()){
                const auto file=catalog.value("files").toArray()[index.toInt()].toObject();const auto sheets=file.value("inspection").toObject().value("sheets").toArray();bool added=false;
                if(file.value("extension").toString()!=".pdf")for(int s=0;s<sheets.size();++s)if(sheets[s].toObject().value("roles").toArray().contains(roles[role])){const QString sheet=sheets[s].toObject().value("name").toString();combo->addItem(QFileInfo(Name(index.toInt())).fileName()+" / "+sheet,index.toInt());combo->setItemData(combo->count()-1,s,Qt::UserRole+1);combo->SetSource(combo->count()-1,QFileInfo(Name(index.toInt())).fileName(),sheet,Name(index.toInt()));added=true;}
                if(!added){combo->addItem(QFileInfo(Name(index.toInt())).fileName(),index.toInt());combo->SetSource(combo->count()-1,QFileInfo(Name(index.toInt())).fileName(),QString(),Name(index.toInt()));}
            }
            if(!pendingRoles.contains(roles[role])||choices.contains(roles[role]))combo->setCurrentIndex(1);
            const auto current=selected.value(roles[role]).toArray();if(current.size()==1){const auto selectedSheets=selection.value("selectedSheets").toObject().value(roles[role]).toObject();const QString key=QString::number(current[0].toInt());for(int option=1;option<combo->count();++option)if(combo->itemData(option).toInt()==current[0].toInt()&&(!combo->itemData(option,Qt::UserRole+1).isValid()||(selectedSheets.contains(key)&&combo->itemData(option,Qt::UserRole+1).toInt()==selectedSheets.value(key).toInt())))combo->setCurrentIndex(option);}
            financial<<combo;form->addRow(titles[role],combo);
        }
        for(int r=0;r<2;++r)connect(financial[r],QOverload<int>::of(&QComboBox::activated),dialog,[financial,r](int){const int file=financial[r]->currentData().toInt();auto* other=financial[1-r];if(file<0||other->currentData().toInt()>=0)return;int matching=-1,count=0;for(int i=2;i<other->count();++i)if(other->itemData(i).toInt()==file){matching=i;++count;}if(count==1)other->setCurrentIndex(matching);});
        QMap<QString,QComboBox*> manualRoles;const auto catalogFiles=catalog.value("files").toArray();
        for(int i=0;i<catalogFiles.size();++i){const auto file=catalogFiles[i].toObject();if(file.value("status").toString()=="error"||selection.value("excluded").toArray().contains(i))continue;const auto sheets=file.value("inspection").toObject().value("sheets").toArray();
            for(int s=0;s<sheets.size();++s){const auto sheet=sheets[s].toObject();if(!sheet.value(sheet.contains("detectedRoles")?"detectedRoles":"roles").toArray().isEmpty())continue;
                const QString key=QString::number(i)+":"+QString::number(s);auto* combo=new ReportChoiceCombo(questionWidget);combo->setObjectName("reportManualRole_"+key);combo->addItem(QStringLiteral("仅保留附件"),"attachment");
                if(authorization&&authorization->Allows("financial-statements"))for(int r=0;r<4;++r)combo->addItem(titles[r],roles[r]);
                const QString role=reviewDraft.value("sheetRoles").toObject().value(key).toString(choices.value("sheetRoles").toObject().value(key).toString("attachment"));combo->setCurrentIndex(qMax(0,combo->findData(role)));combo->setToolTip(QStringLiteral("指定资料类型后仍会核验表内数据，不会仅凭选择生成报告。"));
                form->addRow(QFileInfo(Name(i)).fileName().left(24)+" / "+sheet.value("name").toString().left(24),combo);manualRoles[key]=combo;
                connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),dialog,[this,combo,key]{auto labels=reviewDraft.value("sheetRoles").toObject();labels[key]=combo->currentData().toString();reviewDraft["sheetRoles"]=labels;});
            }
        }
        auto* showAll=new QCheckBox(QStringLiteral("展开全部资料（可调整版本、方向或移除文件）"),dialog);showAll->setObjectName("reportReviewShowAll");showAll->setChecked(adjust);layout->addWidget(showAll);
        const auto files=catalog.value("files").toArray();auto* table=new QTableWidget(0,4,dialog);
        table->setObjectName("reportReviewFilesTable");table->setMinimumHeight(110);table->setMaximumHeight(215);
        table->setHorizontalHeaderLabels({QStringLiteral("资料文件 / 工作表"),QStringLiteral("发票方向"),QStringLiteral("用于分析"),QStringLiteral("移除此文件")});
        table->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);table->setColumnWidth(1,150);table->setColumnWidth(2,80);table->setColumnWidth(3,95);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);QList<QComboBox*> directions;QList<QCheckBox*> excluded,analyzed;QList<int> rowFiles,rowSheets;
        for(int i=0;i<files.size();++i){
            const auto file=files[i].toObject();const auto info=file.value("inspection").toObject();
            auto invoiceTables=info.value("invoice").toObject().value("tables").toArray();if(invoiceTables.isEmpty())invoiceTables.append(QJsonObject());
            for(const auto& unit:invoiceTables){const auto data=unit.toObject();const int sheet=data.contains("sheetIndex")?data.value("sheetIndex").toInt():-1;const int row=table->rowCount();table->insertRow(row);
            QStringList details{QFileInfo(Name(i)).fileName()};for(const auto& company:info.value("companies").toArray())details<<company.toString();
            if(!data.value("sheet").toString().isEmpty())details<<data.value("sheet").toString();
            if(!info.value("period").toString().isEmpty())details<<info.value("period").toString();
            auto* name=new QTableWidgetItem(details.join(" ｜ "));name->setToolTip(Name(i)+'\n'+details.join('\n'));table->setItem(row,0,name);
            if(!file.value("message").toString().isEmpty())name->setToolTip(details.join('\n')+'\n'+file.value("message").toString());
            auto* direction=new ReportChoiceCombo(table);direction->addItem(QStringLiteral("非发票 / 待确认"),"");
            if(file.value("inspection").toObject().contains("invoice")){
                direction->addItem(QStringLiteral("进项发票"),"purchase");direction->addItem(QStringLiteral("销项发票"),"sales");
                QString side=choices.value("invoiceDirections").toObject().value(QString::number(i)+":"+QString::number(sheet)).toString();if(side.isEmpty())side=data.value("direction").toString();if(side.isEmpty())side=file.value("direction").toString();const int option=direction->findData(side);if(option>=0)direction->setCurrentIndex(option);
            }else direction->setEnabled(false);
            auto* analyze=new QCheckBox(table);analyze->setEnabled(false);bool use=invoiceTables.size()==1;
            for(const QString side:{QString("purchase"),QString("sales")}){const auto selectedSheet=selection.value("selectedSheets").toObject().value(side).toObject();if(selectedSheet.contains(QString::number(i))&&selectedSheet.value(QString::number(i)).toInt()==sheet)use=true;}analyze->setChecked(use&&info.contains("invoice"));
            analyze->setProperty("reportManualAnalysis",false);connect(analyze,&QCheckBox::toggled,dialog,[analyze]{analyze->setProperty("reportManualAnalysis",true);});
            auto* exclude=new QCheckBox(table);exclude->setAccessibleName(QStringLiteral("排除第%1份资料").arg(i+1));exclude->setToolTip(QStringLiteral("整份文件不参与分析，也不放入附件；同一文件的其他工作表会一并移除。"));
            exclude->setChecked(selection.value("excluded").toArray().contains(i));
            if(file.value("status").toString()=="error")name->setText(Name(i)+QStringLiteral("（读取失败）"));
            table->setCellWidget(row,1,direction);table->setCellWidget(row,2,analyze);table->setCellWidget(row,3,exclude);directions<<direction;excluded<<exclude;analyzed<<analyze;rowFiles<<i;rowSheets<<sheet;
            }
        }for(int row=0;row<excluded.size();++row)connect(excluded[row],&QCheckBox::toggled,dialog,[excluded,rowFiles,row](bool checked){for(int other=0;other<excluded.size();++other)if(rowFiles[other]==rowFiles[row])excluded[other]->setChecked(checked);});layout->addWidget(table,1);
        // Closing is a pause, not a discard. Drafts belong to this exact catalog;
        // successful import/apply clears them before building another form.
        const auto draftFinancial=reviewDraft.value("financial").toArray(),draftDirections=reviewDraft.value("directions").toArray(),draftExcluded=reviewDraft.value("excluded").toArray();
        if(draftFinancial.size()==financial.size())for(int i=0;i<financial.size();++i)financial[i]->setCurrentIndex(draftFinancial[i].toInt());
        if(draftDirections.size()==directions.size())for(int i=0;i<directions.size();++i)directions[i]->setCurrentIndex(draftDirections[i].toInt());
        if(draftExcluded.size()==excluded.size())for(int i=0;i<excluded.size();++i)excluded[i]->setChecked(draftExcluded[i].toBool());
        auto saveDraft=[this,financial,directions,excluded]{QJsonArray a,b,c;for(auto* combo:financial)a.append(combo->currentIndex());for(auto* combo:directions)b.append(combo->currentIndex());for(auto* box:excluded)c.append(box->isChecked());reviewDraft["financial"]=a;reviewDraft["directions"]=b;reviewDraft["excluded"]=c;};
        for(auto* combo:financial)connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),dialog,[saveDraft]{saveDraft();});
        for(auto* combo:directions)connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),dialog,[saveDraft]{saveDraft();});
        for(auto* box:excluded)connect(box,&QCheckBox::toggled,dialog,[saveDraft]{saveDraft();});
        auto visibility=[this,form,financial,pendingRoles,pendingFiles,showAll,table,directions,rowFiles,questionScroll,manualRoles]{const bool all=showAll->isChecked();int questions=manualRoles.size();
            for(int r=0;r<2;++r){bool visible=all||pendingRoles.contains(roles[r]);financial[r]->setVisible(visible);form->labelForField(financial[r])->setVisible(visible);if(visible)++questions;}
            questionScroll->setVisible(questions>0);questionScroll->setMinimumHeight(qMin(185,questions*38+12));int visibleRows=0;
            for(int row=0;row<rowFiles.size();++row){const QString side=directions[row]->currentData().toString();const bool unknown=directions[row]->count()>1&&side!="purchase"&&side!="sales";const bool visible=all||unknown||pendingFiles.contains(rowFiles[row]);table->setRowHidden(row,!visible);if(visible)++visibleRows;directions[row]->setEnabled(directions[row]->count()>1&&(all||unknown));}
            table->setColumnHidden(2,true);table->setVisible(visibleRows>0);
        };connect(showAll,&QCheckBox::toggled,dialog,[visibility]{visibility();});visibility();
        QStringList issues;
        for(const auto& warning:selection.value("identityWarnings").toArray())issues<<warning.toString();
        for(const auto& value:selection.value("problems").toArray()){
            const auto problem=value.toObject();QStringList related;
            for(const auto& source:problem.value("sources").toArray()){const auto detail=source.toObject();const int i=detail.value("file").toInt(-1);if(i<0||i>=files.size())continue;QString text=Name(i);const auto sheets=files[i].toObject().value("inspection").toObject().value("sheets").toArray();const int s=detail.value("sheet").isDouble()?detail.value("sheet").toInt():-1;if(s>=0&&s<sheets.size())text+=" / "+sheets[s].toObject().value("name").toString();if(!detail.value("company").toString().isEmpty())text+=" ｜ "+detail.value("company").toString();if(!related.contains(text))related<<text;}
            if(problem.contains("file")){
                const int index=problem.value("file").toInt();related<<Name(index);
                const QString message=files[index].toObject().value("message").toString();if(!message.isEmpty())related<<message;
            }
            for(const auto& index:problem.value("candidates").toArray())related<<Name(index.toInt());
            issues<<problem.value("reason").toString()+(related.isEmpty()?QString():QStringLiteral("\n对应资料：")+related.join(QStringLiteral("；")));
        }
        for(const auto& value:catalog.value("skipped").toArray()){
            const auto item=value.toObject();const QString reason=item.value("reason").toString();
            const QString action=reason.contains(QStringLiteral("完全相同"))||reason.contains(QStringLiteral("锁文件"))
                    ?QStringLiteral("无需处理。") : QStringLiteral("如需纳入报告，请解压或另存为支持的实际资料文件后添加。");
            issues<<QStringLiteral("已跳过：")+item.value("source").toString()+QStringLiteral("\n")+reason+QStringLiteral("。")+action;
        }
        layout->addWidget(new QLabel(problems.isEmpty()?(manualRoles.isEmpty()?QStringLiteral("资料已确认，可关闭返回报告中心。"):QStringLiteral("未识别表格可指定类型，也可仅保留附件。")):QStringLiteral("待处理原因（%1项）").arg(problems.size()),dialog));
        auto* notes=new QTextEdit(dialog);notes->setObjectName("reportReviewIssues");notes->setReadOnly(true);notes->setPlainText(issues.isEmpty()?QStringLiteral("已识别资料将自动采用，全部保留原表进入附件。"):issues.join("\n\n"));notes->setMinimumHeight(80);notes->setMaximumHeight(150);layout->addWidget(notes);
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,dialog);layout->addWidget(buttons);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("应用选择并继续"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("关闭"));
        connect(buttons,&QDialogButtonBox::rejected,dialog,&QDialog::reject);
        connect(buttons,&QDialogButtonBox::accepted,dialog,[this,dialog,financial,directions,excluded,analyzed,rowFiles,rowSheets,files,notes,buttons,manualRoles]{
            for(int r=0;r<2;++r)if(financial[r]->isVisible()&&financial[r]->currentData().toInt()==-2){notes->setPlainText(QStringLiteral("请先选择%1用于正文的版本；如果不需要，可明确选择“不用于分析”。").arg(titles[r]));return;}
            QJsonObject choices,sheetChoices;for(int r=0;r<2;++r){QJsonArray values;const int i=financial[r]->currentData().toInt();if(i>=0){values.append(i);if(financial[r]->currentData(Qt::UserRole+1).isValid())sheetChoices[roles[r]]=QJsonObject{{QString::number(i),financial[r]->currentData(Qt::UserRole+1).toInt()}};}choices[roles[r]]=values;}choices["sheets"]=sheetChoices;
            QJsonArray purchase,sales,removed,analysis,analysisGroups;QJsonObject invoiceDirections;
            for(int i=0;i<directions.size();++i){
                const int file=rowFiles[i];if(excluded[i]->isChecked()){if(!removed.contains(file))removed.append(file);continue;}
                const QString key=QString::number(file)+":"+QString::number(rowSheets[i]);const QString side=directions[i]->currentData().toString();invoiceDirections[key]=side;
                if(side=="purchase"&&!purchase.contains(file))purchase.append(file);else if(side=="sales"&&!sales.contains(file))sales.append(file);if(analyzed[i]->isChecked())analysis.append(key);
                if((side=="purchase"||side=="sales")&&analyzed[i]->property("reportManualAnalysis").toBool()){const QString group=QString::number(file)+":"+side;if(!analysisGroups.contains(group))analysisGroups.append(group);}
            }
            for(const auto& group:this->choices.value("invoiceAnalysisGroups").toArray())if(!analysisGroups.contains(group))analysisGroups.append(group);
            choices["invoiceDirections"]=invoiceDirections;choices["invoiceAnalysis"]=analysis;
            choices["invoiceAnalysisGroups"]=analysisGroups;
            QJsonArray analysisFiles;for(int file:rowFiles)if(!analysisFiles.contains(file))analysisFiles.append(file);choices["invoiceAnalysisFiles"]=analysisFiles;
            choices["purchase"]=purchase;choices["sales"]=sales;choices["excluded"]=removed;
            auto labels=this->choices.value("sheetRoles").toObject();for(auto it=manualRoles.begin();it!=manualRoles.end();++it)labels[it.key()]=it.value()->currentData().toString();choices["sheetRoles"]=labels;
            // A newly assigned financial role needs automatic version selection,
            // not the empty choice made while it was still unclassified.
            for(auto it=manualRoles.begin();it!=manualRoles.end();++it){const QString role=it.value()->currentData().toString();if((role=="balance"||role=="profit")&&role!=this->choices.value("sheetRoles").toObject().value(it.key()).toString()&&choices.value(role).toArray().isEmpty())choices.remove(role);}
            for(int r=0;r<2;++r){QJsonArray values;for(const auto& value:choices.value(roles[r]).toArray())if(!removed.contains(value))values.append(value);choices[roles[r]]=values;}
            buttons->button(QDialogButtonBox::Ok)->setEnabled(false);notes->setPlainText(QStringLiteral("正在应用选择并重新检查剩余项目…"));Run(QJsonObject{{"action","select"},{"files",files},{"choices",choices}},false);auto* job=task;
            if(!job){buttons->button(QDialogButtonBox::Ok)->setEnabled(true);notes->setPlainText(error);return;}
            // Run has already applied or rejected the result. Its task may have
            // been disposed before this separately queued dialog callback runs.
            connect(job,&QThread::finished,dialog,[this,dialog,notes,buttons]{if(error.isEmpty()){if(Ready())dialog->accept();else QTimer::singleShot(0,dialog,[this,dialog]{auto* old=dialog->layout();while(auto* item=old->takeAt(0)){if(item->widget())delete item->widget();delete item;}delete old;ReviewContents(dialog);});}else{notes->setPlainText(error);buttons->button(QDialogButtonBox::Ok)->setEnabled(true);}});
        });
    }
public:
    explicit ReportBatchPanel(QWidget* parent=nullptr):QWidget(parent){
        setObjectName("reportBatchPanel");auto* layout=new QVBoxLayout(this);layout->setContentsMargins(14,10,14,10);layout->setSpacing(6);layout->setAlignment(Qt::AlignTop);
        folder=new QPushButton(QStringLiteral("选择文件夹"),this);zip=new QPushButton(QStringLiteral("导入ZIP"),this);add=new QPushButton(QStringLiteral("添加文件"),this);folder->hide();zip->hide();add->hide();
        folder->setObjectName("reportImportFolder");zip->setObjectName("reportImportZip");add->setObjectName("reportImportFiles");
        auto* top=new QHBoxLayout;heading=new QLabel(QStringLiteral("先上传企业资料"),this);heading->setProperty("workspaceTextRole","sectionTitle");heading->setStyleSheet("color:#163a5f");top->addWidget(heading);top->addStretch();
        upload=ImportMenu(this);upload->setText(QStringLiteral("上传资料"));upload->setObjectName("reportImportUpload");upload->setAccessibleName(QStringLiteral("上传资料；右侧菜单可选择文件夹或ZIP"));
        review=new QPushButton(QStringLiteral("查看资料"),this);review->setObjectName("reportReviewFiles");clear=new QPushButton(QStringLiteral("清空"),this);clear->setObjectName("reportClearFiles");cancel=new QPushButton(QStringLiteral("取消读取"),this);cancel->setObjectName("reportImportCancel");
        notesButton=new QPushButton(QStringLiteral("文件备注"),this);notesButton->setObjectName("reportEditFileNotes");top->addWidget(notesButton);connect(notesButton,&QPushButton::clicked,this,[this]{EditNotes();});
        top->addWidget(upload);for(auto* button:{review,clear,cancel})top->addWidget(button);layout->addLayout(top);
        emptyHint=new QLabel(QStringLiteral("一次选择多个文件，工作表自动归类。"),this);layout->addWidget(emptyHint);
        status=new QLabel(this);status->setObjectName("reportImportStatus");status->setWordWrap(true);status->setTextInteractionFlags(Qt::TextSelectableByMouse);layout->addWidget(status);
        materialBody=new QWidget(this);auto* grid=new QGridLayout(materialBody);grid->setContentsMargins(0,2,0,0);grid->setHorizontalSpacing(20);grid->setVerticalSpacing(4);
        const QStringList purposes{QStringLiteral("财务状况与财税分析；期末、期初数"),QStringLiteral("经营成果与财税分析；本期及上期累计"),QStringLiteral("现金流补充资料／附件"),QStringLiteral("科目资料补充／附件"),QStringLiteral("采购、进项分析；核对购方主体"),QStringLiteral("销售、销项分析；核对销方主体")};
        for(int i=0;i<roles.size();++i){
            auto* cell=new QWidget(materialBody);auto* column=new QVBoxLayout(cell);column->setContentsMargins(0,4,0,4);column->setSpacing(2);
            auto* title=new QLabel(titles[i],cell);title->setStyleSheet("font-weight:600");column->addWidget(title);
            auto* description=new QLabel(purposes[i]+QStringLiteral("\nXLS／XLSX／文本PDF；同一企业、对应报告期间"),cell);description->setObjectName("reportMaterialHelp_"+roles[i]);description->setProperty("workspaceTextRole","hint");description->setWordWrap(true);column->addWidget(description);
            auto* state=new QLabel(cell);state->setObjectName("reportMaterial_"+roles[i]);state->setWordWrap(true);materialStatus<<state;column->addWidget(state);
            grid->addWidget(cell,i/3,i%3);grid->setColumnStretch(i%3,1);
        }layout->addWidget(materialBody);
        setStyleSheet("QWidget#reportBatchPanel{background:#f3f7fc;border:1px solid #ceddec;border-radius:6px}QPushButton,QToolButton#reportImportUpload{background:#1f6feb;color:white;border:1px solid #1f6feb;border-radius:5px;padding:7px 14px}QToolButton#reportImportUpload{padding-right:28px;font-weight:600}QToolButton#reportImportUpload::menu-button{width:22px;border-left:1px solid #b8d2fa}QPushButton:hover,QToolButton#reportImportUpload:hover{background:#195fc9}QPushButton:disabled,QToolButton#reportImportUpload:disabled{background:#e1e5ea;color:#596572;border-color:#d6dce3}");
        connect(upload,&QToolButton::clicked,add,&QPushButton::click);
        connect(folder,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getExistingDirectory(this,QStringLiteral("选择资料文件夹"));if(!path.isEmpty())ImportSources({path},false);});
        connect(zip,&QPushButton::clicked,this,[this]{const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入资料ZIP"),QString(),"ZIP (*.zip)");if(!path.isEmpty())ImportSources({path},false);});
        connect(add,&QPushButton::clicked,this,[this]{const auto paths=QFileDialog::getOpenFileNames(this,QStringLiteral("添加资料文件"),QString(),"Excel / PDF (*.xls *.xlsx *.pdf)");if(!paths.isEmpty())ImportSources(paths,false);});
        connect(review,&QPushButton::clicked,this,[this]{Review();});connect(cancel,&QPushButton::clicked,this,[this]{Cancel();});
        connect(clear,&QPushButton::clicked,this,[this]{if(task)return;if(QMessageBox::question(this,QStringLiteral("清空资料"),QStringLiteral("清空本次上传的资料？"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;catalog=QJsonObject();selection=QJsonObject();storage.reset();sources.clear();localNotes.Clear();error.clear();Refresh();if(changed)changed();});Refresh();
        auto* progressTimer=new QTimer(this);progressTimer->setInterval(100);connect(progressTimer,&QTimer::timeout,this,[this]{if(task){const QString text=task->Progress();if(!text.isEmpty())status->setText(importFeedback+QStringLiteral("\n")+text);}});progressTimer->start();
    }
    ~ReportBatchPanel() override{if(task){task->cancelled->store(true);task->wait();}}
    void SetRequestedMaterials(const QStringList& value){requestedMaterials=value;Refresh();}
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
        if(task||paths.isEmpty())return;QStringList next=replace?paths:sources+paths;next.removeDuplicates();
        QStringList names;for(const auto& path:paths)names<<QFileInfo(path).fileName().left(60);
        importFeedback=names.size()==1?QStringLiteral("已加入：%1").arg(names.first()):QStringLiteral("已加入 %1 份资料").arg(names.size());
        if(names.size()==1)for(const auto& title:QStringList{QStringLiteral("资产负债表"),QStringLiteral("利润表"),QStringLiteral("现金流量表"),QStringLiteral("科目余额表")})if(names.first().contains(title)){importFeedback+=QStringLiteral(" · 疑似%1，正在核验内容").arg(title);break;}
        Run(QJsonObject{{"sources",QJsonArray::fromStringList(next)},{"preserveChoices",!replace}},true,next);
    }
};
#endif

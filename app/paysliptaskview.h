#pragma once
#include "payslipservice.h"
#include "customererror.h"
#include "workauthorization.h"
#include <QtWidgets>
#include <QJsonArray>
#include <cmath>

inline QString PayslipTaskStateLabel(const QString& state){
    const QMap<QString,QString> labels{{"uploaded",QStringLiteral("附件已上传")},{"queued",QStringLiteral("排队中")},{"sending",QStringLiteral("发送中")},{"accepted",QStringLiteral("已提交邮箱服务")},{"failed",QStringLiteral("发送失败")},{"unknown",QStringLiteral("结果待核对")},{"cancelled",QStringLiteral("已取消")}};
    return labels.value(state,QStringLiteral("结果待核对"));
}

// Owns only the current view and frozen confirmation details. Durable task
// identity and all side effects remain the service's responsibility.
class PayslipTaskView : public QWidget {
public:
    using Dispatch=std::function<void(const QString&,const QJsonObject&,const PayslipService::Reply&)>;
    std::function<void(const QJsonObject&)> changed;
    std::function<void()> originalRequested;
    explicit PayslipTaskView(QWidget* parent=nullptr):QWidget(parent) {
        setObjectName("payslipTaskView");
        auto* layout=new QVBoxLayout(this);layout->setContentsMargins(0,0,0,0);
        summary=new QLabel(QStringLiteral("可恢复当前账号上次的发送任务；恢复只查询，不重新发送。"),this);
        summary->setObjectName("payslipTaskSummary");summary->setWordWrap(true);summary->setTextFormat(Qt::PlainText);layout->addWidget(summary);
        auto* actions=new QHBoxLayout;layout->addLayout(actions);
        query=Button(actions,QStringLiteral("恢复上次任务"),"payslipTaskQuery");
        pause=Button(actions,QStringLiteral("停止查询"),"payslipTaskPause");
        details=Button(actions,QStringLiteral("查看发送明细"),"payslipTaskDetails");details->setCheckable(true);
        actions->addStretch();
        table=new QTableWidget(this);table->setObjectName("payslipTaskTable");table->setColumnCount(6);
        table->setHorizontalHeaderLabels({QStringLiteral("重试"),QStringLiteral("来源行"),QStringLiteral("姓名"),QStringLiteral("收件邮箱"),QStringLiteral("发送状态"),QStringLiteral("说明")});
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);table->setAlternatingRowColors(true);
        table->setMaximumHeight(180);table->setMinimumHeight(100);table->horizontalHeader()->setStretchLastSection(true);
        table->setColumnWidth(0,48);table->setColumnWidth(1,66);table->setColumnWidth(3,210);layout->addWidget(table);table->hide();
        auto* choices=new QHBoxLayout;layout->addLayout(choices);
        original=Button(choices,QStringLiteral("核对原工资表"),"payslipTaskOriginal");
        retry=Button(choices,QStringLiteral("重试所选失败项"),"payslipTaskRetry");
        close=Button(choices,QStringLiteral("结束本批"),"payslipTaskClose");choices->addStretch();
        poll=new QTimer(this);poll->setObjectName("payslipTaskPoll");poll->setSingleShot(true);poll->setInterval(3000);
        connect(poll,&QTimer::timeout,this,[this]{Poll();});
        connect(query,&QPushButton::clicked,this,[this]{Resume();});
        connect(pause,&QPushButton::clicked,this,[this]{StopPolling();summary->setText(QStringLiteral("已停止本地查询。后台任务继续处理，可点击“查询进度”核对。"));Refresh();});
        connect(details,&QPushButton::toggled,table,&QTableWidget::setVisible);
        connect(table,&QTableWidget::itemChanged,this,[this]{Refresh();});
        connect(retry,&QPushButton::clicked,this,[this]{Retry();});
        connect(close,&QPushButton::clicked,this,[this]{Close();});
        connect(original,&QPushButton::clicked,this,[this]{if(!CanBindOriginal())return;StopPolling();if(originalRequested)originalRequested();});Refresh();
    }
    void SetAuthorization(WorkAuthorization* value) {
        if(authority!=value){
            QObject::disconnect(authorityChanged);Invalidate();authority=value;observedRevision=value?value->Revision():0;
            if(value)authorityChanged=value->Watch(this,[this]{
                if(observedRevision!=authority->Revision() || !Allowed())Invalidate();
                Refresh();
            });
        }Refresh();
    }
    void SetDispatch(const Dispatch& value){Invalidate();dispatch=value;Refresh();}
    bool Busy()const{return working||active;}
    bool Working()const{return working;}
    bool NeedsOriginalDraft()const{return active&&!HasDraft();}
    bool CanBindOriginal()const{return NeedsOriginalDraft()&&valid&&!working&&Allowed();}
    QString OriginalDisplayName()const{return snapshot["displayName"].toString();}
    bool OriginalLoaded()const{return active&&HasDraft()&&snapshot["originalDraftLoaded"].toBool();}
    void PauseQueries(){StopPolling();Refresh();}
    bool CanCancel()const{return Allowed()&&active&&!working&&valid&&snapshot["cancel_allowed"].toBool();}
    void Recover(){if(!active&&!working&&Allowed()&&dispatch)Resume();}
    void Submit(const QJsonObject& value,const QJsonArray& previews) {
        if(Busy()||!Allowed()||!dispatch)return;
        draft=value;frozenPreviews=previews;key=value["key"].toString();active=true;valid=false;ResetBudget();
        Exchange("submit",value);Notify();
    }
    void Cancel() {
        if(!CanCancel())return;StopPolling();const auto revision=snapshot["revision"].toString();const auto token=serial;
        QMessageBox box(QMessageBox::Question,QStringLiteral("取消尚未发送的工资条"),QStringLiteral("仅停止尚未开始发送的项。已提交邮箱服务、正在发送或结果未知的项不会因此撤回。是否继续？"),QMessageBox::Yes|QMessageBox::No,this);
        box.setObjectName("payslipTaskCancelConfirmation");box.setDefaultButton(QMessageBox::No);box.setTextFormat(Qt::PlainText);
        if(box.exec()!=QMessageBox::Yes||!Current(token)||!CanCancel()||snapshot["revision"].toString()!=revision)return;
        ResetBudget();auto data=Identity();data["confirmed"]=true;data["expectedRevision"]=revision;Exchange("cancel",data);
    }
    void BindOriginal(const QJsonObject& value,const QJsonArray& previews){
        if(!CanBindOriginal())return;
        StopPolling();bindingDraft=value;bindingPreviews=previews;Exchange("bind-draft",value);
    }
    void Invalidate() {
        ++serial;StopPolling();working=false;active=false;valid=false;id.clear();key.clear();snapshot={};draft={};frozenPreviews={};bindingDraft={};bindingPreviews={};
        if(table){table->setRowCount(0);details->setChecked(false);}if(authority)observedRevision=authority->Revision();
        if(summary)summary->setText(QStringLiteral("账号授权已变化，已清空本地任务信息；重新登录后可查询原任务。"));Notify();
    }
private:
    WorkAuthorization* authority=nullptr;quint64 observedRevision=0,serial=0;
    Dispatch dispatch;QString id,key;QJsonObject snapshot,draft,bindingDraft;QJsonArray frozenPreviews,bindingPreviews;
    bool active=false,working=false,valid=false,automatic=false;int polls=0;QElapsedTimer budget;
    QLabel* summary=nullptr;QTableWidget* table=nullptr;QPushButton *query,*pause,*details,*retry,*close,*original;QTimer *poll; QMetaObject::Connection authorityChanged;
    QPushButton* Button(QHBoxLayout* layout,const QString& text,const char* name){auto* button=new QPushButton(text,this);button->setObjectName(name);layout->addWidget(button);return button;}
    bool Allowed()const{return authority&&observedRevision==authority->Revision()&&authority->Allows("purchase-sales-invoices");}
    bool HasDraft()const{return !draft.value("messages").toArray().isEmpty();}
    bool Current(quint64 token)const{return token==serial&&Allowed()&&observedRevision==authority->Revision();}
    QJsonObject Identity()const{return id.isEmpty()?QJsonObject{{"key",key}}:QJsonObject{{"id",id}};}
    void StopPolling(){automatic=false;if(poll)poll->stop();}
    void ResetBudget(){polls=0;budget.start();automatic=true;}
    bool CanRetry()const{return valid&&HasDraft()&&snapshot["originalDraftLoaded"].toBool();}
    bool CanClose()const{return active&&valid&&snapshot["complete"].toBool()&&!snapshot["recoveryRequired"].toBool()&&snapshot["counts"].toObject()["unknown"].toInt()==0;}
    QJsonArray Selected()const{
        QJsonArray rows;if(!CanRetry())return rows;
        for(int i=0;i<table->rowCount();++i){const auto item=table->item(i,0);if(item&&item->flags().testFlag(Qt::ItemIsUserCheckable)&&item->checkState()==Qt::Checked)rows.append(table->item(i,1)->text().toInt());}return rows;
    }
    void Refresh(){
        const bool enabled=Allowed()&&bool(dispatch)&&!working;
        query->setText(active?QStringLiteral("查询进度"):QStringLiteral("恢复上次任务"));query->setEnabled(enabled);
        pause->setEnabled(Allowed()&&automatic);details->setEnabled(active&&table->rowCount()>0);
        retry->setVisible(active);close->setVisible(active);retry->setEnabled(enabled&&CanRetry()&&!Selected().isEmpty());close->setEnabled(enabled&&CanClose());
        original->setVisible(NeedsOriginalDraft());original->setEnabled(enabled&&valid&&NeedsOriginalDraft());
        setVisible(active||working);query->setVisible(active);pause->hide();
        table->setEnabled(enabled);retry->setToolTip(CanRetry()?QStringLiteral("仅允许重试明确失败且后台允许重试的项目。"):QStringLiteral("须保留原批冻结内容并核对后重试；恢复查询不会重新生成或发送附件。"));
    }
    void Notify(){Refresh();if(changed)changed(snapshot);}
    void Resume(){
        if(working||!Allowed()||!dispatch)return;
        observedRevision=authority->Revision();ResetBudget();Exchange(active?QStringLiteral("query"):QStringLiteral("recover"),Identity());
    }
    void Poll(){
        if(!automatic||working||!active||!Allowed())return;
        if(polls>=20||budget.elapsed()>=120000){StopPolling();summary->setText(QStringLiteral("本次自动查询已暂停，原任务仍保留。请稍后点击“查询进度”，暂勿重新发送。"));Notify();return;}
        ++polls;Exchange("query",Identity());
    }
    void Exchange(const QString& action,const QJsonObject& data){
        if(working||!Allowed()||observedRevision!=authority->Revision()||!dispatch)return;
        working=true;const auto token=++serial;const auto originalId=id,originalKey=key;QPointer<PayslipTaskView> self(this);
        summary->setText(action=="recover"?QStringLiteral("正在查询上次任务，不会重新发送……"):QStringLiteral("正在核对发送任务……"));Notify();
        dispatch(action,data,[this,self,token,action,originalId,originalKey](const QJsonObject& result,const QString& error){
            if(!self||!Current(token))return;working=false;
            if(!error.isEmpty()){
                bindingDraft={};bindingPreviews={};
                const bool noTask=action=="submit"&&result["definitiveFailure"].isBool()&&result["definitiveFailure"].toBool()
                    &&result["queryRequired"].isBool()&&!result["queryRequired"].toBool()
                    &&result["recoveryRequired"].isBool()&&!result["recoveryRequired"].toBool();
                if(noTask){Invalidate();summary->setText(CustomerError::Safe(error)+QStringLiteral("\n本次未创建发送任务，可修改后重新核对。"));Notify();return;}
                valid=false;
                if(action=="recover"&&!result["recoveryRequired"].toBool()&&id.isEmpty()&&key.isEmpty())active=false;else active=true;
                if(action=="submit"&&(result["queryRequired"].toBool()||!result["definitiveFailure"].toBool())){
                    summary->setText(QStringLiteral("提交结果待确认，正在查询原任务，请勿重新发送。"));if(automatic)poll->start();
                }else {StopPolling();summary->setText(CustomerError::Safe(error)+(active?QStringLiteral("\n自动查询已停止；可稍后手动查询。结果确认前请勿重新发送。"):QString()));}
                Notify();return;
            }
            if(action=="close"&&result["closed"].toBool()){
                Invalidate();summary->setText(QStringLiteral("本批记录已关闭，可以处理下一批。"));Notify();return;
            }
            if(action=="bind-draft"){
                if(result["id"].toString()!=originalId||(!originalKey.isEmpty()&&result["key"].toString()!=originalKey)||!result["originalDraftLoaded"].toBool()){
                    bindingDraft={};bindingPreviews={};StopPolling();valid=false;summary->setText(QStringLiteral("原任务核对未通过，保留原任务，请查询后重新核对。"));Notify();return;
                }
                draft=bindingDraft;frozenPreviews=bindingPreviews;bindingDraft={};bindingPreviews={};
            }
            if(!Accept(result)){if(action=="bind-draft"){draft={};frozenPreviews={};}StopPolling();valid=false;active=true;summary->setText(QStringLiteral("任务结果不完整，原任务仍保留。请稍后查询，暂勿重新发送。"));Notify();return;}
            if(snapshot["complete"].toBool())StopPolling();
            else if(automatic)poll->start();Notify();
        });
    }
    bool Accept(const QJsonObject& result){
        if(result["id"].toString().isEmpty()||result["revision"].toString().isEmpty()||!result["counts"].isObject()||!result["items"].isArray()||!result["complete"].isBool())return false;
        const auto counts=result["counts"].toObject();int total=0;
        for(const auto& name:QStringList{"awaitingUpload","uploaded","queued","sending","accepted","failed","unknown","cancelled"}){const double n=counts[name].toDouble(-1);if(n<0||n>1000||std::floor(n)!=n)return false;total+=int(n);}if(total>1000)return false;
        snapshot=result;id=result["id"].toString();if(!result["key"].toString().isEmpty())key=result["key"].toString();active=true;valid=true;
        table->blockSignals(true);table->setRowCount(0);
        for(const auto& value:result["items"].toArray()){
            const auto item=value.toObject();const int row=table->rowCount();table->insertRow(row);
            QJsonObject message;for(const auto& entry:draft.value("messages").toArray())if(entry.toObject()["sourceRow"]==item["sourceRow"])message=entry.toObject();
            const bool retryable=CanRetry()&&item["state"].toString()=="failed"&&item["retryAllowed"].toBool()&&!message.isEmpty();
            const QStringList values{QString(),QString::number(item["sourceRow"].toInt()),message["name"].toString(),message["recipient"].toString(),PayslipTaskStateLabel(item["state"].toString()),item["errorCode"].toString().isEmpty()?QString():
                retryable?QStringLiteral("请核对收件信息后重试"):QStringLiteral("请先核对发送结果，避免重复发送")};
            for(int c=0;c<values.size();++c){auto* cell=new QTableWidgetItem(values[c]);cell->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);if(c==0&&retryable){cell->setFlags(cell->flags()|Qt::ItemIsUserCheckable);cell->setCheckState(Qt::Unchecked);}table->setItem(row,c,cell);}
        }
        table->blockSignals(false);
        summary->setText(QStringLiteral("本批%1人：待处理%2，发送中%3，已提交邮箱服务%4，失败%5，待核对%6，取消%7。接受投递不代表员工已收到或阅读。%8")
            .arg(total).arg(counts["awaitingUpload"].toInt()+counts["uploaded"].toInt()+counts["queued"].toInt()).arg(counts["sending"].toInt()).arg(counts["accepted"].toInt()).arg(counts["failed"].toInt()).arg(counts["unknown"].toInt()).arg(counts["cancelled"].toInt())
            .arg(snapshot["recoveryRequired"].toBool()?QStringLiteral("结果或操作仍待核对，原任务会保留。"):snapshot["complete"].toBool()?QStringLiteral("核对后可结束本批。"):QString()));return true;
    }
    QString RetryDetails(const QJsonArray& rows)const{
        QStringList details;
        for(const auto& source:rows)for(const auto& entry:draft["messages"].toArray()){
            const auto message=entry.toObject();if(message["sourceRow"]!=source)continue;QStringList fields;
            for(const auto& value:frozenPreviews)if(value.toObject()["sourceRow"]==source)for(const auto& field:value.toObject()["fields"].toArray()){const auto pair=field.toArray();fields<<pair[0].toString()+QStringLiteral("：")+pair[1].toString();}
            details<<QStringLiteral("来源行：%1\n员工：%2\n收件人：%3\n标题：%4\n正文：\n%5\n附件：%6\n字段与值：\n%7").arg(source.toInt()).arg(message["name"].toString(),message["recipient"].toString(),message["subject"].toString(),message["body"].toString(),message["filename"].toString(),fields.join('\n'));
        }return details.join(QStringLiteral("\n\n----------------\n\n"));
    }
    void Retry(){
        const auto rows=Selected();if(working||!Allowed()||rows.isEmpty())return;StopPolling();const auto revision=snapshot["revision"].toString();const auto token=serial;
        QMessageBox box(QMessageBox::Question,QStringLiteral("确认重试失败项"),QStringLiteral("实际发件邮箱：%1\n发件显示名称：%2\n只重试所选%3项明确失败的邮件。请展开详情核对原批冻结内容。结果未知和已提交项不会重试。").arg(draft["sender"].toString(),draft["displayName"].toString()).arg(rows.size()),QMessageBox::Yes|QMessageBox::No,this);
        box.setObjectName("payslipTaskRetryConfirmation");box.setDefaultButton(QMessageBox::No);box.setTextFormat(Qt::PlainText);box.setDetailedText(RetryDetails(rows));
        if(box.exec()!=QMessageBox::Yes||!Current(token)||working||!CanRetry()||snapshot["revision"].toString()!=revision)return;
        ResetBudget();auto data=Identity();data["confirmed"]=true;data["expectedRevision"]=revision;data["sourceRows"]=rows;Exchange("retry",data);
    }
    void Close(){
        if(working||!Allowed()||!CanClose())return;StopPolling();const auto token=serial;
        QMessageBox box(QMessageBox::Question,QStringLiteral("结束本批工资条"),QStringLiteral("关闭已核对的本批记录后，可处理下一批；此操作不会重发邮件。是否继续？"),QMessageBox::Yes|QMessageBox::No,this);box.setObjectName("payslipTaskCloseConfirmation");box.setDefaultButton(QMessageBox::No);box.setTextFormat(Qt::PlainText);
        if(box.exec()!=QMessageBox::Yes||!Current(token)||working||!CanClose())return;
        auto data=Identity();data["confirmed"]=true;Exchange("close",data);
    }
};

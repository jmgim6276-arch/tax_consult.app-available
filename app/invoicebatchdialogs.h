#pragma once
#include "customererror.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QGridLayout>
#include <QSet>
#include <QMap>
#include <QLineEdit>
#include <QFormLayout>
#include <QDate>
#include <QMenu>
#include <QUuid>

inline bool InvoiceBatchReimbursementSettings(QWidget* parent,QJsonObject& settings) {
    QDialog dialog(parent);dialog.setWindowTitle(QStringLiteral("报销单信息设置"));dialog.resize(580,520);auto* layout=new QVBoxLayout(&dialog);auto* form=new QFormLayout;layout->addLayout(form);QMap<QString,QLineEdit*> edits;
    const QStringList keys={"company","person","department","date","reason","bank","account","approved"};
    const QStringList labels={QStringLiteral("公司名称"),QStringLiteral("报销人"),QStringLiteral("报销部门"),QStringLiteral("报销日期"),QStringLiteral("报销事由"),QStringLiteral("收款方开户银行"),QStringLiteral("收款方银行账号"),QStringLiteral("核定金额（可留空）")};
    for(int i=0;i<keys.size();++i){auto* edit=new QLineEdit(settings.value(keys[i]).toString(keys[i]=="date"?QDate::currentDate().toString("yyyy-MM-dd"):QString()));edit->setMaxLength(500);edits.insert(keys[i],edit);form->addRow(labels[i],edit);}
    auto* note=new QLabel(QStringLiteral("申请金额按参与记录的价税合计汇总；重复票、购方异常默认计入。附件页数自动统计。核定金额和审批栏由人工填写，生成不代表已报销。"));note->setWordWrap(true);layout->addWidget(note);
    auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);layout->addWidget(buttons);QObject::connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);QObject::connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    if(dialog.exec()!=QDialog::Accepted)return false;
    for(auto it=edits.begin();it!=edits.end();++it)settings.insert(it.key(),it.value()->text().trimmed());return true;
}

inline QString InvoiceBatchCompanyKey(const QString& value) {
    QString key;for(const QChar c:value.normalized(QString::NormalizationForm_KC))if(!c.isSpace())key+=c;return key;
}
inline QStringList InvoiceBatchCompanies(const QJsonArray& records,QStringList& labels,QStringList* buyerIds=nullptr) {
    QStringList names,keys,ids;labels.clear();
    for(const auto& value:records){
        const auto fields=value.toObject().value("fields").toObject();const QString name=fields.value("buyer").toString().trimmed();
        const QString key=InvoiceBatchCompanyKey(name),id=InvoiceBatchCompanyKey(fields.value("buyerId").toString()).toUpper();
        if(key.isEmpty())continue;
        bool found=false;for(int i=0;i<keys.size();++i)if(keys[i]==key&&ids[i]==id){found=true;break;}
        if(!found){names.append(name);keys.append(key);ids.append(id);}
    }
    for(int i=0;i<names.size();++i){QString label=names[i];if(keys.count(keys[i])>1)label+=QStringLiteral("（税号：")+(ids[i].isEmpty()?QStringLiteral("未识别"):ids[i])+QStringLiteral("）");labels.append(label);}
    if(buyerIds)*buyerIds=ids;
    return names;
}
inline bool InvoiceBatchChooseCompany(QWidget* parent,const QStringList& companies,QString& company,const QStringList& labels=QStringList(),int* selected=nullptr) {
    if(selected)*selected=-1;
    if(companies.size()==1){company=companies.first();if(selected)*selected=0;return true;}
    if(companies.isEmpty())return true;
    QDialog dialog(parent);dialog.setObjectName("invoiceBatchCompanyDialog");dialog.setWindowTitle(QStringLiteral("请选择报销企业主体"));dialog.resize(620,360);
    auto* layout=new QVBoxLayout(&dialog);auto* note=new QLabel(QStringLiteral("票据包含多个购买方，请选择报销单抬头。全部导入票据仍计入金额；双击企业名称即可选择。"));note->setWordWrap(true);layout->addWidget(note);
    auto* table=new QTableWidget(companies.size(),1,&dialog);table->setObjectName("invoiceBatchCompanyTable");table->setHorizontalHeaderLabels({QStringLiteral("购买方名称")});table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);table->setSelectionBehavior(QAbstractItemView::SelectRows);table->setSelectionMode(QAbstractItemView::SingleSelection);table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    for(int row=0;row<companies.size();++row){const QString label=labels.size()==companies.size()?labels[row]:companies[row];auto* item=new QTableWidgetItem(label);item->setToolTip(label);table->setItem(row,0,item);}layout->addWidget(table,1);
    auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("选择"));buttons->button(QDialogButtonBox::Ok)->setEnabled(false);buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
    QObject::connect(table,&QTableWidget::itemSelectionChanged,&dialog,[table,buttons]{buttons->button(QDialogButtonBox::Ok)->setEnabled(table->currentRow()>=0);});
    QObject::connect(table,&QTableWidget::cellDoubleClicked,&dialog,[&dialog](int,int){dialog.accept();});QObject::connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);QObject::connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    if(dialog.exec()!=QDialog::Accepted||table->currentRow()<0)return false;
    company=companies[table->currentRow()];if(selected)*selected=table->currentRow();return true;
}

// Recompute on the reviewed snapshot: the worker's original warnings may be
// stale after manual edits. A duplicate by both hash and number counts once.
inline QString InvoiceBatchReimbursementWarning(const QJsonArray& records, const QString& company,
                                                const QString& buyerId, bool reimbursed)
{
    const QString selected = InvoiceBatchCompanyKey(company);
    QSet<QString> hashes;
    QSet<QPair<QString, QString>> numbers;
    int others = 0, missing = 0, duplicates = 0;
    for (const auto& value : records) {
        const auto record = value.toObject();
        const auto fields = record.value("fields").toObject();
        const auto buyer = InvoiceBatchCompanyKey(fields.value("buyer").toString());
        const auto id = InvoiceBatchCompanyKey(fields.value("buyerId").toString()).toUpper();
        if (buyer.isEmpty()) ++missing;
        else if (buyer != selected || id != buyerId) ++others;
        const auto hash = record.value("sha256").toString();
        const auto identity = qMakePair(InvoiceBatchCompanyKey(fields.value("code").toString()),
                                        InvoiceBatchCompanyKey(fields.value("number").toString()));
        if (hashes.contains(hash) || numbers.contains(identity)) ++duplicates;
        if (!hash.isEmpty()) hashes.insert(hash);
        if (!identity.second.isEmpty()) numbers.insert(identity);
    }
    QStringList problems;
    if (others) problems << QStringLiteral("其他购买方 %1 张").arg(others);
    if (missing) problems << QStringLiteral("购买方未识别 %1 张").arg(missing);
    if (duplicates) problems << QStringLiteral("疑似重复 %1 张").arg(duplicates);
    if (reimbursed) problems << QStringLiteral("本批已标记为已报销");
    if (problems.isEmpty()) return QString();
    return QStringLiteral("本次共 %1 张，%2。继续生成将全部计入报销金额。若需排除，请返回列表移除相应票据。")
            .arg(records.size()).arg(problems.join(QStringLiteral("，")));
}

inline QList<QPair<QString,QString>> InvoiceBatchFields(bool items=false) {
    const QString keys=items?QStringLiteral("name,spec,unit,quantity,price,amount,rate,tax"):QStringLiteral("code,number,date,check,machine,buyer,buyerId,buyerAddress,buyerBank,seller,sellerId,sellerAddress,sellerBank,password,remarks,payee,reviewer,issuer,amount,tax,total");
    const QString labels=items?QStringLiteral("项目名称,规格型号,单位,数量,单价,金额,税率,税额"):QStringLiteral("发票代码,发票号码,开票日期,校验码,机器编号,购买方名称,购买方税号,购买方地址电话,购买方开户行及账号,销售方名称,销售方税号,销售方地址电话,销售方开户行及账号,密码区,备注,收款人,复核,开票人,合计金额,合计税额,价税合计");
    const auto k=keys.split(',');const auto l=labels.split(',');QList<QPair<QString,QString>> result;
    for(int i=0;i<k.size();++i)result.append(qMakePair(k[i],l[i]));return result;
}
inline bool InvoiceBatchDigitalField(const QString& key) { return QString("number,date,buyer,buyerId,seller,sellerId,remarks,issuer,amount,tax,total").split(',').contains(key); }

class InvoiceBatchReview : public QDialog {
public:
    explicit InvoiceBatchReview(const QJsonArray& input,QWidget* parent,bool allRecords=false):QDialog(parent),records(input) {
        setWindowTitle(QStringLiteral("核对票据信息"));resize(1060,640);auto* layout=new QVBoxLayout(this);
        auto* note=new QLabel(allRecords?QStringLiteral("全部导入票据用于报销和 Excel，重复票、购方不一致也计入。此处可选修正票头和商品；空白字段表示未识别，金额以原票为准。需排除文件请返回列表移除。此处不是发票真伪查验。"):QStringLiteral("重复票、购方不一致默认保留并计入。可修改识别结果、核对商品明细或取消参与；空白字段表示未识别，金额以原票为准。此处不是发票真伪查验。"));note->setWordWrap(true);layout->addWidget(note);
        table=new QTableWidget(records.size(),InvoiceBatchFields().size()+4,this);table->setObjectName("invoiceBatchReviewTable");
        QStringList labels={QStringLiteral("参与"),QStringLiteral("已核对"),QStringLiteral("来源文件"),QStringLiteral("核对提示")};for(const auto& field:InvoiceBatchFields())labels<<field.second;
        table->setHorizontalHeaderLabels(labels);table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);table->setColumnWidth(2,180);table->setColumnWidth(3,230);layout->addWidget(table,1);
        if(allRecords)table->setColumnHidden(0,true);
        for(int r=0;r<records.size();++r){const auto record=records[r].toObject();
            for(int c=0;c<2;++c){auto* item=new QTableWidgetItem;item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsUserCheckable);item->setCheckState(record.value(c==0?"included":"reviewed").toBool(c==0)?Qt::Checked:Qt::Unchecked);table->setItem(r,c,item);}
            auto* source=new QTableWidgetItem(QFileInfo(record.value("path").toString()).fileName());source->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);source->setToolTip(record.value("path").toString());table->setItem(r,2,source);
            QStringList warnings;for(const auto& w:record.value("warnings").toArray())warnings<<CustomerError::Safe(w.toString(),QStringLiteral("请核对原票内容。"));auto* warning=new QTableWidgetItem(warnings.join(QStringLiteral("；")));warning->setToolTip(warning->text());warning->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);table->setItem(r,3,warning);
            int c=4;for(const auto& field:InvoiceBatchFields()){auto* item=new QTableWidgetItem(record.value("fields").toObject().value(field.first).toString());const auto ev=record.value("evidence").toObject().value(field.first).toObject();item->setToolTip(QStringLiteral("来源第%1页：%2").arg(ev.value("page").toInt()).arg(ev.value("text").toString()));table->setItem(r,c++,item);}
        }
        auto* row=new QHBoxLayout;auto* source=new QPushButton(QStringLiteral("打开所选原票"));auto* items=new QPushButton(QStringLiteral("商品明细 / 原文"));row->addWidget(source);row->addWidget(items);row->addStretch();layout->addLayout(row);
        connect(source,&QPushButton::clicked,this,[this]{int r=table->currentRow();if(r>=0){const QString path=records[r].toObject().value("path").toString();if(!QDesktopServices::openUrl(QUrl::fromLocalFile(path)))CustomerError::Show(this,QStringLiteral("无法打开原票，请检查文件是否已移动或删除，以及电脑能否打开 PDF。"));}});
        connect(items,&QPushButton::clicked,this,[this]{EditItems();});
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("采用本次核对结果"));buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
        connect(buttons,&QDialogButtonBox::accepted,this,[this]{Save();accept();});connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
    }
    QJsonArray Records() const {return records;}
private:
    void Save(){for(int r=0;r<records.size();++r){auto record=records[r].toObject();auto fields=record.value("fields").toObject();bool changed=false;int c=4;for(const auto& field:InvoiceBatchFields()){const QString value=table->item(r,c++)->text().trimmed();changed|=value!=fields.value(field.first).toString();fields.insert(field.first,value);}record.insert("fields",fields);record.insert("included",table->item(r,0)->checkState()==Qt::Checked);record.insert("reviewed",table->item(r,1)->checkState()==Qt::Checked);if(changed)record.insert("manuallyEdited",true);records[r]=record;}}
    void EditItems(){const int r=table->currentRow();if(r<0)return;auto record=records[r].toObject();QDialog dialog(this);dialog.setWindowTitle(QStringLiteral("商品明细与来源原文"));dialog.resize(900,600);auto* layout=new QVBoxLayout(&dialog);auto* tabs=new QTabWidget(&dialog);auto* grid=new QTableWidget(0,8,tabs);QStringList labels;for(const auto& f:InvoiceBatchFields(true))labels<<f.second;grid->setHorizontalHeaderLabels(labels);
        for(const auto& value:record.value("items").toArray()){int row=grid->rowCount();grid->insertRow(row);int c=0;for(const auto& f:InvoiceBatchFields(true))grid->setItem(row,c++,new QTableWidgetItem(value.toObject().value(f.first).toString()));grid->item(row,0)->setData(Qt::UserRole,value.toObject());}
        tabs->addTab(grid,QStringLiteral("商品明细（可修改）"));auto* raw=new QTextEdit;raw->setReadOnly(true);raw->setPlainText(record.value("rawText").toString());tabs->addTab(raw,QStringLiteral("识别原文"));layout->addWidget(tabs);
        auto* row=new QHBoxLayout;auto* add=new QPushButton(QStringLiteral("新增商品"));auto* remove=new QPushButton(QStringLiteral("删除所选商品"));row->addWidget(add);row->addWidget(remove);layout->addLayout(row);connect(add,&QPushButton::clicked,&dialog,[grid]{if(grid->rowCount()<200){int r=grid->rowCount();grid->insertRow(r);for(int c=0;c<8;++c)grid->setItem(r,c,new QTableWidgetItem);}});connect(remove,&QPushButton::clicked,&dialog,[grid]{if(grid->currentRow()>=0)grid->removeRow(grid->currentRow());});
        auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);layout->addWidget(buttons);connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        if(dialog.exec()==QDialog::Accepted){QJsonArray items;for(int row=0;row<grid->rowCount();++row){QJsonObject item=grid->item(row,0)->data(Qt::UserRole).toJsonObject();if(item.value("id").toString().isEmpty())item.insert("id","manual-"+QUuid::createUuid().toString());int c=0;for(const auto& f:InvoiceBatchFields(true))item.insert(f.first,grid->item(row,c++)->text().trimmed());items.append(item);}record.insert("items",items);record.insert("manuallyEdited",true);records[r]=record;}
    }
    QJsonArray records;QTableWidget* table;
};

inline bool InvoiceBatchExcelSettings(QWidget* parent,QJsonObject& settings,int initialTab=0){
    QDialog dialog(parent);dialog.setWindowTitle(QStringLiteral("Excel 导出设置"));dialog.resize(760,580);auto* layout=new QVBoxLayout(&dialog);auto* tabs=new QTabWidget;layout->addWidget(tabs);
    QMap<QString,QList<QCheckBox*>> checks;
    for(const QString& kind:{QString("traditional"),QString("digital")}){auto* page=new QWidget;auto* column=new QVBoxLayout(page);auto* toggles=new QHBoxLayout;auto* all=new QPushButton(QStringLiteral("全选"));auto* none=new QPushButton(QStringLiteral("取消全选"));toggles->addWidget(all);toggles->addWidget(none);column->addLayout(toggles);auto* grid=new QGridLayout;column->addLayout(grid);int n=0;
        auto fields=InvoiceBatchFields();for(auto f:InvoiceBatchFields(true)){f.first="item_"+f.first;fields.append(f);}
        for(const auto& field:fields){if(kind=="digital"&&!field.first.startsWith("item_")&&!InvoiceBatchDigitalField(field.first))continue;auto* check=new QCheckBox(field.second);check->setProperty("field",field.first);check->setChecked(!settings.contains(kind)||settings.value(kind).toArray().contains(field.first));grid->addWidget(check,n/3,n%3);checks[kind].append(check);++n;}
        const auto list=checks[kind];QObject::connect(all,&QPushButton::clicked,&dialog,[list]{for(auto* c:list)c->setChecked(true);});QObject::connect(none,&QPushButton::clicked,&dialog,[list]{for(auto* c:list)c->setChecked(false);});column->addStretch();tabs->addTab(page,kind=="digital"?QStringLiteral("数电票（19项）"):QStringLiteral("传统电票（29项）"));}
    auto* custom=new QWidget;auto* col=new QVBoxLayout(custom);auto* note=new QLabel(QStringLiteral("最多5列；双击单元格修改。列名必填，宽度可留空或填写2–80；固定内容可留空。"));note->setWordWrap(true);col->addWidget(note);auto* table=new QTableWidget(0,3);table->setHorizontalHeaderLabels({QStringLiteral("列名"),QStringLiteral("列宽"),QStringLiteral("每行固定内容")});table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);col->addWidget(table);
    for(const auto& v:settings.value("custom").toArray()){const auto item=v.toObject();int row=table->rowCount();table->insertRow(row);int c=0;for(const auto& key:{QString("name"),QString("width"),QString("value")})table->setItem(row,c++,new QTableWidgetItem(item.value(key).toVariant().toString()));}
    auto* buttonsRow=new QHBoxLayout;for(int i=0;i<3;++i){auto* b=new QPushButton(QStringList{QStringLiteral("新增"),QStringLiteral("删除所选"),QStringLiteral("清空")}.at(i));buttonsRow->addWidget(b);QObject::connect(b,&QPushButton::clicked,&dialog,[table,i]{if(i==0&&table->rowCount()<5){int r=table->rowCount();table->insertRow(r);for(int c=0;c<3;++c)table->setItem(r,c,new QTableWidgetItem);}else if(i==1&&table->currentRow()>=0)table->removeRow(table->currentRow());else if(i==2)table->setRowCount(0);});}col->addLayout(buttonsRow);
    table->setContextMenuPolicy(Qt::CustomContextMenu);QObject::connect(table,&QWidget::customContextMenuRequested,&dialog,[table](const QPoint& point){const int row=table->rowAt(point.y());if(row<0)return;QMenu menu(table);auto* remove=menu.addAction(QStringLiteral("删除此列"));if(menu.exec(table->viewport()->mapToGlobal(point))==remove)table->removeRow(row);});
    auto* before=new QCheckBox(QStringLiteral("自定义列放在发票字段之前"));before->setChecked(settings.value("customBefore").toBool());col->addWidget(before);tabs->addTab(custom,QStringLiteral("自定义列"));
    tabs->setCurrentIndex(initialTab);
    auto* buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);layout->addWidget(buttons);QObject::connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    QObject::connect(buttons,&QDialogButtonBox::accepted,&dialog,[&]{QSet<QString> names;for(int r=0;r<table->rowCount();++r){const QString name=table->item(r,0)->text().trimmed(),width=table->item(r,1)->text().trimmed();bool ok=true;double w=width.isEmpty()?12:width.toDouble(&ok);if(name.isEmpty()||names.contains(name)||!ok||w<2||w>80){QMessageBox::warning(&dialog,QStringLiteral("请检查设置"),QStringLiteral("列名不能为空或重复，列宽须为2–80或留空。"));return;}names.insert(name);}dialog.accept();});
    if(dialog.exec()!=QDialog::Accepted)return false;
    for(auto it=checks.begin();it!=checks.end();++it){QJsonArray list;for(auto* c:it.value())if(c->isChecked())list.append(c->property("field").toString());settings.insert(it.key(),list);}QJsonArray columns;for(int r=0;r<table->rowCount();++r)columns.append(QJsonObject{{"name",table->item(r,0)->text().trimmed()},{"width",table->item(r,1)->text().trimmed()},{"value",table->item(r,2)->text()}});settings.insert("custom",columns);settings.insert("customBefore",before->isChecked());return true;
}

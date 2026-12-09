#include "contracttemplatedialog.h"
#include "workauthorization.h"
#include <QFileDialog>
#include <QHeaderView>
#include <QHideEvent>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSplitter>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <algorithm>

ContractTemplateDialog::ContractTemplateDialog(const QString& path,const QString& libraryRoot,
                                             WorkAuthorization* authorization,QWidget* parent)
    :QDialog(parent),m_libraryRoot(libraryRoot),m_authorization(authorization)
{
    setObjectName("contractTemplateDialog");resize(960,740);
    auto root=new QVBoxLayout(this);
    auto guide=new QLabel(QStringLiteral("填写原模板中的内容；不适用项请明确勾选“留空”。日期、金额及其大写需按原文逐项核对，系统不自动计算或改写条款。"),this);
    guide->setWordWrap(true);root->addWidget(guide);
    m_context=new QLabel(this);m_context->setObjectName("contractFieldContext");m_context->setTextFormat(Qt::PlainText);m_context->setWordWrap(true);m_context->setMaximumHeight(100);m_context->setTextInteractionFlags(Qt::TextSelectableByMouse);root->addWidget(m_context);
    auto split=new QSplitter(Qt::Vertical,this);root->addWidget(split,1);
    m_fields=new QTableWidget(0,3,split);m_fields->setObjectName("contractFields");
    m_fields->setAccessibleName(QStringLiteral("模板填写项、内容和明确留空"));
    m_fields->setHorizontalHeaderLabels({QStringLiteral("填写项"),QStringLiteral("内容"),QStringLiteral("留空")});
    m_fields->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);
    m_fields->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    m_fields->horizontalHeader()->setSectionResizeMode(2,QHeaderView::Fixed);m_fields->setColumnWidth(2,60);
    m_fields->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_fields->setSelectionMode(QAbstractItemView::SingleSelection);
    m_preview=new QPlainTextEdit(split);m_preview->setObjectName("contractPreview");m_preview->setReadOnly(true);
    m_preview->setAccessibleName(QStringLiteral("已填写合同正文核对"));m_preview->setPlaceholderText(QStringLiteral("填写完成后，点击“核对已填写正文”。此处核对文字，文档分页和版式以另存的 DOCX 为准。"));
    m_status=new QLabel(this);m_status->setObjectName("contractStatus");m_status->setWordWrap(true);m_status->setTextFormat(Qt::PlainText);root->addWidget(m_status);
    auto actions=new QHBoxLayout;root->addLayout(actions);
    auto clear=new QPushButton(QStringLiteral("清空填写"),this);clear->setObjectName("contractClear");actions->addWidget(clear);
    m_generate=new QPushButton(QStringLiteral("核对已填写正文"),this);m_generate->setObjectName("contractGenerate");actions->addWidget(m_generate);
    actions->addStretch();auto back=new QPushButton(QStringLiteral("返回"),this);actions->addWidget(back);
    m_save=new QPushButton(QStringLiteral("另存 DOCX…"),this);m_save->setObjectName("contractSave");m_save->setEnabled(false);actions->addWidget(m_save);
    for(auto button:findChildren<QPushButton*>()){button->setAutoDefault(false);button->setDefault(false);}
    QString error;const bool loaded=Allowed() && m_template.Load(path,error);m_generate->setEnabled(loaded);
    setWindowTitle(loaded?QStringLiteral("填写 %1").arg(m_template.Title()):QStringLiteral("填写合同或收据"));
    if(loaded){
        m_fields->setRowCount(m_template.Fields().size());
        for(int row=0;row<m_template.Fields().size();++row){
            const auto& field=m_template.Fields()[row];auto label=new QTableWidgetItem(field.label);
            label->setFlags(label->flags()&~Qt::ItemIsEditable);label->setToolTip(field.context);m_fields->setItem(row,0,label);
            auto value=new QTableWidgetItem;value->setData(Qt::UserRole,field.id);m_fields->setItem(row,1,value);
            auto blank=new QTableWidgetItem;blank->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable|Qt::ItemIsUserCheckable);blank->setCheckState(Qt::Unchecked);m_fields->setItem(row,2,blank);
        }
        Invalidate();
    }else m_status->setText(error.isEmpty()?QStringLiteral("合同资料权限已失效，请重新登录。"):error);
    connect(m_fields,&QTableWidget::currentCellChanged,this,[this](int row,int,int,int){
        if(row>=0 && row<m_template.Fields().size()){
            const auto& field=m_template.Fields()[row];const int start=qMax(0,field.context.indexOf(QStringLiteral("〔%1〕").arg(field.label))-60);
            m_context->setText((start>0?QStringLiteral("…"):QString())+field.context.mid(start,170)+(field.context.size()>start+170?QStringLiteral("…"):QString()));m_context->setToolTip(field.context);
        }
    });
    connect(m_fields,&QTableWidget::itemChanged,this,[this](QTableWidgetItem* item){
        if(item->column()==2){QSignalBlocker block(m_fields);auto value=m_fields->item(item->row(),1);auto flags=value->flags();value->setFlags(item->checkState()==Qt::Checked?flags&~Qt::ItemIsEditable:flags|Qt::ItemIsEditable);}
        Invalidate();
    });
    connect(clear,&QPushButton::clicked,this,&ContractTemplateDialog::Clear);
    connect(m_generate,&QPushButton::clicked,this,[this](){Preview();});
    connect(back,&QPushButton::clicked,this,&QDialog::reject);
    connect(m_save,&QPushButton::clicked,this,[this](){
        if(!Allowed())return;
        const auto path=QFileDialog::getSaveFileName(this,QStringLiteral("另存已填写的工作副本"),m_template.Title()+QStringLiteral("_已填写.docx"),"Word (*.docx)");
        if(path.isEmpty())return;
        QString error;if(!SaveTo(path,error))m_status->setText(error);else m_status->setText(QStringLiteral("工作副本已保存，原模板保留。请在 Word／WPS 中核对分页与完整条款。"));
    });
    SetAuthorization(authorization);
    m_fields->setCurrentCell(0,1);
}

void ContractTemplateDialog::SetAuthorization(WorkAuthorization* authorization) {
    QObject::disconnect(m_authorizationChanged);
    m_authorization=authorization;
    if(authorization)m_authorizationChanged=authorization->Watch(this,[this]{
        if(!Allowed()){Clear();reject();}
    });
}

bool ContractTemplateDialog::Allowed() const {return !m_authorization || m_authorization->Allows("contract-library");}

void ContractTemplateDialog::Invalidate()
{
    m_package.clear();m_preview->clear();m_save->setEnabled(false);
    int completed=0;
    for(int row=0;row<m_fields->rowCount();++row)
        if(!m_fields->item(row,1)->text().trimmed().isEmpty() || m_fields->item(row,2)->checkState()==Qt::Checked)++completed;
    m_status->setText(QStringLiteral("已填写或明确留空 %1 / %2 项。内容修改后需重新核对，再另存工作副本。").arg(completed).arg(m_fields->rowCount()));
}

bool ContractTemplateDialog::Preview()
{
    Invalidate();if(!Allowed() || !m_generate->isEnabled())return false;
    QMap<QString,QString> values;
    for(int row=0;row<m_fields->rowCount();++row){
        const auto text=m_fields->item(row,1)->text();const bool blank=m_fields->item(row,2)->checkState()==Qt::Checked;
        if(text.trimmed().isEmpty() && !blank){m_fields->setCurrentCell(row,1);m_fields->setFocus();m_status->setText(QStringLiteral("尚未填写“%1”；如不适用，请明确勾选留空。").arg(m_fields->item(row,0)->text()));return false;}
        values[m_template.Fields()[row].id]=blank?QString():text;
    }
    QStringList paragraphs;QString error;
    if(!m_template.Fill(values,m_package,paragraphs,error)){m_status->setText(error);return false;}
    m_preview->setPlainText(paragraphs.join("\n\n"));m_save->setEnabled(true);
    m_status->setText(QStringLiteral("请核对已填写正文。原模板条款及格式保留；此处不展示 Word 分页，填写内容仅保留在本次运行中。"));return true;
}

bool ContractTemplateDialog::SaveTo(const QString& path,QString& error)
{
    if(!Allowed() || m_package.isEmpty()){error=QStringLiteral("请先核对当前填写内容，并确认合同资料权限有效。");return false;}
    return m_template.Save(m_package,path,m_libraryRoot,error);
}

void ContractTemplateDialog::Clear()
{
    QSignalBlocker block(m_fields);
    for(int row=0;row<m_fields->rowCount();++row){m_fields->item(row,1)->setText(QString());m_fields->item(row,1)->setFlags(m_fields->item(row,1)->flags()|Qt::ItemIsEditable);m_fields->item(row,2)->setCheckState(Qt::Unchecked);}
    Invalidate();
}

void ContractTemplateDialog::hideEvent(QHideEvent* event)
{
    QDialog::hideEvent(event);
    Invalidate();
}

void ContractDialogCache::ClearDrafts()
{
    m_drafts.clear();
    for (const auto& dialog : m_recent) {
        if (dialog) dialog->Clear();
    }
}

void ContractDialogCache::SetAuthorization(WorkAuthorization* authorization, QWidget* owner)
{
    if (authorization == m_authorization) return;
    QObject::disconnect(m_changed);
    ClearDrafts();
    m_authorization = authorization;
    for (const auto& dialog : m_recent) {
        if (dialog) dialog->SetAuthorization(authorization);
    }
    if (authorization) {
        m_changed = authorization->Watch(owner, [this] {
            if (!m_authorization->Allows("contract-library")) ClearDrafts();
        });
    }
}

void ContractDialogCache::Trim()
{
    // A nested modal loop can leave more than one live editor visible.
    while (m_recent.size() > 2) {
        auto it = std::find_if(m_recent.begin(), m_recent.end(), [](const QPointer<ContractTemplateDialog>& d) {
            return !d || !d->isVisible();
        });
        if (it == m_recent.end()) return;
        const auto dialog = *it;
        m_recent.erase(it);
        if (!dialog) continue;
        Draft draft;
        draft.sourceHash = dialog->m_template.SourceHash();
        bool hasEdits = false;
        for (int row = 0; row < dialog->m_fields->rowCount(); ++row) {
            const QString value = dialog->m_fields->item(row, 1)->text();
            const bool blank = dialog->m_fields->item(row, 2)->checkState() == Qt::Checked;
            draft.fields.append(qMakePair(value, blank));
            hasEdits |= !value.isEmpty() || blank;
        }
        if (hasEdits && dialog->Allowed())
            m_drafts.insert(dialog->m_template.Source(), draft);
        delete dialog.data();
    }
}

void ContractDialogCache::Open(const QString& path, const QString& library, WorkAuthorization* authorization, QWidget* owner)
{
    SetAuthorization(authorization, owner);
    if (authorization && !authorization->Allows("contract-library")) return;
    QPointer<ContractTemplateDialog> editor;
    for (int i = m_recent.size() - 1; i >= 0; --i) {
        auto cached = m_recent.at(i);
        if (!cached) { m_recent.removeAt(i); continue; }
        if (cached->m_template.Source() != path) continue;
        if (cached->isVisible()) { cached->raise(); cached->activateWindow(); return; }
        m_recent.removeAt(i);
        if (cached->SourceCurrent()) editor = cached;
        else delete cached.data();
        break;
    }
    if (!editor) {
        editor = new ContractTemplateDialog(path, library, authorization, owner);
        const Draft saved = m_drafts.take(path);
        if (!saved.sourceHash.isEmpty() && saved.sourceHash == editor->m_template.SourceHash() &&
            saved.fields.size() == editor->m_fields->rowCount()) {
            for (int i = 0; i < saved.fields.size(); ++i) {
                editor->m_fields->item(i, 1)->setText(saved.fields[i].first);
                editor->m_fields->item(i, 2)->setCheckState(saved.fields[i].second ? Qt::Checked : Qt::Unchecked);
            }
        }
    }
    m_recent.append(editor);
    editor->exec();
    if (editor) Trim();
}

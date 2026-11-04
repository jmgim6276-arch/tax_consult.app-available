#include "contentcatalog.h"
#pragma once

#include "taxburdenpanel.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QGridLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMap>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextDocumentFragment>
#include <QTextBrowser>
#include <QToolButton>
#include <QVBoxLayout>
#include <functional>

// Values transcribed from the user's original reference table (2026-10-14
// 170315.png). They are selectable historical references, not new tax rules.
namespace InvoiceUpliftUi {
struct IndustryMargin {
    QString industry;
    QString percent;
};

inline QList<IndustryMargin> Margins()
{
    if(ContentCatalog::Current().entries.contains("industry-margin")) {
        QList<IndustryMargin> rows;
        for(const auto value:ContentCatalog::Document("industry-margin").value("entries").toArray()) {
            const auto item=value.toObject();rows.append({item.value("name").toString(),QString::number(item.value("value").toDouble(),'g',12)});
        }
        return rows;
    }
    static const QList<IndustryMargin> values={
        {"食品、饮料","31.08"}, {"农、林、牧、渔业","20.42"},
        {"纺织、服装、皮毛","19.29"}, {"木材、家具","27.02"},
        {"批发和零售贸易","13.2"}, {"交通运输、仓储业","24.41"},
        {"信息技术业","25.62"}, {"社会服务业","32.04"},
        {"传播与文化产业","28.93"}, {"电力、煤气、水","9.8"},
        {"电子","17.1"}, {"金融、保险业","33.94"},
        {"金属、非金属","13.25"}, {"采掘业","22.11"},
        {"造纸、印刷","21.37"}, {"医药、生物制品","28.25"},
        {"石油、化学、塑胶、塑料","14.85"}, {"机械、设备、仪表","16.80"},
        {"建筑业","11.64"}, {"房地产业","39.89"},
        {"其他制造业","15.64"}, {"综合类","17.81"}
    };
    return values;
}

class MarginDialog : public QDialog {
public:
    explicit MarginDialog(const QString& current, QWidget* parent=nullptr)
        : QDialog(parent)
    {
        setObjectName("invoiceUpliftMarginDialog");
        setWindowTitle(QStringLiteral("各行业毛利率参考值"));
        setWindowFlag(Qt::WindowContextHelpButtonHint,false);
        setModal(true);
        setStyleSheet(QStringLiteral(
            "QDialog#invoiceUpliftMarginDialog{background:#EDF4FB;}"
            "QPushButton{color:#164B82;background:#FFFFFF;border:1px solid #C7D9EE;"
            "border-radius:3px;padding:3px 8px;font-size:14px;min-height:0;min-width:0;}"
            "QPushButton:hover{background:#DDEBFA;}"
            "QPushButton:checked{background:#1768B3;color:#FFFFFF;border-color:#1768B3;}"
            "QPushButton:focus{border:2px solid #1768B3;padding:2px 7px;}"
            "QPushButton:disabled{color:#7B8590;background:#E1E5EA;}"));
        auto layout=new QVBoxLayout(this);
        layout->setContentsMargins(14,14,14,12);layout->setSpacing(12);
        auto grid=new QGridLayout;
        grid->setHorizontalSpacing(16);grid->setVerticalSpacing(6);
        layout->addLayout(grid);
        auto actions=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
        actions->setObjectName("invoiceUpliftMarginActions");
        m_confirm=actions->button(QDialogButtonBox::Ok);
        m_confirm->setText(QStringLiteral("确定"));m_confirm->setEnabled(false);
        m_confirm->setObjectName("invoiceUpliftMarginConfirm");
        actions->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        actions->button(QDialogButtonBox::Cancel)->setObjectName("invoiceUpliftMarginCancel");
        connect(actions,&QDialogButtonBox::accepted,this,&QDialog::accept);
        connect(actions,&QDialogButtonBox::rejected,this,&QDialog::reject);
        for(int index=0;index<Margins().size();++index) {
            const auto item=Margins().at(index);
            auto button=new QPushButton(QStringLiteral("%1：%2%")
                .arg(item.industry,item.percent),this);
            button->setObjectName(QStringLiteral("invoiceUpliftMargin_%1").arg(index));
            button->setProperty("marginPercent",item.percent);
            button->setCheckable(true);button->setMinimumSize(234,27);
            m_options<<button;grid->addWidget(button,index/2,index%2);
            connect(button,&QPushButton::clicked,this,[this,index](){Select(index);});
            bool valid=false;
            const double value=current.toDouble(&valid);
            if(valid && qAbs(value-item.percent.toDouble())<0.000001)
                m_selected=index;
        }
        layout->addWidget(actions);
        if(m_selected>=0)Select(m_selected);
        setFixedSize(sizeHint());
    }

    QString SelectedPercent() const
    {
        return m_selected<0?QString():Margins().at(m_selected).percent;
    }

private:
    void Select(int index)
    {
        m_selected=index;
        for(int option=0;option<m_options.size();++option)
            m_options.at(option)->setChecked(option==index);
        m_confirm->setEnabled(true);
    }
    QList<QPushButton*> m_options;
    QPushButton* m_confirm=nullptr;
    int m_selected=-1;
};

inline QWidget* Fields(QWidget* parent,const QMap<QString,QWidget*>& cells,
    const QMap<QString,QWidget*>& inputs,const QMap<QString,QLabel*>& labels,
    const QIcon& editIcon,const std::function<void()>& openMargin,
    const std::function<void()>& openVat)
{
    auto fields=new QWidget(parent);fields->setObjectName("invoiceUpliftFields");
    auto grid=new QGridLayout(fields);
    grid->setContentsMargins(0,0,0,0);
    grid->setHorizontalSpacing(0);grid->setVerticalSpacing(4);
    // Separate the two enterprise choices from the five transaction inputs.
    grid->setRowMinimumHeight(2,16);
    const QStringList order={"incomeRate","general","gross","invoiceType","region","burden","supplierUplift"};
    for(int index=0;index<order.size();++index) {
        const auto id=order.at(index);auto cell=cells.value(id);
        if(!cell)continue;
        const bool choice=index<2;
        auto label=labels.value(id);
        if(label) {
            label->setWordWrap(false);label->setFixedWidth(choice?115:301);
            label->setFixedHeight(26);
        }
        if(auto input=inputs.value(id))input->setFixedHeight(26);
        for(auto help:cell->findChildren<QToolButton*>())help->hide();
        cell->layout()->setSpacing(0);
        if(!choice) {
            auto row=qobject_cast<QHBoxLayout*>(cell->layout()->itemAt(0)->layout());
            if(row) {
                auto slot=new QWidget(cell);slot->setFixedSize(24,26);
                row->addWidget(slot);
                if(id=="burden") {
                    auto slotLayout=new QHBoxLayout(slot);slotLayout->setContentsMargins(0,0,0,0);
                    auto edit=new QToolButton(slot);edit->setObjectName("invoiceUpliftMarginEdit");
                    edit->setIcon(editIcon);edit->setIconSize(QSize(18,18));edit->setFixedSize(24,26);
                    edit->setAccessibleName(QStringLiteral("选择行业毛利率参考值"));
                    edit->setToolTip(edit->accessibleName());
                    edit->setStyleSheet(QStringLiteral("QToolButton{background:transparent;border:0;padding:0;}"
                        "QToolButton:focus{border:1px solid #1768B3;}"));
                    slotLayout->addWidget(edit);
                    QObject::connect(edit,&QToolButton::clicked,fields,openMargin);
                    auto vat=new QToolButton(slot);vat->setObjectName("invoiceUpliftVatEdit");
                    vat->setIcon(editIcon);vat->setIconSize(QSize(18,18));vat->setFixedSize(24,26);
                    vat->setAccessibleName(QStringLiteral("选择行业增值税税负率参考值"));
                    vat->setToolTip(vat->accessibleName());vat->setStyleSheet(edit->styleSheet());
                    slotLayout->addWidget(vat);
                    QObject::connect(vat,&QToolButton::clicked,fields,openVat);
                }
            }
        }
        grid->addWidget(cell,index+(index>=2?1:0),0);cell->show();
    }
    return fields;
}

inline QString OriginalNotes(const QList<int>& indices)
{
    QFile file(ContentCatalog::Path("source-help",QStringLiteral(":/smart-tax/source-help.json")));
    if(!file.open(QIODevice::ReadOnly))return QString();
    const auto notes=QJsonDocument::fromJson(file.readAll()).object().value("qkpjddlg").toArray();
    QStringList selected;
    for(int index:indices) {
        if(index<0 || index>=notes.size() || !notes.at(index).isString())return QString();
        selected<<notes.at(index).toString();
    }
    return selected.join(QStringLiteral("\n\n"));
}

inline void ShowOriginalNotes(const QString& title,const QList<int>& indices,QWidget* parent)
{
    const auto text=OriginalNotes(indices);
    if(text.isEmpty())return;
    QDialog dialog(parent);dialog.setObjectName("invoiceUpliftOriginalNotes");
    dialog.setWindowTitle(title);dialog.setWindowFlag(Qt::WindowContextHelpButtonHint,false);
    auto layout=new QVBoxLayout(&dialog);
    auto label=new QLabel(QStringLiteral("原版字段说明（历史资料）"),&dialog);
    label->setStyleSheet(QStringLiteral("color:#164B82;font-size:14px;font-weight:600;"));
    layout->addWidget(label);
    auto browser=new QTextBrowser(&dialog);browser->setObjectName("invoiceUpliftOriginalNotesText");
    browser->setStyleSheet(QStringLiteral("background:#FFFFFF;color:#163A5F;font-size:14px;border:1px solid #C7D9EE;"));
    browser->setPlainText(text);browser->setMinimumSize(580,340);layout->addWidget(browser);
    auto close=new QDialogButtonBox(QDialogButtonBox::Close,&dialog);
    close->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));
    QObject::connect(close,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    layout->addWidget(close);dialog.exec();
}

inline QList<QPushButton*> FooterLinks(QWidget* parent,QPushButton* contractAction,
    const std::function<bool()>& canRead)
{
    const QStringList titles={QStringLiteral("生成开票加点合同"),QStringLiteral("3种企业属性的不同"),
        QStringLiteral("增值税税负率计算方法"),QStringLiteral("毛利率计算方法"),
        QStringLiteral("一般纳税人和小规模的区别")};
    const QList<QList<int>> notes={{},{0,1,2},{},{16},{3,4,7}};
    QList<QPushButton*> links;
    for(int index=0;index<titles.size();++index) {
        auto link=new QPushButton(titles.at(index),parent);
        link->setObjectName(QStringLiteral("invoiceUpliftFooter_%1").arg(index));
        link->setFixedHeight(24);link->setCursor(Qt::PointingHandCursor);
        link->setStyleSheet(QStringLiteral(
            "QPushButton{background:transparent;border:0;color:#1768B3;text-decoration:underline;"
            "font-size:14px;font-weight:600;padding:0;min-height:0;min-width:0;}"
            "QPushButton:disabled{color:#526D88;text-decoration:none;}"
            "QPushButton:focus{border:1px solid #1768B3;}"));
        if(index==0) {
            link->setEnabled(contractAction && contractAction->isEnabled());
            link->setToolTip(link->isEnabled()?QStringLiteral("填写现有开票加点销售合同"):
                QStringLiteral("当前资料包缺少开票加点合同模板"));
            if(contractAction)QObject::connect(link,&QPushButton::clicked,contractAction,&QPushButton::click);
        } else if(index==2) {
            link->setEnabled(false);
            link->setToolTip(QStringLiteral("原版计算方法说明缺少原始内容，暂不可打开"));
        } else {
            const auto selected=notes.at(index);const auto title=titles.at(index);
            link->setEnabled(!OriginalNotes(selected).isEmpty());
            link->setToolTip(QStringLiteral("查看原版字段说明；原版动画未接入"));
            QObject::connect(link,&QPushButton::clicked,parent,[parent,canRead,title,selected](){
                if(canRead())ShowOriginalNotes(title,selected,parent);
            });
        }
        links<<link;
    }
    return links;
}

inline QString FullPreview(QString detail)
{
    // Remove only the migration wrapper heading. Keep every original business
    // paragraph, formula and amount; saved engine HTML is never rewritten.
    detail.remove(QRegularExpression(QStringLiteral("^\\s*<h3[^>]*>原版计算过程与说明</h3>"),
        QRegularExpression::CaseInsensitiveOption));
    // The reference page uses the existing blue/white application palette.
    // BlueSamplePreview also serves legacy sample screens whose dark treatment
    // is unsuitable for this page, so normalize only this invoice-uplift view.
    const auto backgrounds=QRegularExpression(
        QStringLiteral("(?<![-\\w])background(?:-color)?\\s*:\\s*(?:#103D6B|#050F28|white)\\b"),
        QRegularExpression::CaseInsensitiveOption);
    detail.replace(backgrounds,QStringLiteral("background-color:#FFFFFF"));
    const auto backgroundAttributes=QRegularExpression(
        QStringLiteral("\\bbgcolor\\s*=\\s*(['\\\"])(?:#103D6B|#050F28|white)\\1"),
        QRegularExpression::CaseInsensitiveOption);
    detail.replace(backgroundAttributes,QStringLiteral("bgcolor=\"#FFFFFF\""));
    const QPair<const char*,const char*> textColors[]={
        {"#F7FBFF","#163A5F"},{"#FFFFFF","#164B82"},{"#8DE5F4","#1768B3"},
        {"#D6EAFF","#164B82"},{"#9FDBFF","#1768B3"},{"#B8DFFF","#164B82"},
        {"#103D6B","#164B82"}
    };
    for(const auto& color:textColors) {
        const auto expression=QRegularExpression(QStringLiteral("(?<!-)color\\s*:\\s*%1")
            .arg(QString::fromLatin1(color.first)),QRegularExpression::CaseInsensitiveOption);
        detail.replace(expression,QStringLiteral("color:")+QString::fromLatin1(color.second));
    }
    detail.replace(QStringLiteral("padding:18px;line-height:1.8"),
        QStringLiteral("padding:4px 8px;line-height:115%;font-size:14px"));
    detail.replace(QStringLiteral("padding:18px;line-height:150%"),
        QStringLiteral("padding:4px 8px;line-height:115%;font-size:14px"));
    detail.replace(QStringLiteral("font-size:15px"),QStringLiteral("font-size:14px"));
    detail.replace(QStringLiteral("<p>"),QStringLiteral("<p style='margin:1px 0'>"));
    return detail;
}
}

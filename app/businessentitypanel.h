#pragma once

#include "dialogs/originalhelp.h"
#include "smarttaxengine.h"
#include "smarttaxtabulario.h"
#include "dialogs/calculatorcontroller.h"
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QScrollArea>
#include <QScreen>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>
#include <QHideEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QMimeData>
#include <QPropertyAnimation>
#include <QPointer>
#include <QPushButton>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTextBrowser>
#include <QTextCursor>
#include <QTextBlock>
#include <QTextFragment>
#include <QTextImageFormat>
#include <QImage>
#include <QVBoxLayout>
#include <cmath>
#include <functional>

// The original industry values remain in the combo model; only its popup changes.
class BusinessEntityIndustryCombo : public QComboBox
{
public:
    explicit BusinessEntityIndustryCombo(QWidget* parent):QComboBox(parent){}
    void showPopup() override
    {
        if(m_popup){m_popup->close();delete m_popup.data();}
        m_popup=new QFrame(this,Qt::Popup);m_popup->setObjectName("entityIndustryPopup");
        m_popup->setStyleSheet(QStringLiteral("QFrame#entityIndustryPopup{background:white;border:1px solid #8CB8ED;}"
            "QLabel{font-size:14px;font-weight:600;color:#164B82;background:white;}"
            "QPushButton{font-size:13px;background:white;color:#163A5F;border:1px solid #CBD8E6;border-radius:3px;padding:5px 3px;}"
            "QPushButton:hover,QPushButton:focus{background:#EFF6FF;border-color:#1768B3;}"
            "QPushButton:checked{background:#1768B3;color:white;border-color:#1768B3;}"));
        auto layout=new QVBoxLayout(m_popup);layout->setContentsMargins(12,12,12,12);
        auto scroll=new QScrollArea(m_popup);scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);
        auto contents=new QWidget(scroll);auto rows=new QVBoxLayout(contents);rows->setContentsMargins(0,0,0,0);rows->setSpacing(10);
        const QStringList titles={QStringLiteral("农、林、牧、渔业"),QStringLiteral("制造业"),QStringLiteral("服务业"),QStringLiteral("建筑业"),QStringLiteral("其他行业")};
        const QList<QList<int>> groups={{0,1,2,3,4},{5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,46},
            {28,29,32,33,34,35,36,30,31,37},{38,39,40,41},{42,43,44,45}};
        QPushButton* selected=nullptr;
        for(int g=0;g<groups.size();++g) {
            rows->addWidget(new QLabel(titles[g],contents));auto grid=new QGridLayout;grid->setSpacing(6);
            for(int n=0;n<groups[g].size();++n) {
                const int index=groups[g][n];if(index>=count())continue;
                auto button=new QPushButton(itemText(index),contents);button->setObjectName("entityIndustryOption_"+QString::number(index));
                button->setCheckable(true);button->setChecked(index==currentIndex());button->setMinimumHeight(30);
                button->setToolTip(itemText(index));button->setAccessibleName(itemText(index));grid->addWidget(button,n/5,n%5);
                connect(button,&QPushButton::clicked,this,[this,index](){setCurrentIndex(index);hidePopup();setFocus();});
                if(index==currentIndex())selected=button;
            }
            for(int c=0;c<5;++c)grid->setColumnStretch(c,1);rows->addLayout(grid);
        }
        rows->addStretch();scroll->setWidget(contents);layout->addWidget(scroll);
        const QRect available=QGuiApplication::primaryScreen()->availableGeometry();
        const QSize size(qMin(850,available.width()-24),qMin(610,available.height()-24));m_popup->resize(size);
        QPoint anchor=mapToGlobal(QPoint(0,height()));
        anchor.setX(qBound(available.left(),anchor.x(),available.right()-size.width()+1));
        anchor.setY(qBound(available.top(),anchor.y(),available.bottom()-size.height()+1));
        m_popup->move(anchor);m_popup->show();if(selected)selected->setFocus();
    }
    void hidePopup() override {if(m_popup)m_popup->hide();QComboBox::hidePopup();}
protected:
    void keyPressEvent(QKeyEvent* event) override
    {
        if(event->key()==Qt::Key_Space || event->key()==Qt::Key_Return || event->key()==Qt::Key_Enter){showPopup();return;}
        QComboBox::keyPressEvent(event);
    }
private:
    QPointer<QFrame> m_popup;
};

// Issue91: presentation only. The original engine owns every recommendation,
// tax amount, threshold and paragraph. Saved HTML is the host's full report.
class BusinessEntityResultBrowser : public QTextBrowser
{
public:
    explicit BusinessEntityResultBrowser(QWidget* parent):QTextBrowser(parent){}
    void SetPreview(const QString& html)
    {
        m_originals.clear();setHtml(html);
        for(auto block=document()->begin();block.isValid();block=block.next())for(auto it=block.begin();!it.atEnd();++it) {
            const auto fragment=it.fragment();if(!fragment.charFormat().isImageFormat())continue;
            const QString name=fragment.charFormat().toImageFormat().name();
            const int comma=name.indexOf(',');
            if(name.startsWith("data:image/png;base64,") && comma>=0)
                m_originals.insert(name,QImage::fromData(QByteArray::fromBase64(name.mid(comma+1).toLatin1())));
        }
        FitImages();
    }
protected:
    void resizeEvent(QResizeEvent* event) override {QTextBrowser::resizeEvent(event);FitImages();}
private:
    QMap<QString,QImage> m_originals;
    bool m_fitting=false;
    void FitImages()
    {
        if(m_fitting)return;m_fitting=true;
        const qreal dpr=qMax(qreal(1),viewport()->devicePixelRatioF());
        const qreal available=qMax(qreal(1),viewport()->width()-2*document()->documentMargin()-2);
        for(auto block=document()->begin();block.isValid();block=block.next())for(auto it=block.begin();!it.atEnd();++it) {
            const auto fragment=it.fragment();if(!fragment.charFormat().isImageFormat())continue;
            auto format=fragment.charFormat().toImageFormat();const auto original=m_originals.value(format.name());
            if(original.isNull())continue;
            const qreal width=std::floor(qMin(available,original.width()/dpr));
            const qreal height=width*original.height()/original.width();
            if(qAbs(format.width()-width)<0.01 && qAbs(format.height()-height)<0.01)continue;
            // Always resample the original resource, never a previous thumbnail.
            auto display=original.scaled(qMax(1,qRound(width*dpr)),qMax(1,qRound(height*dpr)),Qt::KeepAspectRatio,Qt::SmoothTransformation);
            display.setDevicePixelRatio(dpr);document()->addResource(QTextDocument::ImageResource,QUrl(format.name()),display);
            format.setWidth(width);format.setHeight(height);
            QTextCursor cursor(document());cursor.setPosition(fragment.position());cursor.setPosition(fragment.position()+fragment.length(),QTextCursor::KeepAnchor);cursor.setCharFormat(format);
        }
        m_fitting=false;
    }
};

class BusinessEntityPanel : public QWidget
{
public:
    std::function<WorkAuthorization*()> authorization;
    std::function<QString(const SmartTaxResult&)> render;
    std::function<void()> resultChanged;

    explicit BusinessEntityPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("businessEntityPanel");
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
        setStyleSheet(QStringLiteral(
            "QWidget#businessEntityPanel{background:#EDF4FB;color:#163A5F;}"
            "QLabel,QCheckBox{color:#163A5F;background:transparent;font-size:14px;}"
            "QLineEdit,QComboBox{color:#163A5F;background:white;border:1px solid #BFC9D5;border-radius:4px;padding:4px;min-height:24px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border-color:#1F6FEB;}"
            "QPushButton{color:#1768B3;background:white;border:1px solid #8CB8ED;border-radius:4px;padding:5px 12px;font-size:14px;}"
            "QPushButton:hover{background:#EFF6FF;}QPushButton:pressed{background:#DDEEFF;}"
            "QPushButton:disabled{color:#7B8590;border-color:#D6DCE3;}"
            "QPushButton#entityCalculate{color:white;background:#1F6FEB;border-color:#1F6FEB;font-weight:600;}"
            "QPushButton#entityCalculate:disabled{background:#E1E5EA;color:#7B8590;border-color:#D6DCE3;}"
            "QPushButton[entityLink=\"true\"]{background:transparent;border:0;padding:2px;font-size:13px;text-decoration:underline;}"
            "QTextBrowser{color:#163A5F;background:white;border:1px solid #C7D9EE;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(0,0,0,0);root->setSpacing(10);
        auto title=new QLabel(QStringLiteral("个人创业应该选择哪种经营主体类型？以及相应的优劣势分析"),this);
        title->setObjectName("entityTitle");title->setAlignment(Qt::AlignCenter);title->setWordWrap(true);
        title->setStyleSheet("font-size:20px;font-weight:700;color:#164B82;padding:4px 0;");root->addWidget(title);

        SmartTaxScenario scenario;
        for(const auto& item:SmartTaxEngine::Scenarios())if(item.id=="business-entity")scenario=item;
        auto fields=new QHBoxLayout;fields->setSpacing(12);
        m_industry=new BusinessEntityIndustryCombo(this);m_industry->setObjectName("entityInput_industry");
        m_industry->setMinimumWidth(100);m_industry->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        m_industry->setMinimumContentsLength(4);
        m_founders=new QComboBox(this);m_founders->setObjectName("entityInput_founders");
        m_founders->addItem(QStringLiteral("1个人"),1);m_founders->addItem(QStringLiteral("多个人"),2);
        m_gross=new QLineEdit(this);m_gross->setObjectName("entityInput_gross");
        m_cost=new QLineEdit(this);m_cost->setObjectName("entityInput_cost");
        for(auto edit:{m_gross,m_cost}){edit->setMinimumWidth(70);edit->setMaximumWidth(180);}
        for(const auto& field:scenario.fields) {
            if(field.id=="industry")for(int i=0;i<field.options.size();++i)m_industry->addItem(field.options[i],field.optionValues[i]);
            if(field.id=="gross" && field.hasDefault)m_gross->setText(QString::number(field.defaultValue,'f',2));
            if(field.id=="cost" && field.hasDefault)m_cost->setText(QString::number(field.defaultValue,'f',2));
        }
        AddField(fields,QStringLiteral("所处行业"),m_industry,2);
        AddField(fields,QStringLiteral("合伙人/股东数量"),m_founders,1);
        AddField(fields,QStringLiteral("预计年销售额"),m_gross,1);
        AddField(fields,QStringLiteral("预计年成本费用"),m_cost,1);
        m_gross->setToolTip(QStringLiteral("预计全年销售额，单位：元。"));
        m_cost->setToolTip(QStringLiteral("全年能取得发票的成本费用，以及相应的人员工资开支，单位：元。"));
        root->addLayout(fields);
        m_change=new QCheckBox(QStringLiteral("未来有可能吸纳新的股东/合伙人；或者被其他公司收购；或者去投资控股其他公司等"),this);
        m_change->setObjectName("entityFutureChange");root->addWidget(m_change);
        auto actions=new QHBoxLayout;actions->addStretch();
        m_calculate=new QPushButton(QStringLiteral("开始评估"),this);m_calculate->setObjectName("entityCalculate");m_calculate->setFixedWidth(150);
        actions->addWidget(m_calculate);actions->addSpacing(64);
        auto clear=new QPushButton(QStringLiteral("清空结果"),this);clear->setObjectName("entityClear");clear->setFixedWidth(150);
        actions->addWidget(clear);actions->addStretch();root->addLayout(actions);
        m_status=new QLabel(this);m_status->setObjectName("entityStatus");m_status->setWordWrap(true);root->addWidget(m_status);

        auto toolbar=new QHBoxLayout;toolbar->setSpacing(8);
        m_search=new QLineEdit(this);m_search->setObjectName("entitySearch");m_search->setPlaceholderText(QStringLiteral("输入关键字进行全文检索"));
        m_search->setAccessibleName(QStringLiteral("检索分析正文"));toolbar->addWidget(m_search,1);
        auto find=new QPushButton(QStringLiteral("查找下一处"),this);find->setObjectName("entityFind");toolbar->addWidget(find);
        m_copy=new QPushButton(QStringLiteral("复制结果"),this);m_copy->setObjectName("entityCopy");toolbar->addWidget(m_copy);
        m_save=new QPushButton(QStringLiteral("保存测算单"),this);m_save->setObjectName("entitySave");toolbar->addWidget(m_save);
        root->addLayout(toolbar);
        m_browser=new BusinessEntityResultBrowser(this);m_browser->setObjectName("entityResult");
        m_browser->setAccessibleName(QStringLiteral("经营主体类型分析完整正文"));
        m_browser->setOpenExternalLinks(false);m_browser->setMinimumHeight(120);
        m_browser->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        auto font=m_browser->font();font.setPixelSize(18);m_browser->setFont(font);
        m_browser->document()->setDocumentMargin(14);
        m_browser->document()->setDefaultStyleSheet("p{margin-top:0;margin-bottom:12px;line-height:150%;}");
        root->addWidget(m_browser,1);
        auto links=new QHBoxLayout;links->setSpacing(10);
        const QStringList titles={QStringLiteral("经营主体类型有哪些？"),QStringLiteral("公司的3大税种"),QStringLiteral("个体户的2大税种"),QStringLiteral("一般纳税人增值税税率"),QStringLiteral("小规模增值税税率")};
        for(int i=0;i<titles.size();++i) {
            auto link=new QPushButton(titles[i],this);link->setObjectName("entityReference_"+QString::number(i));link->setProperty("entityLink",true);
            const QStringList assets={"jyztlx","qy3dsz","gth2dsz","ybrzzssl"};
            if(i<assets.size()) OriginalHelp::Bind(link,assets.at(i));
            else {link->setEnabled(false);link->setToolTip(QStringLiteral("当前资料包缺少此入口的原版讲解。"));}
            links->addWidget(link,1);
        }
        root->addLayout(links);
        auto unavailable=new QLabel(QStringLiteral("小规模增值税税率讲解暂未提供。"),this);
        unavailable->setObjectName("entityReferenceStatus");unavailable->setWordWrap(true);unavailable->setStyleSheet("font-size:12px;color:#596572;");root->addWidget(unavailable);

        m_effect=new QGraphicsOpacityEffect(m_browser);m_effect->setOpacity(1);m_browser->setGraphicsEffect(m_effect);
        m_animation=new QPropertyAnimation(m_effect,"opacity",this);m_animation->setObjectName("entityResultFeedback");
        m_animation->setDuration(180);m_animation->setStartValue(0.8);m_animation->setEndValue(1.0);m_animation->setEasingCurve(QEasingCurve::OutCubic);
        m_controller=new CalculatorController(this);
        connect(m_controller,&CalculatorController::BusyChanged,this,[this](bool busy){m_calculate->setEnabled(!busy);m_calculate->setText(busy?QStringLiteral("评估中…"):QStringLiteral("开始评估"));});
        connect(m_controller,&CalculatorController::Completed,this,[this](const SmartTaxResult& result){
            if(!m_active)return;
            if(!result.ok){Notice(result.error);return;}
            m_html=render?render(result):QStringLiteral("<!doctype html><html><head><meta charset='utf-8'></head><body>")+result.detailHtml+QStringLiteral("</body></html>");
            // The historical renderer escapes its uncoloured <strong> token.
            // Interpret that formatting token only in the on-page preview;
            // keep the original complete export and the engine oracle intact.
            QString preview=result.detailHtml;
            preview.replace(QRegularExpression("&lt;strong&gt;([^<、。]+)"),QStringLiteral("<strong style='color:#1768B3'>\\1</strong>"));
            m_browser->SetPreview(preview);m_copy->setEnabled(true);m_save->setEnabled(true);
            m_status->setText(QStringLiteral("评估完成。下方显示完整分析正文。"));
            m_animation->stop();m_animation->start();if(resultChanged)resultChanged();
        });
        connect(m_calculate,&QPushButton::clicked,this,[this](){Calculate();});
        connect(clear,&QPushButton::clicked,this,[this](){Clear();});
        for(auto edit:{m_gross,m_cost}) {
            connect(edit,&QLineEdit::textChanged,this,[this](){Invalidate();});
            connect(edit,&QLineEdit::returnPressed,this,[this](){Calculate();});
        }
        for(auto combo:{m_industry,m_founders})connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int){Invalidate();});
        connect(m_change,&QCheckBox::toggled,this,[this](bool){Invalidate();});
        connect(find,&QPushButton::clicked,this,[this](){Find();});
        connect(m_search,&QLineEdit::returnPressed,this,[this](){Find();});
        connect(m_copy,&QPushButton::clicked,this,[this](){
            if(m_html.isEmpty())return;
            auto mime=new QMimeData;mime->setHtml(m_html);QTextDocument doc;doc.setHtml(m_html);mime->setText(doc.toPlainText());QApplication::clipboard()->setMimeData(mime);
        });
        connect(m_save,&QPushButton::clicked,this,[this](){
            const auto path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),QStringLiteral("开公司类型选择.html"),QStringLiteral("HTML (*.html);;CSV (*.csv)"));
            if(path.isEmpty())return;QString error;if(!SaveResult(path,&error))QMessageBox::warning(this,QStringLiteral("保存失败"),error);
        });
        Clear();
    }

    void SetActive(bool active) {m_active=active;if(!active){m_industry->hidePopup();m_controller->Invalidate();StopAnimation();}}
    void BorrowHost(QWidget* host,const QList<QWidget*>& controls)
    {
        if(m_host)return;
        m_host=host;m_hostStyle=host->styleSheet();m_hostMinimum=host->minimumSize();
        auto root=qobject_cast<QVBoxLayout*>(host->layout());m_hostMargins=root->contentsMargins();m_hostSpacing=root->spacing();
        for(int i=0;i<root->count();++i)m_hostStretches<<root->stretch(i);
        for(auto control:controls)if(control)m_hostControls.append(qMakePair(QPointer<QWidget>(control),!control->isHidden()));
    }
    void RestoreHost()
    {
        if(!m_host)return;
        m_host->setStyleSheet(m_hostStyle);m_host->setMinimumSize(m_hostMinimum);
        auto root=qobject_cast<QVBoxLayout*>(m_host->layout());root->setContentsMargins(m_hostMargins);root->setSpacing(m_hostSpacing);
        for(int i=0;i<m_hostStretches.size() && i<root->count();++i)root->setStretch(i,m_hostStretches[i]);
        for(const auto& saved:m_hostControls)if(saved.first)saved.first->setVisible(saved.second);
        m_host=nullptr;m_hostControls.clear();m_hostStretches.clear();
    }
    QString ResultHtml() const {return m_html;}
    bool SaveResult(const QString& path,QString* error=nullptr) const
    {
        if(m_html.isEmpty()){if(error)*error=QStringLiteral("当前参数尚无有效计算结果。");return false;}
        const QByteArray bytes=QFileInfo(path).suffix().compare("csv",Qt::CaseInsensitive)==0?SmartTaxTabularIo::ResultCsv(m_html):m_html.toUtf8();
        QSaveFile file(path);
        if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit()){if(error)*error=file.errorString();return false;}
        return true;
    }
    void Calculate()
    {
        if(!m_active || m_controller->IsBusy())return;
        Clear();SmartTaxRequest request;request.scenarioId="business-entity";request.unit=SmartTaxRequest::Yuan;
        request.values["industry"]=m_industry->currentData().toDouble();request.values["founders"]=m_founders->currentData().toDouble();
        if(m_industry->currentIndex()<0)request.values["industry"]=-1;
        if(m_founders->currentIndex()<0)request.values["founders"]=-1;
        request.values["futureChange"]=m_change->isChecked()?1:0;
        for(auto edit:{m_gross,m_cost}) {
            bool ok=false;const double value=edit->text().trimmed().toDouble(&ok);
            if(!ok || !std::isfinite(value)){Notice(edit==m_gross?QStringLiteral("请填写有效的预计年销售额（元）。"):QStringLiteral("请填写有效的预计年成本费用（元）。"));edit->setFocus();return;}
            request.values[edit==m_gross?"gross":"cost"]=value;
        }
        m_controller->SetAuthorization(authorization?authorization():nullptr);
        m_status->setText(QStringLiteral("正在评估…"));
        if(!m_controller->Start(request))Notice(QStringLiteral("智能算税权限未开通或已失效。"));
    }
    void Clear()
    {
        m_controller->Invalidate();StopAnimation();m_html.clear();m_copy->setEnabled(false);m_save->setEnabled(false);
        m_browser->setPlainText(QStringLiteral("尚未评估。填写条件后，点击“开始评估”查看完整分析。"));m_status->clear();
        if(resultChanged)resultChanged();
    }

protected:
    void hideEvent(QHideEvent* event) override {SetActive(false);QWidget::hideEvent(event);}

private:
    QComboBox *m_industry=nullptr,*m_founders=nullptr;
    QLineEdit *m_gross=nullptr,*m_cost=nullptr,*m_search=nullptr;
    QCheckBox* m_change=nullptr;
    QPushButton *m_calculate=nullptr,*m_copy=nullptr,*m_save=nullptr;
    QLabel* m_status=nullptr;
    BusinessEntityResultBrowser* m_browser=nullptr;
    CalculatorController* m_controller=nullptr;
    QGraphicsOpacityEffect* m_effect=nullptr;
    QPropertyAnimation* m_animation=nullptr;
    QString m_html;bool m_active=false;
    QPointer<QWidget> m_host;
    QString m_hostStyle;QSize m_hostMinimum;QMargins m_hostMargins;int m_hostSpacing=0;
    QList<int> m_hostStretches;
    QList<QPair<QPointer<QWidget>,bool>> m_hostControls;
    void AddField(QHBoxLayout* row,const QString& text,QWidget* input,int stretch)
    {
        auto group=new QHBoxLayout;group->setSpacing(6);
        auto label=new QLabel(text,this);label->setBuddy(input);input->setAccessibleName(text);group->addWidget(label);group->addWidget(input,1);row->addLayout(group,stretch);
    }
    void StopAnimation(){if(m_animation)m_animation->stop();if(m_effect)m_effect->setOpacity(1);}
    void Invalidate(){Clear();m_status->setText(QStringLiteral("参数已更新，请重新评估。"));}
    void Notice(const QString& text){m_status->setText(text);m_browser->setPlainText(text);}
    void Find()
    {
        if(m_search->text().isEmpty()||m_html.isEmpty())return;
        if(!m_browser->find(m_search->text())) {
            auto cursor=m_browser->textCursor();cursor.movePosition(QTextCursor::Start);m_browser->setTextCursor(cursor);
            if(!m_browser->find(m_search->text()))m_status->setText(QStringLiteral("未找到“%1”。").arg(m_search->text()));
        }
    }
};

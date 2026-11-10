#pragma once
#include <QtWidgets>

// Mail draft only. SMTP identity and credentials belong to the server.
class PayslipMailEditor : public QWidget {
public:
    QLineEdit *company, *displayName, *subject;
    QDateEdit* month;
    QPlainTextEdit* body;

    static QString DefaultSubject() {
        return QStringLiteral("（公司名称）（工资所属月份）工资条 — （姓名）");
    }
    static QString DefaultBody() {
        return QStringLiteral("尊敬的（姓名）：\n    您好！\n    附件为您（工资所属月份）的工资条，请及时查收。为保障个人隐私及公司信息安全，请妥善保管相关内容，切勿向任何第三方透露工资条具体数据及敏感信息，并遵守公司保密制度。\n    若对工资明细存在疑问或需进一步咨询，请联系本公司人事或财务。\n    祝您工作顺利！\n    （公司名称）人力资源部");
    }
    static QString Normalize(QString value) {
        return value.replace("\r\n", "\n").replace('\r', '\n');
    }
    static int Count(const QString& value) { return Normalize(value).toUcs4().size(); }
    static QString DisplayError(const QString& value) {
        const QString clean=value.trimmed();
        for (QChar c:value) if(c.category()==QChar::Other_Control||c.category()==QChar::Separator_Line||c.category()==QChar::Separator_Paragraph)
            return QStringLiteral("发件显示名称不能包含换行或控制字符。");
        if(clean.isEmpty()) return QStringLiteral("请填写发件显示名称。");
        if(Count(clean)>40) return QStringLiteral("发件显示名称超过40字，请缩短。");
        return {};
    }
    static QString Expand(const QString& source, const QMap<QString,QString>& values,
                          int limit, const QString& label, QString* error, bool singleLine=false) {
        const QString input=Normalize(source);
        if(input.trimmed().isEmpty()) { *error=label+QStringLiteral("不能为空。"); return input; }
        if(Count(input)>limit) { *error=label+QStringLiteral("模板超出%1字。").arg(Count(input)-limit); return input; }
        if(singleLine && input.contains('\n')) {
            *error=QStringLiteral("邮件标题不能换行。"); return input;
        }
        if(Controls(input,singleLine)){*error=label+QStringLiteral("不能包含控制字符。");return input;}
        // Parse the original template once: replacement values are never reparsed.
        const QRegularExpression token(QStringLiteral("\\{([^{}]*)\\}|（([\\p{L}\\p{N}_]+)）|\\(([\\p{L}\\p{N}_]+)\\)"));
        auto matches=token.globalMatch(input); int pos=0; QString out;
        while(matches.hasNext()) {
            const auto match=matches.next(); out+=input.mid(pos,match.capturedStart()-pos);
            const QString key=!match.captured(1).isNull()?match.captured(1):!match.captured(2).isNull()?match.captured(2):match.captured(3);
            if(!values.contains(key)) { *error=QStringLiteral("未知变量：%1。").arg(key); return input; }
            out+=values.value(key); pos=match.capturedEnd();
        }
        const QString tail=input.mid(pos); out+=tail;
        QString syntax=input; syntax.remove(token);
        if(syntax.contains('{')||syntax.contains('}')||QRegularExpression(QStringLiteral("[（(](?:姓名|工资所属月份|公司名称)")).match(syntax).hasMatch()) { *error=QStringLiteral("变量括号不完整，请使用插入变量。"); return input; }
        if(singleLine&&(out.contains('\n')||out.contains('\r')))
            *error=QStringLiteral("邮件标题替换后不能包含换行。");
        else if(Controls(out,singleLine)) *error=label+QStringLiteral("替换后不能包含控制字符。");
        else if(Count(out)>limit) *error=label+QStringLiteral("替换后超出%1字。").arg(Count(out)-limit);
        return Normalize(out);
    }

    explicit PayslipMailEditor(QWidget* parent=nullptr):QWidget(parent) {
        setObjectName("payslipMailEditor");
        auto* root=new QVBoxLayout(this); root->setContentsMargins(0,0,0,0);
        auto* identity=new QFormLayout;
        displayName=new QLineEdit(this); displayName->setObjectName("payslipDisplayName");
        displayName->setPlaceholderText(QStringLiteral("由您填写，例如：示例公司人事部（最多40字）"));
        identity->addRow(QStringLiteral("发件显示名称"),displayName);
        company=new QLineEdit(this); company->setObjectName("payslipCompany"); company->setMaxLength(120);
        identity->addRow(QStringLiteral("公司名称"),company); root->addLayout(identity);
        heading=new QGridLayout; root->addLayout(heading);
        monthLabel=new QLabel(QStringLiteral("工资所属月份"),this);
        month=new QDateEdit(QDate::currentDate().addMonths(-1),this); month->setObjectName("payslipMonth");
        month->setDisplayFormat("yyyy年MM月");month->setCalendarPopup(true);
        month->setMinimumWidth(qMax(130,month->minimumSizeHint().width()));
        month->setMaximumWidth(qMax(180,month->minimumWidth()));
        subjectLabel=new QLabel(QStringLiteral("邮件标题（最多50字）"),this);
        subject=new QLineEdit(DefaultSubject(),this);subject->setObjectName("payslipSubject");
        subjectCount=new QLabel(this);subjectCount->setObjectName("payslipSubjectCount");
        subjectReset=new QPushButton(QStringLiteral("恢复标题"),this);subjectReset->setObjectName("payslipResetSubject");
        subjectReset->setToolTip(QStringLiteral("将邮件标题恢复为默认模板"));
        auto* subjectHelp=new QPushButton(QStringLiteral("标题说明"),this);subjectHelp->setObjectName("payslipSubjectHelp");
        auto* subjectTools=new QHBoxLayout; subjectTools->setContentsMargins(0,0,0,0);
        subjectTools->addWidget(subjectCount); subjectTools->addWidget(subjectHelp);subjectTools->addWidget(subjectReset);
        subjectActions=new QWidget(this);subjectActions->setLayout(subjectTools);
        auto* bodyTools=new QHBoxLayout;
        bodyTools->addWidget(new QLabel(QStringLiteral("邮件内容（最多500字）"),this));
        bodyCount=new QLabel(this);bodyCount->setObjectName("payslipBodyCount");bodyTools->addWidget(bodyCount);bodyTools->addStretch();
        bodyReset=new QPushButton(QStringLiteral("恢复正文"),this);bodyReset->setObjectName("payslipResetBody");
        bodyReset->setToolTip(QStringLiteral("将邮件正文恢复为默认模板"));bodyTools->addWidget(bodyReset);root->addLayout(bodyTools);
        auto* variables=new QHBoxLayout;
        auto* note=new QLabel(QStringLiteral("逐人替换变量："),this);variables->addWidget(note);
        const QStringList keys{QStringLiteral("姓名"),QStringLiteral("工资所属月份"),QStringLiteral("公司名称")};
        for(int i=0;i<keys.size();++i) {
            const QString value=QStringLiteral("（%1）").arg(keys[i]);auto* b=new QPushButton(value,this);
            b->setObjectName(QString("payslipInsertVariable%1").arg(i));b->setToolTip(QStringLiteral("插入到最近编辑的标题或正文光标处"));variables->addWidget(b);
            connect(b,&QPushButton::clicked,this,[this,value]{if(editingSubject){subject->insert(value);subject->setFocus();}else{body->insertPlainText(value);body->setFocus();}});
        }
        variables->addStretch();root->addLayout(variables);
        body=new QPlainTextEdit(DefaultBody(),this);body->setObjectName("payslipBody");
        body->setMinimumHeight(fontMetrics().lineSpacing()*6+16);root->addWidget(body,1);
        validation=new QLabel(this);validation->setObjectName("payslipMailValidation");validation->setWordWrap(true);validation->setTextFormat(Qt::PlainText);root->addWidget(validation);
        subject->installEventFilter(this);body->installEventFilter(this);
        connect(subject,&QLineEdit::textChanged,this,[this]{UpdateCounts();});
        connect(body,&QPlainTextEdit::textChanged,this,[this]{UpdateCounts();});
        connect(displayName,&QLineEdit::textChanged,this,[this]{UpdateCounts();});
        connect(subjectReset,&QPushButton::clicked,this,[this]{Restore(true);});
        connect(bodyReset,&QPushButton::clicked,this,[this]{Restore(false);});
        connect(subjectHelp,&QPushButton::clicked,this,[this]{
            QMessageBox::information(this,QStringLiteral("邮件变量与字数"),QStringLiteral("姓名、工资所属月份、公司名称会逐人替换。支持全角括号、半角括号和花括号。模板与替换后的标题最多50字、正文最多500字，空格、标点和换行均计数；超限会保留内容供您修改。"));
        });
        Arrange();UpdateCounts();
    }
    void Reset() {
        company->clear();displayName->clear();month->setDate(QDate::currentDate().addMonths(-1));
        subject->setText(DefaultSubject());body->setPlainText(DefaultBody());
    }
    void SetIssues(const QStringList& issues) {
        validation->setText(issues.isEmpty()?QStringLiteral("可逐人预览邮件和附件，发送前会检查全部所选员工。"):issues.mid(0,4).join('\n'));
        validation->setProperty("mailInvalid",!issues.isEmpty());
    }
protected:
    void resizeEvent(QResizeEvent* e) override { QWidget::resizeEvent(e);Arrange(); }
    bool eventFilter(QObject* watched,QEvent* event) override {
        if(event->type()==QEvent::FocusIn) editingSubject=watched==subject;
        return QWidget::eventFilter(watched,event);
    }
private:
    static bool Controls(const QString& value,bool singleLine){
        for(QChar c:value){
            if(singleLine&&(c.category()==QChar::Other_Control||c.category()==QChar::Separator_Line||c.category()==QChar::Separator_Paragraph))return true;
            if(!singleLine&&((c.unicode()<32&&c!='\n'&&c!='\r'&&c!='\t')||c.unicode()==127))return true;
        }
        return false;
    }
    QGridLayout* heading;QLabel *monthLabel,*subjectLabel,*subjectCount,*bodyCount,*validation;
    QWidget* subjectActions;QPushButton *subjectReset,*bodyReset;bool editingSubject=false;int arrangement=-1;
    void Arrange() {
        const int spacing=heading->horizontalSpacing()<0?6:heading->horizontalSpacing();
        const int wideMinimum=monthLabel->sizeHint().width()+qMax(month->minimumWidth(),month->sizeHint().width())
            +subjectLabel->sizeHint().width()+200+subjectActions->minimumSizeHint().width()+4*spacing;
        const int narrow=width()<wideMinimum;if(narrow==arrangement)return;arrangement=narrow;
        for(auto* w:QList<QWidget*>{monthLabel,month,subjectLabel,subject,subjectActions})heading->removeWidget(w);
        heading->addWidget(monthLabel,0,0);heading->addWidget(month,0,1);
        if(narrow){heading->addWidget(subjectLabel,1,0);heading->addWidget(subject,1,1);heading->addWidget(subjectActions,2,0,1,2);}
        else {heading->addWidget(subjectLabel,0,2);heading->addWidget(subject,0,3);heading->addWidget(subjectActions,0,4);}
        heading->setColumnStretch(1,narrow?1:0);heading->setColumnStretch(3,narrow?0:1);
    }
    void UpdateCounts() {
        const auto count=[this](QLabel* label,const QString& value,int maximum){
            const int n=Count(value);label->setText(QStringLiteral("模板%1/%2字%3").arg(n).arg(maximum).arg(n>maximum?QStringLiteral("（超限）"):QString()));
            auto palette=label->palette();palette.setColor(QPalette::WindowText,n>maximum?QColor("#B42318"):this->palette().color(QPalette::WindowText));label->setPalette(palette);
        };
        count(subjectCount,subject->text(),50);count(bodyCount,body->toPlainText(),500);
        Arrange();
    }
    void Restore(bool title) {
        const auto before=title?subject->text():body->toPlainText();const auto standard=title?DefaultSubject():DefaultBody();
        if(before==standard)return;
        QPointer<PayslipMailEditor> self(this);
        QMessageBox box(QMessageBox::Question,QStringLiteral("恢复默认模板"),title?QStringLiteral("是否覆盖当前邮件标题？正文及其他设置保持。 "):QStringLiteral("是否覆盖当前邮件正文？标题及其他设置保持。"),QMessageBox::Yes|QMessageBox::No,this);
        box.setObjectName("payslipRestorePrompt");box.setButtonText(QMessageBox::Yes,QStringLiteral("恢复默认"));box.setButtonText(QMessageBox::No,QStringLiteral("保留当前"));box.setDefaultButton(QMessageBox::No);
        if(box.exec()!=QMessageBox::Yes||!self||!isEnabled())return;
        // A different draft may have arrived while the confirmation was open.
        if((title?subject->text():body->toPlainText())!=before)return;
        if(title)subject->setText(standard);else body->setPlainText(standard);
    }
};

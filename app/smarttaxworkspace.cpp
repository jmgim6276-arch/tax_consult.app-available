#include <QScopedValueRollback>
#include "footerreading.h"
#include "dialogs/originalhelp.h"
#include "smarttaxworkspace.h"
#include "dialogs/businesscontractdialog.h"
#include "fieldicons.h"
#include "sourcehover.h"
#include "affiliationpanel.h"
#include "loaninterestpanel.h"
#include "businessentitypanel.h"
#include "taxcostpanel.h"
#include "companyclosureui.h"
#include "internetlaborpanel.h"
#include "bonusplanningpanel.h"
#include "capitalassessmentpanel.h"
#include "invoiceupliftpanel.h"
#include "severancepanel.h"
#include "intermediarypanel.h"
#include "propertysalepanel.h"
#include "retirementpensionpanel.h"
#include "taxburdenpanel.h"
#include "propertyrentalpanel.h"
#include "propertyrentalreport.h"
#include "vehiclerentalpanel.h"
#include "dialogs/taxparameterdialog.h"
#include "dialogs/scenariohelpdialog.h"
#include "dialogs/closurebalanceimportdialog.h"
#include "dialogs/contracttemplatedialog.h"
#include "dialogs/socialcontributiondialog.h"
#include "computedfieldstyle.h"
#include "salarymeasurementpanel.h"
#include "individualtaxpanel.h"
#include "invoicetaxpanel.h"
#include "dialogs/deductionitemsdialog.h"
#include <QToolButton>
#include "modulecatalog.h"
#include "smarttaxtabulario.h"
#include "batchplanningtable.h"
#include "batchplanningworkbook.h"
#include "monthlypayrollpanel.h"
#include "procurementpanel.h"
#include "personalinvoicepanel.h"
#include "vehicletradepanel.h"
#include "capitalreductionpanel.h"
#include <QFileInfo>
#include <QDateEdit>

#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QCheckBox>
#include <QTabBar>
#include <QDateTime>
#include <QDir>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTextDocumentFragment>
#include <QTextOption>
#include <QThread>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QTemporaryDir>
#include <QDesktopServices>
#include <QUrl>
#include <QUuid>
#include <QScrollArea>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSettings>
#include <QCoreApplication>
#include <QSplitter>
#include <QStyleOptionButton>
#include <QMessageBox>
#include <QDialog>
#include <QMenu>
#include <QRadioButton>
#include <QSet>
#include <QImage>
#include <QInputDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRegularExpression>
#include <QGridLayout>
#include <QPainter>
#include <QPixmap>
#include <QSvgRenderer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QDrag>
#include <QMimeData>
#include <QToolTip>
#include <QCursor>
#include <QWheelEvent>
#include <QFocusEvent>
#include <QResizeEvent>
#include <QHideEvent>
#include <QShowEvent>
#include <QStyle>
#include <QStyleOptionFrame>
#include <functional>
#include <QInputMethodEvent>
#include <QTimer>
#include <QVariantAnimation>
#include <cmath>
#include <functional>

class SmartTaxCalculationThread : public QThread
{
public:
    explicit SmartTaxCalculationThread(const SmartTaxRequest& input, QObject* parent)
        : QThread(parent), request(input) {}
    SmartTaxResult result;
protected:
    void run() override { result=SmartTaxEngine::Calculate(request); }
private:
    const SmartTaxRequest request;
};

class SmartTaxRecordImportThread : public QThread
{
public:
    SmartTaxRecordImportThread(QString file,SmartTaxScenario type,QObject* parent):QThread(parent),path(file),scenario(type){}
    QList<QMap<QString,double>> records;QStringList names;QString error;bool ok=false;
protected:
    void run() override {ok=SmartTaxTabularIo::Read(path,scenario,records,names,error);}
private:
    const QString path;const SmartTaxScenario scenario;
};

namespace {
struct TaxCategory
{
    const char* id;
    const char* title;
    const char* scenarios;
};

// Presentation grouping only: each engine scenario belongs to exactly one card.
const TaxCategory categories[] = {
    {"salary", "工资个税规划", "annual-planning|batch-planning|salary|bonus-planning|salary-raise|boss-income|multi-source-income|people-planning|income-forms|severance|monthly-payroll|bonus|salary-bonus|allocation"},
    {"retirement", "退休年龄/养老金", "retirement-age|pension"},
    {"personal-invoice", "个人代开发票算税", "labor|labor-payments|labor-settlement|labor-net|personal-business|personal-business-net"},
    {"internet-labor", "劳务报酬算税（互联网）", "internet-labor"},
    {"individual", "个体户算税", "individual-fixed|individual-profit|individual-levy|individual-books|business-income"},
    {"business-comparison", "个体/公司缴税对比", "individual-company"},
    {"equity-structure", "合伙创业股权评估", "equity-structure"},
    {"equity-income", "股权分红转让算税", "equity-income|dividend"},
    {"business-entity", "开公司类型选择", "business-entity"},
    {"capital", "出资方式评估", "capital-assessment"},
    {"reduction", "企业减资算税", "capital-reduction"},
    {"closure", "企业注销算税", "company-closure"},
    {"intermediary", "居间费算税", "intermediary"},
    {"invoice-uplift", "开票加点测算", "invoice-uplift"},
    {"tax-burden", "税负率控制测算", "vat-sales|vat-credit"},
    {"tax-cost", "税负率倒算成本", "vat-cost|income-cost"},
    {"invoice-tax", "开票缴税测算", "invoice-general|invoice-small|corporate-income"},
    {"procurement", "采购比价", "procurement"},
    {"loan", "借款利息算税", "loan-personal|loan-corporate"},
    {"construction", "建筑业挂靠算税", "affiliation"},
    {"property-sale", "个人卖房算税", "property-sale"},
    {"property-rental", "房屋出租算税", "property-rental"},
    {"vehicle-rental", "租车租金算税", "vehicle-rental"},
    {"vehicle-trade", "买车/卖车算税", "vehicle-purchase|vehicle-sale"}
};
const int categoryCount = sizeof(categories) / sizeof(categories[0]);
const QStringList groupNames = {QStringLiteral("个人与薪酬"), QStringLiteral("经营与主体"),
    QStringLiteral("股权与退出"), QStringLiteral("发票与税负"), QStringLiteral("房产与车辆")};
const QList<QList<int>> groupCategories = {{0,1,2,3}, {4,5,8,12}, {6,7,9,10,11},
    {13,14,15,16,17,18,19}, {20,21,22,23}};

QStringList CategoryScenarios(int index)
{
    return QString::fromLatin1(categories[index].scenarios).split('|');
}

QJsonObject Presentation(const QString& id)
{
    static const QJsonObject plans=[](){
        QFile file(":/smart-tax/presentation.json");
        if(!file.open(QIODevice::ReadOnly)) return QJsonObject();
        return QJsonDocument::fromJson(file.readAll()).object();
    }();
    return plans.value(id).toObject();
}

QSvgRenderer& CategoryIcons()
{
    static QSvgRenderer icons(QStringLiteral(":/smart-tax/category-icons.svg"));
    return icons;
}

class CategoryButton : public QPushButton
{
public:
    CategoryButton(const TaxCategory& category, int count, QWidget* parent)
        : QPushButton(QString::fromUtf8(category.title), parent),
          m_iconId(QString::fromLatin1(category.id))
    {
        setProperty("iconAvailable", CategoryIcons().elementExists(m_iconId));
        // The immutable 200x76 artwork canvas is scaled uniformly by R.
        setFixedSize(200,76);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAccessibleName(text() + QStringLiteral("，%1 个测算项目").arg(count));
        m_favorite = new QToolButton(this);
        m_favorite->setObjectName("smartTaxFavorite");
        m_favorite->setText(QStringLiteral("收藏"));
        m_favorite->setCheckable(true);
        m_favorite->setCursor(Qt::PointingHandCursor);
        m_favorite->setFixedSize(54, 28);
        m_favorite->setAccessibleName(text() + QStringLiteral("，收藏"));
        m_favorite->hide();
    }
    QToolButton* favoriteButton() const { return m_favorite; }
    void SetDisplayScale(qreal factor) {
        m_scale=factor;setFixedSize(qRound(200*factor),qRound(76*factor));
        m_favorite->setFixedSize(qRound(54*factor),qRound(28*factor));
        m_favorite->move(width()-qRound(64*factor),height()-qRound(37*factor));update();
    }
protected:
    void resizeEvent(QResizeEvent* event) override
    {
        QPushButton::resizeEvent(event);
        m_favorite->move(width()-qRound(64*m_scale), height()-qRound(37*m_scale));
    }
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.scale(m_scale,m_scale);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::TextAntialiasing);
        const bool active = underMouse() || isDown();
        const QColor border(m_keyboardFocus || active ? "#1768B3" : "#C7D9EE");
        const QColor background(isDown() ? "#DDEBFA" : underMouse() ? "#F2F7FD" : "#FFFFFF");
        painter.setPen(QPen(border, m_keyboardFocus ? 2 : 1));
        painter.setBrush(background);
        painter.drawRoundedRect(QRectF(1, 1, 198, 74), 8, 8);

        QFont titleFont = font();
        titleFont.setPixelSize(16);
        titleFont.setWeight(QFont::DemiBold);
        painter.setFont(titleFont);
        painter.setPen(QColor("#202733"));
        QString title = text();
        title.replace(QChar(0xff08), QStringLiteral("\n（"));
        painter.drawText(QRect(12, 4, 138, 68), Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap, title);
        CategoryIcons().render(&painter, m_iconId, QRectF(154, 20, 36, 36));
    }
    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key()==Qt::Key_Return || event->key()==Qt::Key_Enter) { click(); event->accept(); }
        else QPushButton::keyPressEvent(event);
    }
    void focusInEvent(QFocusEvent* event) override
    {
        m_keyboardFocus=event->reason()==Qt::TabFocusReason || event->reason()==Qt::BacktabFocusReason;
        QPushButton::focusInEvent(event);
        update();
    }
    void focusOutEvent(QFocusEvent* event) override
    {
        m_keyboardFocus=false;
        QPushButton::focusOutEvent(event);
        update();
    }
private:
    const QString m_iconId;
    bool m_keyboardFocus = false;
    qreal m_scale = 1;
    QToolButton* m_favorite = nullptr;
};

class HintLineEdit : public QLineEdit
{
public:
    HintLineEdit(const QString& hint, QWidget* parent) : QLineEdit(parent), m_composing(false)
    {
        setAccessibleDescription(hint);
    }
protected:
    void paintEvent(QPaintEvent* event) override
    {
        QLineEdit::paintEvent(event);
        if(!text().isEmpty() || m_composing) return;
        // Qt 5.9 halves native placeholder opacity and has no PlaceholderText palette role.
        QStyleOptionFrame option; initStyleOption(&option);
        QRect area=style()->subElementRect(QStyle::SE_LineEditContents,&option,this).adjusted(2,0,-2,0);
        QPainter painter(this); painter.setFont(font()); painter.setPen(QColor("#596572"));
        painter.drawText(area,Qt::AlignLeft|Qt::AlignVCenter,
            fontMetrics().elidedText(accessibleDescription(),Qt::ElideRight,area.width()));
    }
    void inputMethodEvent(QInputMethodEvent* event) override
    {
        m_composing=!event->preeditString().isEmpty();
        QLineEdit::inputMethodEvent(event); update();
    }
private:
    bool m_composing;
};

class PeopleRecordTable : public QTableWidget
{
public:
    explicit PeopleRecordTable(QWidget* parent):QTableWidget(0,11,parent) {}
    void SetSummary(const QStringList& summary) {m_summary=summary;viewport()->update();}
    void SetAddPerson(std::function<void()> addPerson) {m_addPerson=addPerson;}
protected:
    void paintEvent(QPaintEvent* event) override
    {
        QTableWidget::paintEvent(event);
        QPainter painter(viewport());
        const int height=verticalHeader()->defaultSectionSize();
        const int first=rowCount()?visualRect(model()->index(rowCount()-1,10)).bottom()+1:0;
        for(int row=rowCount();row<=5;++row) {
            const int top=first+(row-rowCount())*height;
            if(top>=viewport()->height())break;
            for(int visual=0;visual<horizontalHeader()->count();++visual) {
                const int column=horizontalHeader()->logicalIndex(visual);
                if(horizontalHeader()->isSectionHidden(column))continue;
                const QRect cell(horizontalHeader()->sectionViewportPosition(column),top,
                    horizontalHeader()->sectionSize(column),height);
                painter.fillRect(cell,row==5?QColor("#DDEBFA"):
                    column>=4 && column<=9?QColor("#EDF5FE"):QColor("#FFFFFF"));
                painter.setPen(QColor("#C8DCF2"));
                painter.drawRect(cell.adjusted(0,0,-1,-1));
                QString value;
                if(column==10)value=row==5?QStringLiteral("汇总"):QString::number(row+1);
                else if(row==5) {
                    if(column<3) {
                        double total=0;
                        for(int source=0;source<rowCount();++source)
                            if(QTableWidgetItem* item=this->item(source,column))total+=item->text().toDouble();
                        value=QString::number(total,'f',property("peopleUnitDecimals").toInt());
                    } else if(m_summary.size()==10)value=m_summary.value(column);
                }
                if(!value.isEmpty()) {
                    QFont display=font();display.setBold(row==5);
                    while(QFontMetrics(display).width(value)>cell.width()-8 && display.pixelSize()>10)
                        display.setPixelSize(display.pixelSize()-1);
                    painter.setFont(display);
                    painter.setPen(QColor("#164B82"));
                    painter.drawText(cell.adjusted(4,0,-4,0),
                        column<3?Qt::AlignRight|Qt::AlignVCenter:Qt::AlignCenter,value);
                }
            }
        }
    }
    void mouseDoubleClickEvent(QMouseEvent* event) override
    {
        if(!indexAt(event->pos()).isValid() && event->pos().y()<5*verticalHeader()->defaultSectionSize() && m_addPerson) {
            m_addPerson();
            if(rowCount()>0) {setCurrentCell(rowCount()-1,0);editItem(item(rowCount()-1,0));}
            return;
        }
        QTableWidget::mouseDoubleClickEvent(event);
    }
private:
    QStringList m_summary;
    std::function<void()> m_addPerson;
};

class ResultBrowser : public QTextBrowser
{
public:
    explicit ResultBrowser(QWidget* parent):QTextBrowser(parent) {
        document()->setDocumentMargin(0);
        m_revealTimer.setInterval(24);
        connect(&m_revealTimer,&QTimer::timeout,this,[this]() {
            m_revealProgress=qMin(100,m_revealProgress+3);
            setProperty("revealProgress",m_revealProgress);
            viewport()->update();
            if(m_revealProgress==100) FinishReveal();
        });
    }
    void SetNotice(const QString& notice,const QColor& color=QColor("#315A80")) {
        m_notice=notice; m_noticeColor=color;
        setAccessibleDescription(notice);
        viewport()->update();
    }
    void StartReveal() {
        FinishReveal();
        if(qEnvironmentVariableIntValue("SYY_REDUCE_MOTION") || !isVisible()) return;
        m_revealProgress=0;
        setProperty("revealProgress",0);
        m_revealTimer.start();
        viewport()->update();
    }
    void FinishReveal() {
        m_revealTimer.stop();
        m_revealProgress=100;
        setProperty("revealProgress",100);
        viewport()->update();
    }
protected:
    void paintEvent(QPaintEvent* event) override {
        QTextBrowser::paintEvent(event);
        if(m_revealTimer.isActive()) {
            QPainter painter(viewport());
            const int top=viewport()->height()*m_revealProgress/100;
            painter.fillRect(QRect(0,top,viewport()->width(),viewport()->height()-top),QColor("#103D6B"));
        }
        if(m_notice.isEmpty()) return;
        QPainter painter(viewport());
        const QRect box(0,0,viewport()->width(),64);
        painter.fillRect(box,QColor("#F7FBFF"));
        painter.setPen(QColor("#C7D9EE"));
        painter.drawRect(box.adjusted(0,0,-1,-1));
        painter.setPen(m_noticeColor);
        painter.drawText(box.adjusted(18,8,-18,-8),Qt::AlignVCenter|Qt::TextWordWrap,m_notice);
    }
    QVariant loadResource(int type,const QUrl& url) override {
        const QString data=url.toString();
        if(type==QTextDocument::ImageResource && data.startsWith("data:image/")){
            const int comma=data.indexOf(',');if(comma>0)return QImage::fromData(QByteArray::fromBase64(data.mid(comma+1).toLatin1()));
        }
        return QTextBrowser::loadResource(type,url);
    }
    void wheelEvent(QWheelEvent* event) override { FinishReveal(); QTextBrowser::wheelEvent(event); }
    void keyPressEvent(QKeyEvent* event) override { FinishReveal(); QTextBrowser::keyPressEvent(event); }
    void mousePressEvent(QMouseEvent* event) override { FinishReveal(); QTextBrowser::mousePressEvent(event); }
private:
    QString m_notice;
    QColor m_noticeColor;
    QTimer m_revealTimer;
    int m_revealProgress=100;
};
const char* EquityIcon(int kind)
{
    static const char* icons[]={":/smart-tax/equity-natural",":/smart-tax/equity-limited",
        ":/smart-tax/equity-sole",":/smart-tax/equity-partnership"};
    return icons[qBound(0,kind,3)];
}
class EquityKindCard : public QPushButton
{
public:
    explicit EquityKindCard(int kind,QWidget* parent):QPushButton(parent),m_kind(kind) {
        setObjectName("smartTaxEquityKind");setAccessibleName(QStringLiteral("拖动添加%1股东")
            .arg(QStringList{QStringLiteral("自然人"),QStringLiteral("有限公司"),
                QStringLiteral("个人独资"),QStringLiteral("合伙企业")}.at(kind)));
        setToolTip(QStringLiteral("拖到下方股东席位；单击则添加到下一空位"));
        setFixedSize(104,136);
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        const int cardHeight=height()-10;
        const int cardWidth=qMin(width()-16,qMax(42,cardHeight*65/105));
        p.setPen(QPen(QColor("#9ABFE5"),1));p.setBrush(QColor("#F7FBFF"));
        for(int offset=0;offset<4;++offset)p.drawRoundedRect(QRect(8-offset*2,5+offset*2,cardWidth,cardHeight),3,3);
        p.setPen(Qt::NoPen);p.setBrush(Qt::NoBrush);
        const QPixmap pix(EquityIcon(m_kind));
        p.drawPixmap(QRect(12,7,cardWidth-4,cardHeight-4),pix,pix.rect());
    }
    void mousePressEvent(QMouseEvent* event) override {
        m_press=event->pos();QPushButton::mousePressEvent(event);
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        if(!(event->buttons()&Qt::LeftButton) || (event->pos()-m_press).manhattanLength()<QApplication::startDragDistance()) {
            QPushButton::mouseMoveEvent(event);return;
        }
        QDrag* drag=new QDrag(this);QMimeData* data=new QMimeData;
        data->setData("application/x-smart-tax-equity-kind",QByteArray::number(m_kind));
        drag->setMimeData(data);drag->setPixmap(QPixmap(EquityIcon(m_kind)));
        drag->setHotSpot(QPoint(32,52));drag->exec(Qt::CopyAction);
        setDown(false);
    }
private:
    int m_kind;
    QPoint m_press;
};
class EquitySlotButton : public QPushButton
{
public:
    explicit EquitySlotButton(int index,QWidget* parent):QPushButton(parent),m_index(index) {
        setObjectName("smartTaxEquitySlot");setAcceptDrops(true);setMinimumWidth(0);
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        setAccessibleName(QStringLiteral("第 %1 位股东席位").arg(index+1));
    }
    void SetOwner(int kind,const QString& share,bool occupied,bool selected) {
        m_kind=kind;m_share=share;m_occupied=occupied;m_selected=selected;update();
    }
    std::function<bool(int,int)> onKindDropped;
    std::function<bool(int,int)> onSlotDropped;
    std::function<void(int)> onEditRequested;
    std::function<void(int)> onDraggedOutside;
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(),m_occupied?QColor("#F7FAFD"):QColor("#FFFFFF"));
        p.setPen(QPen(m_selected?QColor("#5E7990"):QColor("#C5D1DC"),m_selected?2:1));
        p.drawRect(rect().adjusted(0,0,-1,-1));
        p.setPen(QColor("#6884A0"));
        p.drawText(QRect(5,4,width()-10,24),Qt::AlignLeft|Qt::AlignVCenter,QString::number(m_index+1));
        if(!m_occupied)return;
        const QPixmap pix(EquityIcon(m_kind));
        const int iconWidth=qMin(65,width()-10),iconHeight=qMin(105,height()-58);
        p.drawPixmap(QRect((width()-iconWidth)/2,34,iconWidth,iconHeight),pix,pix.rect());
        p.setPen(QColor("#164B82"));
        p.drawText(QRect(3,height()-32,width()-6,28),Qt::AlignHCenter|Qt::AlignVCenter,
            m_share.isEmpty()?QStringLiteral("双击设置比例"):m_share+QStringLiteral("%"));
    }
    void dragEnterEvent(QDragEnterEvent* event) override {
        if(event->mimeData()->hasFormat("application/x-smart-tax-equity-kind") ||
            event->mimeData()->hasFormat("application/x-smart-tax-equity-slot"))event->acceptProposedAction();
    }
    void dropEvent(QDropEvent* event) override {
        if(event->mimeData()->hasFormat("application/x-smart-tax-equity-slot")) {
            bool ok=false;const int source=event->mimeData()->data("application/x-smart-tax-equity-slot").toInt(&ok);
            if(ok && source>=0 && source<10 && onSlotDropped && onSlotDropped(source,m_index))
                event->acceptProposedAction();
            return;
        }
        if(!event->mimeData()->hasFormat("application/x-smart-tax-equity-kind"))return;
        bool ok=false;const int kind=event->mimeData()->data("application/x-smart-tax-equity-kind").toInt(&ok);
        if(ok && kind>=0 && kind<4 && onKindDropped && onKindDropped(m_index,kind))
            event->acceptProposedAction();
    }
    void mouseDoubleClickEvent(QMouseEvent* event) override {
        if(event->button()==Qt::LeftButton && onEditRequested)onEditRequested(m_index);
        QPushButton::mouseDoubleClickEvent(event);
    }
    void mousePressEvent(QMouseEvent* event) override {
        m_press=event->pos();QPushButton::mousePressEvent(event);
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        if(!m_occupied || !(event->buttons()&Qt::LeftButton) ||
            (event->pos()-m_press).manhattanLength()<QApplication::startDragDistance()) {
            QPushButton::mouseMoveEvent(event);return;
        }
        QDrag drag(this);QMimeData* data=new QMimeData;
        data->setData("application/x-smart-tax-equity-slot",QByteArray::number(m_index));
        drag.setMimeData(data);drag.setPixmap(QPixmap(EquityIcon(m_kind)));
        drag.setHotSpot(QPoint(32,52));
        const Qt::DropAction result=drag.exec(Qt::MoveAction);
        setDown(false);
        QWidget* board=parentWidget();
        if(result==Qt::IgnoreAction && board &&
            !board->rect().contains(board->mapFromGlobal(QCursor::pos())) && onDraggedOutside)
            onDraggedOutside(m_index);
    }
private:
    int m_index;
    QPoint m_press;
    int m_kind=0;
    QString m_share;
    bool m_occupied=false;
    bool m_selected=false;
};
class EquityTargetButton : public QPushButton
{
public:
    explicit EquityTargetButton(QWidget* parent):QPushButton(parent) {
        setObjectName("smartTaxEquityTargetChoice");
        setFixedSize(396,52);
        setCursor(Qt::PointingHandCursor);
        setToolTip(QStringLiteral("双击在有限公司与合伙企业之间切换；键盘按空格或回车也可切换"));
        SetPartnership(false);
    }
    void SetPartnership(bool partnership) {
        m_partnership=partnership;
        setText(partnership?QStringLiteral("合伙企业"):QStringLiteral("有限公司"));
        setAccessibleDescription(partnership?QStringLiteral("双击切换为有限公司"):
            QStringLiteral("双击切换为合伙企业"));
        update();
    }
    std::function<void()> onToggle;
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor("#7395BF"),1));p.setBrush(QColor("#426DAB"));
        p.drawRoundedRect(rect().adjusted(0,0,-1,-1),4,4);
        QFont titleFont=font();titleFont.setPixelSize(18);titleFont.setBold(true);
        p.setFont(titleFont);p.setPen(QColor("#FFFFFF"));
        p.drawText(QRect(0,3,width(),27),Qt::AlignCenter,text());
        QFont hintFont=font();hintFont.setPixelSize(13);hintFont.setBold(false);
        p.setFont(hintFont);p.setPen(QColor("#E4F0FF"));
        p.drawText(QRect(0,29,width(),18),Qt::AlignCenter,
            m_partnership?QStringLiteral("双击切换为有限公司"):QStringLiteral("双击切换为合伙企业"));
    }
    void mouseDoubleClickEvent(QMouseEvent* event) override {
        if(event->button()==Qt::LeftButton && onToggle)onToggle();
        QPushButton::mouseDoubleClickEvent(event);
    }
    void keyPressEvent(QKeyEvent* event) override {
        if((event->key()==Qt::Key_Space || event->key()==Qt::Key_Return ||
            event->key()==Qt::Key_Enter) && onToggle) {
            onToggle();event->accept();return;
        }
        QPushButton::keyPressEvent(event);
    }
private:
    bool m_partnership=false;
};
class EquityBoardFrame : public QFrame
{
public:
    explicit EquityBoardFrame(QWidget* parent):QFrame(parent) {}
protected:
    void paintEvent(QPaintEvent* event) override {
        QFrame::paintEvent(event);
        const auto ownerCards=findChildren<EquitySlotButton*>("smartTaxEquitySlot",Qt::FindDirectChildrenOnly);
        const auto target=findChild<EquityTargetButton*>("smartTaxEquityTargetChoice");
        if(ownerCards.isEmpty() || !target)return;
        const int rowY=target->mapTo(this,QPoint(0,target->height()/2)).y();
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing,false);
        int firstX=0,lastX=0,occupiedEnd=0;
        for(int index=0;index<ownerCards.size();++index) {
            const auto ownerCard=ownerCards[index];
            const QPoint from=ownerCard->mapTo(this,QPoint(ownerCard->width()/2,ownerCard->height()));
            if(index==0)firstX=from.x();
            lastX=from.x();
            p.setPen(QPen(QColor(ownerCard->property("occupied").toBool()?"#8FA6BA":"#C5D1DC"),3));
            p.drawLine(from.x(),from.y(),from.x(),rowY);
            if(ownerCard->property("occupied").toBool())occupiedEnd=from.x();
        }
        p.setPen(QPen(QColor("#C5D1DC"),3));p.drawLine(firstX,rowY,lastX,rowY);
        if(occupiedEnd>firstX) {
            p.setPen(QPen(QColor("#8FA6BA"),3));p.drawLine(firstX,rowY,occupiedEnd,rowY);
        }
    }
};
class ShareholderPreview : public QWidget
{
public:
    explicit ShareholderPreview(QWidget* parent):QWidget(parent) {
        setObjectName("smartTaxOwnershipPreview");
        setAccessibleName(QStringLiteral("股权结构预览"));
        setMinimumHeight(106);
    }
    void SetOwners(const QStringList& labels,const QList<double>& shares,bool valid) {
        m_labels=labels; m_shares=shares; m_valid=valid;
        setAccessibleDescription(valid ? labels.join(QStringLiteral("；")) :
            QStringLiteral("股东比例尚未核对，完成核对后显示结构预览"));
        update();
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.fillRect(rect(),QColor("#F7FBFF"));
        painter.setPen(QColor("#C7D9EE"));
        painter.drawRect(rect().adjusted(0,0,-1,-1));
        painter.setPen(QColor("#164B82"));
        const bool compact=height()<90;
        painter.drawText(QRect(12,compact?2:8,width()-24,22),Qt::AlignLeft|Qt::AlignVCenter,QStringLiteral("股权结构预览"));
        if(!m_valid) {
            painter.setPen(QColor("#4E7399"));
            painter.drawText(QRect(12,compact?24:38,width()-24,compact?32:48),Qt::AlignVCenter|Qt::TextWordWrap,
                QStringLiteral("请核对股东身份和比例，合计达到 100% 后显示结构。"));
            return;
        }
        const QColor colors[]={QColor("#1768B3"),QColor("#4088C6"),QColor("#67A7D9"),
            QColor("#8BC4EA"),QColor("#A9D7F1")};
        const int barX=12,barY=compact?27:38,barWidth=qMax(0,width()-24),barHeight=compact?14:27;
        int x=barX;
        for(int i=0;i<m_shares.size();++i) {
            const int segment=i==m_shares.size()-1 ? barX+barWidth-x :
                qRound(barWidth*m_shares[i]/100.0);
            painter.fillRect(QRect(x,barY,segment,barHeight),colors[i%5]);
            x+=segment;
        }
        painter.setPen(QColor("#163A5F"));
        painter.drawText(QRect(12,compact?43:69,width()-24,compact?16:28),Qt::AlignLeft|Qt::AlignVCenter,
            fontMetrics().elidedText(m_labels.join(QStringLiteral("  ·  ")),Qt::ElideRight,width()-24));
    }
private:
    QStringList m_labels;
    QList<double> m_shares;
    bool m_valid=false;
};
QLabel* Label(const QString& text, const char* name, QWidget* parent)
{
    QLabel* label=new QLabel(text,parent);
    label->setObjectName(name); label->setWordWrap(true);
    label->setTextFormat(Qt::PlainText);
    return label;
}
QString Amount(double value)
{
    // Normalize sub-cent negative zero without changing calculation values.
    return QLocale(QLocale::English).toString(std::abs(value)<0.0005 ? 0 : value,'f',2);
}

QString SampleFieldLabel(const QString& scenarioId,const SmartTaxField& field)
{
    if(scenarioId=="invoice-uplift") {
        if(field.id=="incomeRate") return QStringLiteral("企业属性");
        if(field.id=="general") return QStringLiteral("企业类型");
        if(field.id=="gross") return QStringLiteral("开票加点前购销双方协商的销售价格");
        if(field.id=="invoiceType") return QStringLiteral("开票税率/征收率");
        if(field.id=="region") return QStringLiteral("所在地区");
        if(field.id=="burden") return QStringLiteral("企业毛利率");
        if(field.id=="supplierUplift") return QStringLiteral("供应商加收的税点");
    }
    if(scenarioId=="annual-planning") {
        if(field.id=="gross") return QStringLiteral("税前年收入总额");
        if(field.id=="social") return QStringLiteral("每月社保个人承担金额");
        if(field.id=="fund") return QStringLiteral("每月公积金个人承担金额");
        if(field.id=="special") return QStringLiteral("每月专项附加扣除总额");
        if(field.id=="months") return QStringLiteral("工资一年发放总月份数");
    }
    return field.label;
}
QString BlueSamplePreview(QString html)
{
    // Recolor only the in-app preview. The engine HTML and saved report remain byte-for-byte intact.
    html.replace(QLatin1String("background-color:#050f28;"),
        QLatin1String("background-color:#103D6B;border:1px solid #1768B3;"),Qt::CaseInsensitive);
    const QPair<const char*,const char*> colors[]={
        {"#050f28","#103D6B"}, {"#F0F0F0","#F7FBFF"},
        {"#e8e810","#FFFFFF"}, {"#01c5e0","#8DE5F4"},
        {"#d87819","#D6EAFF"}, {"#f4550c","#9FDBFF"},
        {"#e3dfdc","#F7FBFF"}, {"#ef63fc","#B8DFFF"},
        {"#24313E","#F7FBFF"}, {"#17212B","#FFFFFF"},
        {"#185FAF","#9FDBFF"}, {"#596572","#D6EAFF"},
        {"#F3F6FA","#164B82"}, {"#E2E6EB","#4779A3"},
        {"#805500","#D6EAFF"}, {"#FFF8E8","#164B82"}
    };
    for(const auto& color:colors)
        html.replace(QLatin1String(color.first),QLatin1String(color.second),Qt::CaseInsensitive);
    html.replace(QLatin1String("background-color:white"),QLatin1String("background-color:#103D6B"),Qt::CaseInsensitive);
    // Qt rich text treats a unitless line-height as pixels; use a percentage so lines cannot overlap.
    html.replace(QLatin1String("line-height:1.8"),QLatin1String("line-height:150%"),Qt::CaseInsensitive);
    html.replace(QLatin1String("font-size:14px"),QLatin1String("font-size:15px"),Qt::CaseInsensitive);
    return html;
}
QString IncomeFormsPreview(QString content,int pixelSize)
{
    content=BlueSamplePreview(content);
    content.remove(QRegularExpression(QStringLiteral("font-size\\s*:[^;\"']+;?"),
        QRegularExpression::CaseInsensitiveOption));
    // Keep every original paragraph and conditional explanation; only its presentation changes.
    return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei';font-size:%1px;color:#F7FBFF;}"
        "p{margin:0px 0px 2px 0px;line-height:115%;}strong{font-weight:600;}</style></head>"
        "<body>%2</body></html>").arg(pixelSize).arg(content);
}
QString AnnualSamePagePreview(QString detail)
{
    const int tableStart=detail.indexOf(QStringLiteral("<table"),0,Qt::CaseInsensitive);
    if(tableStart<0)return detail;
    QString narrative=detail.left(tableStart);
    QString table=detail.mid(tableStart);
    const int divStart=narrative.indexOf(QStringLiteral("<div"),0,Qt::CaseInsensitive);
    const int contentStart=divStart<0?-1:narrative.indexOf('>',divStart)+1;
    const int divEnd=narrative.lastIndexOf(QStringLiteral("</div>"),-1,Qt::CaseInsensitive);
    if(contentStart<0 || divEnd<contentStart)return detail;
    const QString note=narrative.left(divStart);
    const QString content=narrative.mid(contentStart,divEnd-contentStart);
    const QRegularExpression paragraph(QStringLiteral("<p[^>]*>.*?</p>"),
        QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption);
    QString summary;
    int summaryEnd=0;
    auto matches=paragraph.globalMatch(content);
    for(int index=0;index<5 && matches.hasNext();++index) {
        const auto match=matches.next();summary+=match.captured();summaryEnd=match.capturedEnd();
    }
    summary.replace(QStringLiteral("<p>"),QStringLiteral("<p style='margin:1px 0'>"),Qt::CaseInsensitive);
    QString explanation=content.mid(summaryEnd).trimmed();
    explanation.replace('\n',QLatin1Char(' '));
    explanation=explanation.simplified();
    table.replace(QStringLiteral("cellpadding='6'"),QStringLiteral("cellpadding='2'"),Qt::CaseInsensitive);
    table.replace(QStringLiteral("<table width='100%'"),
        QStringLiteral("<table width='100%' style='font-size:13px;color:#F7FBFF;background-color:#103D6B'"),Qt::CaseInsensitive);
    table.replace(QStringLiteral("<th>"),QStringLiteral("<th bgcolor='#315979'>"),Qt::CaseInsensitive);
    QString html=QStringLiteral("%1<div style='background-color:#103D6B;color:#F7FBFF;border:1px solid #1768B3;"
        "padding:4px 8px;font-size:14px'>%2</div>"
        "<p style='margin:2px 0;color:#D6EAFF;font-size:13px'>%3</p>%4")
        .arg(note,summary,explanation,table);
    html.replace(QStringLiteral("font-size:14px"),QStringLiteral("font-size:13px"),Qt::CaseInsensitive);
    return BlueSamplePreview(html);
}
QString CompactCardPreview(const QString& source, const QFontMetrics& metrics, int width, int maxLines=4, bool wrap=false);
QString PeopleSamePagePreview(QString detail)
{
    const int tableStart=detail.indexOf(QStringLiteral("<table"),0,Qt::CaseInsensitive);
    if(tableStart>=0)detail.truncate(tableStart);
    detail.remove(QRegularExpression(QStringLiteral("<h3[^>]*>.*?</h3>"),
        QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption));
    // Preserve every original paragraph and parenthesized explanation. Only the
    // local preview's typography and colors change; the saved engine HTML does not.
    detail.replace(QStringLiteral("padding:18px;line-height:1.8"),
        QStringLiteral("padding:4px 8px;line-height:125%;font-size:14px"));
    detail.replace(QStringLiteral("<p>"),QStringLiteral("<p style='margin:1px 0'>"));
    detail.replace(QStringLiteral("font-size:16px"),QStringLiteral("font-size:14px"));
    detail=BlueSamplePreview(detail);
    detail.replace(QStringLiteral("font-size:15px"),QStringLiteral("font-size:13px"));
    return detail;
}
QString CompactResultPreview(const SmartTaxResult& result, const QFontMetrics& metrics, int width,int maxRows=3)
{
    // The full engine output stays in ResultHtml()/the report. The fixed viewport
    // shows the leading real figures so it never conceals text behind a scrollbar.
    const auto oneLine=[&](const QString& value) {
        return metrics.elidedText(value.simplified(),Qt::ElideRight,qMax(80,width-28)).toHtmlEscaped();
    };
    QString html=QStringLiteral("<div style='background-color:#103D6B;color:#FFFFFF;font-size:16px;font-weight:700'>%1</div>")
        .arg(oneLine(result.title));
    int shown=0;
    for(const SmartTaxRow& row:result.rows) {
        if(row.id!="tax") continue;
        html+=QStringLiteral("<div style='color:#FFFFFF;font-size:16px'>%1</div>")
            .arg(oneLine(row.label+QStringLiteral("：")+Amount(row.value)+
                (row.percent?QStringLiteral("%") : QStringLiteral(" 元"))));
        ++shown;
        break;
    }
    for(const SmartTaxRow& row:result.rows) {
        if(row.id=="tax" || shown>=maxRows) continue;
        html+=QStringLiteral("<div style='color:#D6EAFF;font-size:14px'>%1</div>")
            .arg(oneLine(row.label+QStringLiteral("：")+Amount(row.value)+
                (row.percent?QStringLiteral("%") : QStringLiteral(" 元"))));
        ++shown;
    }
    if(shown<maxRows && !result.conclusion.isEmpty())
        html+=QStringLiteral("<div style='color:#D6EAFF;font-size:13px'>%1</div>")
            .arg(oneLine(result.conclusion));
    if(shown==0 && result.conclusion.isEmpty()) {
        QString narrative=result.detailHtml;
        const int table=narrative.indexOf(QStringLiteral("<table"),0,Qt::CaseInsensitive);
        if(table>=0)narrative.truncate(table);
        narrative.remove(QRegularExpression(QStringLiteral("<h3[^>]*>.*?</h3>"),
            QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption));
        html+=CompactCardPreview(narrative,metrics,width,3);
    }
    return html;
}
QString CompactCardPreview(const QString& source, const QFontMetrics& metrics, int width, int maxLines, bool wrap)
{
    QTextDocument document;
    document.setHtml(source);
    QString narrative=document.toPlainText();
    for(const QString& punctuation:{QStringLiteral("。"),QStringLiteral("；"),QStringLiteral("，")})
        narrative.replace(punctuation,punctuation+QStringLiteral("\n"));
    const QStringList lines=narrative.split('\n',QString::SkipEmptyParts);
    QString html;
    int shown=0;
    for(const QString& line:lines) {
        if(shown==maxLines) break;
        const QString plain=line.simplified();
        if(plain.isEmpty()) continue;
        html+=QStringLiteral("<div style='color:%1;font-size:%2px;line-height:%3%;margin:%4px 6px 0'>%5</div>")
            .arg(shown==0?QStringLiteral("#FFFFFF"):QStringLiteral("#D6EAFF"),
                shown==0?QStringLiteral("15"):QStringLiteral("14"),
                wrap?QStringLiteral("120"):QStringLiteral("135"),
                wrap?QStringLiteral("1"):QStringLiteral("3"),
                wrap?plain.toHtmlEscaped():
                    metrics.elidedText(plain,Qt::ElideRight,qMax(80,width-32)).toHtmlEscaped());
        ++shown;
    }
    return html;
}
void SetResultAppearance(QTextBrowser* result, bool ready)
{
    const QString selector=QStringLiteral("QTextBrowser#%1").arg(result->objectName());
    result->setStyleSheet(ready ?
        selector+QStringLiteral("{background:#103D6B;color:#F7FBFF;border:1px solid #1768B3;}") :
        selector+QStringLiteral("{background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;}"));
}
}

SmartTaxWorkspace::SmartTaxWorkspace(QWidget* parent)
    : QWidget(parent), m_shareholders(0), m_records(0), m_shareTotal(0), m_previewDirectory(0), m_worker(0), m_revision(0), m_runningRevision(0), m_currentUnit(SmartTaxRequest::Yuan)
{
    setObjectName("smartTaxWorkspace");
    m_annualPreviewTimer=new QTimer(this);
    m_annualPreviewTimer->setSingleShot(true);
    m_annualPreviewTimer->setInterval(300);
    connect(m_annualPreviewTimer,&QTimer::timeout,this,&SmartTaxWorkspace::StartAnnualPreview);
    m_scenarios=SmartTaxEngine::Scenarios();
    QVBoxLayout* pages=new QVBoxLayout(this);
    // Keep the recording's narrow white gutter around the recolored workspace.
    pages->setContentsMargins(1,10,10,10); pages->setSpacing(0);
    m_home=new QFrame(this); m_home->setObjectName("smartTaxHome");
    m_home->setStyleSheet(QStringLiteral("QFrame#smartTaxHome{background:#EDF4FB;border:0;border-radius:8px;}"
        "QWidget#smartTaxCategoryGrid{background:transparent;}"));
    QVBoxLayout* home=new QVBoxLayout(m_home);
    home->setContentsMargins(86,49,86,59); home->setSpacing(0);
    QHBoxLayout* homeHeader=new QHBoxLayout;
    homeHeader->addWidget(Label(QStringLiteral("智能算税"),"smartTaxHomeTitle",m_home),1);
    m_search=new HintLineEdit(QStringLiteral("搜索算税场景"),m_home); m_search->setObjectName("smartTaxSearch");
    m_search->setAccessibleName(QStringLiteral("搜索算税业务或测算项目"));
    m_search->setClearButtonEnabled(true); m_search->setFixedWidth(260); m_search->setMaxLength(80);
    homeHeader->addWidget(m_search);
    home->addLayout(homeHeader);
    QLabel* homeIntroduction=Label(QStringLiteral("从业务场景出发，填写参数并查看税费明细。"),"smartTaxHomeIntroduction",m_home);
    home->addWidget(homeIntroduction);
    QHBoxLayout* recentHeader=new QHBoxLayout;
    recentHeader->addWidget(Label(QStringLiteral("最近使用"),"smartTaxHomeSection",m_home));
    recentHeader->addStretch();
    home->addLayout(recentHeader);
    QWidget* recentContainer=new QWidget(m_home);
    recentContainer->setObjectName("smartTaxRecent");
    m_recentLinks=new QHBoxLayout(recentContainer);
    m_recentLinks->setContentsMargins(0,0,0,0);
    m_recentLinks->setSpacing(10);
    m_recentEmpty=Label(QStringLiteral("暂无最近使用的测算场景。"),"smartTaxRecentEmpty",recentContainer);
    home->addWidget(recentContainer);
    if(!QCoreApplication::organizationName().isEmpty() && !QCoreApplication::applicationName().isEmpty()) {
        QSettings settings;
        m_favorites=settings.value("ui/smart-tax/favorites").toStringList();
        m_recentRecords=settings.value("ui/smart-tax/recent").toStringList();
    }
    RefreshRecent();
    QHBoxLayout* groupFilterLayout=new QHBoxLayout;
    groupFilterLayout->setSpacing(8);
    const QStringList filterNames={QStringLiteral("全部"),groupNames[0],groupNames[1],groupNames[2],groupNames[3],groupNames[4],QStringLiteral("已收藏")};
    for(int filter=0;filter<filterNames.size();++filter) {
        QPushButton* choice=new QPushButton(filterNames[filter],m_home);
        choice->setObjectName("smartTaxGroupFilter");
        choice->setCheckable(true);
        choice->setChecked(filter==0);
        choice->setProperty("filterIndex",filter);
        choice->setAccessibleName(filterNames[filter]+QStringLiteral("场景筛选"));
        groupFilterLayout->addWidget(choice);
        m_groupFilters<<choice;
        connect(choice,&QPushButton::clicked,this,[this,filter](){
            m_activeGroup=filter==0?-1:filter==6?-2:filter-1;
            for(int i=0;i<m_groupFilters.size();++i) m_groupFilters[i]->setChecked(i==filter);
            FilterCategories(); ScrollToTop();
        });
    }
    groupFilterLayout->addStretch();
    home->addLayout(groupFilterLayout);
    m_catalogStatus=Label(QStringLiteral("选择业务分类，进入对应测算。"),"smartTaxCatalogStatus",m_home);
    home->addWidget(m_catalogStatus);
    m_categoryGrid=new QWidget(m_home); m_categoryGrid->setObjectName("smartTaxCategoryGrid");
    m_categoryGrid->setFixedWidth(4*200+3*24);
    m_grid=new QGridLayout(m_categoryGrid); m_grid->setContentsMargins(0,0,0,0); m_grid->setHorizontalSpacing(24); m_grid->setVerticalSpacing(27);
    for(const QString& title:groupNames) m_groupTitles<<Label(title,"smartTaxGroupTitle",m_categoryGrid);
    for(int index=0;index<categoryCount;++index) {
        const QStringList ids=CategoryScenarios(index);
        CategoryButton* button=new CategoryButton(categories[index],ids.size(),m_categoryGrid);
        button->setObjectName("smartTaxCategory_"+QString::fromLatin1(categories[index].id));
        button->setProperty("scenarioIds",ids);
        QStringList titles;
        for(const QString& id:ids) for(const SmartTaxScenario& scenario:m_scenarios)
            if(scenario.id==id) titles<<scenario.title;
        button->setToolTip(titles.join('\n')); button->setAccessibleDescription(titles.join(QStringLiteral("、")));
        QStringList searchable=titles;
        for(const QString& id:ids) for(const SmartTaxScenario& scenario:m_scenarios)
            if(scenario.id==id) searchable<<scenario.description;
        button->setProperty("searchCorpus",searchable.join(QStringLiteral(" ")));
        button->installEventFilter(this); m_categoryButtons<<button;
        connect(button,&QPushButton::clicked,this,[this,index](){OpenCategory(index);});
        QToolButton* favorite=button->favoriteButton();
        favorite->setChecked(m_favorites.contains(ids.first()));
        favorite->setText(favorite->isChecked()?QStringLiteral("已收藏"):QStringLiteral("收藏"));
        connect(favorite,&QToolButton::clicked,this,[this,index](){ToggleFavorite(index);});
    }
    home->addStretch(1);
    home->addWidget(m_categoryGrid,0,Qt::AlignHCenter);
    home->addStretch(1);
    QFrame* legacyTools=new QFrame(m_home);
    legacyTools->setObjectName("smartTaxLegacyTools");
    QVBoxLayout* legacyLayout=new QVBoxLayout(legacyTools);
    legacyLayout->setContentsMargins(0,16,0,0);
    legacyLayout->addWidget(Label(QStringLiteral("专项规划工具"),"smartTaxHomeSection",legacyTools));
    QHBoxLayout* legacyButtons=new QHBoxLayout;
    for (const auto& tool : ModuleCatalog::CalculatorDialogs()) {
        QPushButton* entry = new QPushButton(tool.second, legacyTools);
        entry->setObjectName("calculatorDialog_" + tool.first);
        entry->setToolTip(QStringLiteral("打开现有专项规划窗口"));
        legacyButtons->addWidget(entry);
        connect(entry, &QPushButton::clicked, this, [this, tool]() {
            if (!m_authorization || m_authorization->Allows("smart-tax")) emit CalculatorDialogRequested(tool.first);
        });
    }
    legacyButtons->addStretch();
    legacyLayout->addLayout(legacyButtons);
    home->addWidget(legacyTools);
    homeHeader->itemAt(0)->widget()->hide(); m_search->hide();
    recentHeader->itemAt(0)->widget()->hide();
    homeIntroduction->hide(); recentContainer->hide();
    for(QPushButton* filter:m_groupFilters) filter->hide();
    m_catalogStatus->hide(); legacyTools->hide();
    pages->addWidget(m_home,1);
    OriginalHelp::Install(this,
        [this] { return !m_authorization || m_authorization->Allows("smart-tax"); },
        [this](const QString& id, QWidget* diagram) {
            if (m_authorization && !m_authorization->Allows("contract-library")) {
                QMessageBox::information(diagram,QStringLiteral("保存原版模板"),QStringLiteral("合同资料权限已失效，请在我的中查看。"));
                return;
            }
            const LibraryEntry* entry = m_materialCatalog.Find(id);
            if (!entry || !m_materialCatalog.IsAvailable(*entry)) {
                ShowError(QStringLiteral("当前资料包中找不到这份原版模板。"));
                return;
            }
            const QString source = m_materialCatalog.FilePath(entry->path);
            const QString name = entry->title + "." + QFileInfo(source).suffix();
            QFileDialog picker(diagram,QStringLiteral("保存原版模板"));
            picker.setAcceptMode(QFileDialog::AcceptSave);
            picker.setDefaultSuffix(QFileInfo(source).suffix());
            picker.selectFile(name);
            if (picker.exec()!=QDialog::Accepted || picker.selectedFiles().isEmpty()) return;
            if (m_authorization && !m_authorization->Allows("contract-library")) return;
            const QString dest = picker.selectedFiles().first();
            QString error;
            if (!LibraryCatalog::SaveCopy(source,dest,&error)) ShowError(error);
        });
    m_detail=new QWidget(this); m_detail->setObjectName("smartTaxDetail");
    auto sourceHover = new SourceHover(m_detail);
    connect(this, &SmartTaxWorkspace::ScenarioChanged, sourceHover, &SourceHover::setScenario);
    pages->addWidget(m_detail,1);
    m_originalHelpFooter=new OriginalHelp::Footer(this);
    pages->addWidget(m_originalHelpFooter);
    m_annualFrameOuter=new QFrame(m_detail);
    m_annualFrameOuter->setObjectName("annualFrameOuter");
    m_annualFrameOuter->setStyleSheet(QStringLiteral("QFrame#annualFrameOuter{background:transparent;border:1px solid #C7D9EE;}"));
    m_annualFrameOuter->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_annualFrameInner=new QFrame(m_detail);
    m_annualFrameInner->setObjectName("annualFrameInner");
    m_annualFrameInner->setStyleSheet(QStringLiteral("QFrame#annualFrameInner{background:#FFFFFF;border:1px solid #C7D9EE;}"));
    m_annualFrameInner->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_annualFrameOuter->hide(); m_annualFrameInner->hide();
    m_detail->installEventFilter(this);
    QVBoxLayout* root=new QVBoxLayout(m_detail);
    root->setContentsMargins(36,30,36,28); root->setSpacing(16);
    m_breadcrumb=Label(QString(),"smartTaxBreadcrumb",m_detail);
    root->addWidget(m_breadcrumb);
    QHBoxLayout* detailHeader=new QHBoxLayout;
    QPushButton* back=new QPushButton(QStringLiteral("全部分类"),m_detail); back->setObjectName("smartTaxBack");
    back->setIcon(style()->standardIcon(QStyle::SP_ArrowBack));
    back->setAccessibleName(QStringLiteral("返回智能算税全部分类"));
    detailHeader->addWidget(back); detailHeader->addSpacing(8);
    m_categoryTitle=Label(QString(),"pageTitle",m_detail); detailHeader->addWidget(m_categoryTitle,1);
    m_intermediaryPaymentHost=new QWidget(m_detail);
    m_intermediaryPaymentHost->setObjectName("smartTaxIntermediaryPayment");
    auto paymentLayout=new QHBoxLayout(m_intermediaryPaymentHost);
    paymentLayout->setContentsMargins(0,0,0,0);
    detailHeader->addWidget(m_intermediaryPaymentHost);
    m_intermediaryPaymentHost->hide();
    m_recordingCategory=Label(QStringLiteral("个税测算"),"smartTaxRecordingCategory",m_detail);
    m_recordingCategory->setStyleSheet(QStringLiteral("color:#164B82;font-size:14px;"));
    m_recordingCategory->setGeometry(35,13,120,22);
    m_recordingCategory->hide();
    root->addLayout(detailHeader);

    m_scenario=new QTabBar(m_detail); m_scenario->setObjectName("smartTaxScenario");
    m_scenario->setAccessibleName(QStringLiteral("计算场景页签"));
    m_scenario->setExpanding(false); m_scenario->setUsesScrollButtons(false);
    m_scenario->setElideMode(Qt::ElideNone); m_scenario->setDrawBase(false);
    m_scenario->setFocusPolicy(Qt::StrongFocus); m_scenario->setMinimumWidth(0);
    m_scenario->setToolTip(QStringLiteral("右键页签可打开其他保留的计算方式"));
    QLabel* unitLabel=Label(QStringLiteral("金额单位"),"smartTaxFieldLabel",this); m_unitLabel=unitLabel;
    m_unit=new QComboBox(this); m_unit->setObjectName("smartTaxUnit");
    m_unit->setAccessibleName(QStringLiteral("金额输入单位")); unitLabel->setBuddy(m_unit);
    m_unit->addItems({QStringLiteral("元"),QStringLiteral("万元")});
    detailHeader->addWidget(unitLabel); detailHeader->addWidget(m_unit);
    QHBoxLayout* scenarioLine=new QHBoxLayout;
    scenarioLine->setContentsMargins(0,0,0,0); scenarioLine->setSpacing(3);
    scenarioLine->addWidget(m_scenario,1);
    m_moreScenarios=new QToolButton(m_detail);
    m_moreScenarios->setObjectName("smartTaxMoreScenarios");
    m_moreScenarios->setText(QStringLiteral("更多"));
    m_moreScenarios->setAccessibleName(QStringLiteral("更多工资个税测算"));
    scenarioLine->addWidget(m_moreScenarios);
    root->addLayout(scenarioLine);
    m_introSpacer=new QWidget(m_detail);m_introSpacer->setFixedHeight(0);
    root->addWidget(m_introSpacer);
    m_description=Label(QString(),"pageDescription",this); root->addWidget(m_description);
    m_materialCatalog.Load();
    m_materialLinks = new QWidget(this); m_materialLinks->setObjectName("smartTaxMaterialLinks");
    m_materialGrid = new QGridLayout(m_materialLinks); m_materialGrid->setContentsMargins(0, 0, 0, 0);
    m_materialGrid->setHorizontalSpacing(16); m_materialGrid->setVerticalSpacing(3);

    QSplitter* body=new QSplitter(Qt::Horizontal,m_detail); m_body=body;
    body->setObjectName("smartTaxBodySplitter");
    body->setHandleWidth(12);
    body->setChildrenCollapsible(false);
    body->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    QFrame* inputPanel=new QFrame(this); inputPanel->setObjectName("smartTaxPanel");
    inputPanel->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    QVBoxLayout* inputLayout=new QVBoxLayout(inputPanel); inputLayout->setContentsMargins(20,20,20,20); inputLayout->setSpacing(14);
    m_inputTitle=Label(QStringLiteral("计算参数"),"smartTaxSectionTitle",inputPanel); inputLayout->addWidget(m_inputTitle);
    QWidget* formContents=new QWidget(inputPanel);
    formContents->setObjectName("smartTaxFormContents");
    formContents->setStyleSheet(QStringLiteral("QWidget#smartTaxFormContents{background:#FFFFFF;}"));
    auto formContentsLayout=new QVBoxLayout(formContents);
    formContentsLayout->setContentsMargins(0,0,0,0); formContentsLayout->setSpacing(12);
    formContentsLayout->setAlignment(Qt::AlignTop);
    QWidget* formWidget=new QWidget(formContents); m_inputForm=formWidget; formWidget->setObjectName("smartTaxInputForm");
    m_form=new QVBoxLayout(formWidget); m_form->setContentsMargins(0,0,0,0); m_form->setSpacing(20);
    m_form->setAlignment(Qt::AlignTop);
    formContentsLayout->addWidget(formWidget);
    formContentsLayout->addWidget(m_materialLinks);
    m_materialLinks->hide();
    m_formScroll=new QScrollArea(inputPanel);
    m_formScroll->setObjectName("smartTaxFormScroll");
    m_formScroll->setStyleSheet(QStringLiteral("QScrollArea#smartTaxFormScroll{background:#FFFFFF;border:0;}"));
    m_formScroll->setFrameShape(QFrame::NoFrame);
    m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_formScroll->setWidgetResizable(true);
    m_formScroll->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    m_formScroll->setWidget(formContents);
    m_formScroll->viewport()->installEventFilter(this);
    inputLayout->addWidget(m_formScroll,1);
    m_actionRowHost=new QWidget(inputPanel);
    m_actionRowHost->setObjectName("smartTaxActionHost");
    QHBoxLayout* actions=new QHBoxLayout(m_actionRowHost);
    actions->setContentsMargins(0,0,0,0);
    m_actionLead=new QWidget(inputPanel); m_actionGap=new QWidget(inputPanel);
    actions->addWidget(m_actionLead);
    m_calculate=new QPushButton(QStringLiteral("开始计算"),inputPanel); m_calculate->setObjectName("primaryButton");
    m_calculate->setAccessibleName(QStringLiteral("开始计算"));
    m_clearResult=new QPushButton(QStringLiteral("清空结果"),inputPanel);
    m_clearResult->setObjectName("smartTaxClearResult");
    QPushButton* reset=new QPushButton(QStringLiteral("重置"),inputPanel); reset->setObjectName("smartTaxReset");
    m_calculate->setFixedWidth(180); actions->addWidget(m_calculate);
    actions->addWidget(m_actionGap); actions->addWidget(m_clearResult); actions->addWidget(reset); actions->addStretch(); inputLayout->addWidget(m_actionRowHost);
    m_extraFieldsButton=new QPushButton(QStringLiteral("补充条件"),inputPanel);
    m_extraFieldsButton->setObjectName("smartTaxExtraFields");
    m_extraFieldsButton->setFlat(true);
    m_extraFieldsButton->setStyleSheet(QStringLiteral("QPushButton{color:#1768B3;text-decoration:underline;font-weight:600;border:0;background:transparent;}"));
    actions->addWidget(m_extraFieldsButton);
    m_extraFieldsButton->hide();
    m_bossElapsed=Label(QString(),"bossIncomeElapsed",m_actionRowHost);
    m_bossElapsed->setStyleSheet(QStringLiteral("color:#1768B3;font-size:12px;"));
    m_bossElapsed->setFixedWidth(150);actions->addWidget(m_bossElapsed);m_bossElapsed->hide();
    connect(m_extraFieldsButton,&QPushButton::clicked,this,[this](){
        if(m_extraFields) m_extraFields->exec();
    });
    m_actionLead->hide();m_actionGap->hide();
    m_supportRow=new QWidget(inputPanel);
    auto supportLayout=new QHBoxLayout(m_supportRow);
    supportLayout->setContentsMargins(0,0,0,0); supportLayout->setSpacing(8);
    m_sourceHelp=new QPushButton(QStringLiteral("操作与计税帮助"),m_supportRow);
    m_sourceHelp->setObjectName("smartTaxSourceHelp"); supportLayout->addWidget(m_sourceHelp);
    m_materialMenuButton=new QPushButton(QStringLiteral("本场景资料"),m_supportRow);
    m_materialMenuButton->setObjectName("smartTaxMaterialsMenu");
    supportLayout->addWidget(m_materialMenuButton);
    connect(m_materialMenuButton,&QPushButton::clicked,this,[this](){
        QMenu menu(m_materialMenuButton);
        for(QPushButton* link:m_materialLinks->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly)) {
            QAction* action=menu.addAction(link->text());
            action->setEnabled(link->isEnabled());
            connect(action,&QAction::triggered,link,&QPushButton::click);
        }
        if(!menu.isEmpty()) menu.exec(m_materialMenuButton->mapToGlobal(QPoint(0,m_materialMenuButton->height())));
    });
    auto parameters=new QPushButton(QStringLiteral("查询扣除标准与地区参数"),m_supportRow);
    parameters->setObjectName("smartTaxParameters"); supportLayout->addWidget(parameters);
    inputLayout->addWidget(m_supportRow);
    connect(parameters,&QPushButton::clicked,this,[this](){
        if(m_authorization && !m_authorization->Allows("smart-tax"))return;
        TaxParameterDialog dialog(this);dialog.exec();
    });
    connect(m_sourceHelp,&QPushButton::clicked,this,[this](){OpenHelp(CurrentScenario());});
    m_status=Label(QStringLiteral("填写收入等必填金额后开始计算。"),"smartTaxStatus",inputPanel);
    m_status->setAccessibleName(QStringLiteral("计算状态")); inputLayout->addWidget(m_status);
    body->addWidget(inputPanel);

    QFrame* resultPanel=new QFrame(this); resultPanel->setObjectName("smartTaxPanel");
    resultPanel->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    QVBoxLayout* resultLayout=new QVBoxLayout(resultPanel); resultLayout->setContentsMargins(20,20,20,20); resultLayout->setSpacing(12);
    QHBoxLayout* resultHeader=new QHBoxLayout; m_resultHeaderLayout=resultHeader;
    m_resultTitle=Label(QStringLiteral("计算结果"),"smartTaxSectionTitle",resultPanel); resultHeader->addWidget(m_resultTitle,1);
    m_annualMonthly=new QPushButton(QStringLiteral("查看逐月缴税情况"),resultPanel);
    m_annualMonthly->setObjectName("smartTaxAnnualMonthly");
    m_annualMonthly->setStyleSheet(QStringLiteral("QPushButton{background:transparent;border:0;"
        "color:#1768B3;text-decoration:underline;font-size:13px;font-weight:600;padding:0;}"));
    m_annualMonthly->setCursor(Qt::PointingHandCursor);
    m_annualMonthly->setAccessibleDescription(QStringLiteral("打开逐月测算页面，填写各月工资后查看逐月税额"));
    resultHeader->addWidget(m_annualMonthly);m_annualMonthly->hide();
    connect(m_annualMonthly,&QPushButton::clicked,this,[this](){OpenScenario("monthly-payroll");});
    m_resultUnitLabel=Label(QStringLiteral("金额单位：元"),"smartTaxMuted",resultPanel);
    resultHeader->addWidget(m_resultUnitLabel);
    resultLayout->addLayout(resultHeader);
    m_result=new ResultBrowser(resultPanel); m_result->setObjectName("smartTaxResult");
    m_result->setAccessibleName(QStringLiteral("计算结果及税费明细"));
    m_result->setFrameShape(QFrame::NoFrame); m_result->setMinimumHeight(120);
    QFont resultFont(QStringLiteral("Microsoft YaHei UI"));
    resultFont.setPixelSize(15);
    m_result->setFont(resultFont);
    m_result->setOpenLinks(false); m_result->setOpenExternalLinks(false);
    resultLayout->addWidget(m_result,1);
    m_resultCards=new QWidget(resultPanel);
    m_resultCards->setObjectName("smartTaxModeCards");
    auto modeGrid=new QGridLayout(m_resultCards);
    modeGrid->setContentsMargins(0,0,0,0);
    modeGrid->setHorizontalSpacing(8); modeGrid->setVerticalSpacing(7);
    resultLayout->addWidget(m_resultCards,1);
    m_resultCards->hide();
    QHBoxLayout* resultActions=new QHBoxLayout; m_resultActionsLayout=resultActions;
    m_copy=new QPushButton(QStringLiteral("复制结果"),resultPanel); m_copy->setObjectName("smartTaxCopy");
    m_export=new QPushButton(QStringLiteral("保存测算单"),resultPanel); m_export->setObjectName("smartTaxExport");
    m_openReport=new QPushButton(QStringLiteral("打开完整报告"),resultPanel); m_openReport->setObjectName("smartTaxOpenReport");
    resultActions->addWidget(m_copy); resultActions->addWidget(m_export);
    resultActions->addWidget(m_openReport); resultActions->addStretch();
    resultLayout->addLayout(resultActions);
    m_annualLinks=new QWidget(resultPanel);
    m_annualLinks->setObjectName("smartTaxAnnualLinks");
    m_annualLinks->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Minimum);
    auto annualLinksLayout=new FooterReading::Row(m_annualLinks);
    annualLinksLayout->setContentsMargins(0,2,0,0);
    annualLinksLayout->setSpacing(5);
    const QList<QPair<QString,QString>> annualLinks={
        {QStringLiteral("签订劳动合同"),QStringLiteral("contract-category")},
        {QStringLiteral("入职流程指引"),"original:rzlc"},
        {QStringLiteral("工资只能通过对公发放吗?"),"original:gzff"},
        {QStringLiteral("工资个税如何计算"),"original:gzss"},
        {QStringLiteral("年终奖个税如何计算"),"original:nzjss"},
        {QStringLiteral("如何合规发放工资"),"original:gzhg"}
    };
    for(const auto& item:annualLinks) {
        auto link=new QPushButton(item.first,m_annualLinks);
        link->setObjectName("smartTaxAnnualLink");FooterReading::styleLink(link);
        link->setProperty("resourceId",item.second);
        link->setCursor(Qt::PointingHandCursor);
        link->setFocusPolicy(Qt::StrongFocus);
        if (item.second.startsWith("original:")) {
            OriginalHelp::Bind(link,item.second.mid(9));
            annualLinksLayout->addWidget(link);
            continue;
        }
        bool available=false;
        if(item.second=="contract-category") {
            BindBusinessDocument(link,"ldht");
            annualLinksLayout->addWidget(link);continue;
        } else if(!item.second.isEmpty()) {
            available=HasLibraryArticle(item.second);
            const QString id=item.second;
            connect(link,&QPushButton::clicked,this,[this,id](){OpenLibraryArticle(id);});
        }
        link->setEnabled(available);
        link->setToolTip(available?QStringLiteral("打开原版资料"):
            QStringLiteral("原版录屏有此入口，当前资料包未包含对应正文"));
        annualLinksLayout->addWidget(link);
    }
    m_annualLinks->setStyleSheet(QStringLiteral(
        "QPushButton#smartTaxAnnualLink{border:0;background:transparent;color:#1768B3;text-decoration:underline;font-size:13px;font-weight:600;padding:0;}"
        "QPushButton#smartTaxAnnualLink:disabled{color:#526D88;text-decoration:none;}"
        "QPushButton#smartTaxAnnualLink:focus{border:1px solid #1768B3;}"));
    resultLayout->addWidget(m_annualLinks);
    m_annualLinks->hide();
    m_resultSpacer=new QWidget(resultPanel);
    m_resultSpacer->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Expanding);
    resultLayout->addWidget(m_resultSpacer,1);
    m_resultSpacer->hide();
    body->addWidget(resultPanel);
    QHBoxLayout* bodyLine=new QHBoxLayout; m_bodyLineLayout=bodyLine;
    bodyLine->setContentsMargins(0,0,0,0); bodyLine->setSpacing(0);
    m_bodyLead=new QWidget(m_detail); m_bodyTrail=new QWidget(m_detail);
    m_bodyLead->setFixedWidth(0); m_bodyTrail->setFixedWidth(0);
    bodyLine->addWidget(m_bodyLead); bodyLine->addWidget(body,1); bodyLine->addWidget(m_bodyTrail);
    m_salaryPanel=new SalaryMeasurementPanel(m_detail);
    m_salaryPanel->authorized=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
    m_salaryPanel->resultChanged=[this](const QString& html){
        if(CurrentScenario().id!="salary")return;
        m_resultHtml=html;m_result->setHtml(html);
        m_export->setEnabled(!html.isEmpty());m_copy->setEnabled(!html.isEmpty());m_openReport->setEnabled(!html.isEmpty());
    };
    bodyLine->addWidget(m_salaryPanel,1);m_salaryPanel->hide();
    m_individualPanel=new IndividualTaxPanel(m_detail);
    m_individualPanel->authorized=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
    m_individualPanel->hasArticle=[this](const QString& id){return HasLibraryArticle(id);};
    m_individualPanel->openArticle=[this](const QString& id){OpenLibraryArticle(id);};
    m_individualPanel->openBusinessIncome=[this](){OpenScenario("business-income");};
    m_individualPanel->renderReport=[this](const SmartTaxResult& result,const SmartTaxScenario& scenario){return RenderResult(result,&scenario);};
    m_individualPanel->resultChanged=[this](){
        if(!IndividualTaxPanel::Handles(CurrentScenario().id))return;
        ++m_revision;m_resultHtml=m_individualPanel->ResultHtml();m_result->setHtml(m_resultHtml);
        m_export->setEnabled(!m_resultHtml.isEmpty());m_copy->setEnabled(!m_resultHtml.isEmpty());m_openReport->setEnabled(!m_resultHtml.isEmpty());
    };
    bodyLine->addWidget(m_individualPanel,1);m_individualPanel->hide();
    root->addLayout(bodyLine,1);
    m_basis=Label(QString(),"smartTaxBasis",this); root->addWidget(m_basis);

    connect(m_scenario,&QTabBar::currentChanged,this,[this](int index){
        if(index>=0)OpenScenario(m_scenario->tabData(index).toString());
    });
    connect(m_scenario,&QTabBar::tabBarClicked,this,[this](int index){
        if(index<0)return;
        const QString id=m_scenario->tabData(index).toString();
        const int categoryAtClick=m_categoryIndex;
        const QString activeAtClick=m_activeScenarioId;
        // Let QTabBar finish hit-testing before a page can resize its tabs.
        // A same-index click still needs to leave an additional hidden scenario.
        QTimer::singleShot(0,this,[this,index,id,categoryAtClick,activeAtClick](){
            if(!isVisible() || !m_detail->isVisible() || m_categoryIndex!=categoryAtClick ||
                index>=m_scenario->count() || m_scenario->currentIndex()!=index ||
                m_scenario->tabData(index).toString()!=id || m_activeScenarioId!=activeAtClick ||
                m_activeScenarioId==id)return;
            OpenScenario(id);
        });
    });
    const auto showAdditionalScenarios=[this](const QPoint& position){
        QMenu menu(m_moreScenarios);
        for(const QString& id:QStringList{"bonus","salary-bonus","allocation"})
            for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==id) {
                QAction* action=menu.addAction(Presentation(id).value("tabTitle").toString(scenario.title));
                connect(action,&QAction::triggered,this,[this,id](){OpenScenario(id);});
            }
        menu.exec(position);
    };
    connect(m_moreScenarios,&QToolButton::clicked,this,[this,showAdditionalScenarios](){
        showAdditionalScenarios(m_moreScenarios->mapToGlobal(QPoint(0,m_moreScenarios->height())));
    });
    m_scenario->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_scenario,&QWidget::customContextMenuRequested,this,[this,showAdditionalScenarios](const QPoint& position){
        if(m_categoryIndex==0)showAdditionalScenarios(m_scenario->mapToGlobal(position));
    });
    connect(back,&QPushButton::clicked,this,&SmartTaxWorkspace::ShowCategories);
    connect(m_search,&QLineEdit::textChanged,this,[this](){FilterCategories();ScrollToTop();});
    connect(m_search,&QLineEdit::returnPressed,this,[this](){
        if(!m_displayOrder.isEmpty()) OpenCategory(m_displayOrder.first());
    });
    connect(m_unit, SIGNAL(currentIndexChanged(int)), this, SLOT(ChangeUnit(int)));
    connect(m_calculate,&QPushButton::clicked,this,&SmartTaxWorkspace::Calculate);
    connect(reset,&QPushButton::clicked,this,&SmartTaxWorkspace::Reset);
    connect(m_export,&QPushButton::clicked,this,&SmartTaxWorkspace::Export);
    connect(m_clearResult,&QPushButton::clicked,this,[this](){
        if(CurrentScenario().id=="batch-planning") {
            if(!m_records || m_records->rowCount()==0)return;
            if(QMessageBox::question(this,QStringLiteral("清空批量规划"),
                QStringLiteral("清空当前 %1 人的输入和测算结果？").arg(m_records->rowCount()),
                QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
            {const QSignalBlocker blocker(m_records);m_records->setRowCount(0);}
            RefreshRecordPage();Invalidate();return;
        }
        if(CurrentScenario().id=="equity-structure" || CurrentScenario().id=="company-closure") {Reset();return;}
        if(CurrentScenario().id=="vat-sales" || CurrentScenario().id=="vat-credit") {
            static_cast<ResultBrowser*>(m_result)->FinishReveal();
            m_resultHtml.clear();
            m_openReport->setEnabled(false);m_export->setEnabled(false);
            m_copy->setEnabled(false);m_clearResult->setEnabled(false);
            SetResultAppearance(m_result,false);m_result->clear();
            static_cast<ResultBrowser*>(m_result)->SetNotice(
                QStringLiteral("结果已清空。输入参数仍保留。"));
            m_status->setText(QStringLiteral("已清空当前结果，输入参数仍保留。"));
            return;
        }
        InvalidateResult();
        if(IsSampleScenario(CurrentScenario().id)) {
            const QString notice=QStringLiteral("结果已清空。输入参数仍保留，点击“%1”重新测算。")
                .arg(m_calculate->text());
            static_cast<ResultBrowser*>(m_result)->SetNotice(
                CurrentScenario().id=="annual-planning"?QString():notice);
            if(CurrentScenario().id=="annual-planning")m_result->setAccessibleDescription(notice);
        }
        m_status->setText(QStringLiteral("已清空当前结果，输入参数仍保留。"));
    });
    connect(m_openReport,&QPushButton::clicked,this,&SmartTaxWorkspace::OpenReport);
    connect(m_copy,&QPushButton::clicked,this,[this]() {
        if(!m_resultHtml.isEmpty()) { QApplication::clipboard()->setText(m_result->toPlainText()); m_status->setText(QStringLiteral("已复制当前测算结果。")); }
    });
    m_result->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_result,&QTextBrowser::customContextMenuRequested,this,[this,reset](const QPoint& position) {
        if(CurrentScenario().id=="severance")return;
        QMenu menu(m_result);
        if(IsSampleScenario(CurrentScenario().id)) {
            QMenu* units=menu.addMenu(QStringLiteral("金额输入单位"));
            for(int index=0;index<m_unit->count();++index) {
                QAction* action=units->addAction(m_unit->itemText(index));
                action->setCheckable(true);
                action->setChecked(m_unit->currentIndex()==index);
                connect(action,&QAction::triggered,m_unit,[this,index](){m_unit->setCurrentIndex(index);});
            }
            menu.addSeparator();
        }
        const auto addButton=[&menu](QPushButton* button) {
            QAction* action=menu.addAction(button->text());
            action->setEnabled(button->isEnabled());
            QObject::connect(action,&QAction::triggered,button,&QPushButton::click);
        };
        addButton(m_copy); addButton(m_export);
        if(CurrentScenario().id!="individual-company")addButton(m_openReport);
        menu.addSeparator(); addButton(reset);
        menu.exec(m_result->mapToGlobal(position));
    });
    OpenScenario("salary");
    ShowCategories();
    m_trackRecent=true;
}

bool SmartTaxWorkspace::OpenScenario(const QString& id)
{
    int category=-1;
    for(int i=0;i<categoryCount;++i) if(CategoryScenarios(i).contains(id)) {category=i;break;}
    if(category<0) return false;
    const bool changed=CurrentScenario().id!=id;
    bool extraTab=false;
    {
        const QSignalBlocker blocker(m_scenario);
        if(category!=m_categoryIndex) {
            while(m_scenario->count()) m_scenario->removeTab(0);
            const QStringList visibleIds=category==0 ? CategoryScenarios(category).mid(0,11) : CategoryScenarios(category);
            for(const QString& scenarioId:visibleIds)
                for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==scenarioId)
                    {
                        const QStringList recordingTitles={QStringLiteral("年薪规划"),QStringLiteral("批量规划"),
                            QStringLiteral("个税测算"),QStringLiteral("年终奖规划"),QStringLiteral("涨薪规划"),
                            QStringLiteral("老板领收入"),QStringLiteral("多地领收入"),QStringLiteral("多人领收入"),
                            QStringLiteral("多形式领收入"),QStringLiteral("补偿金测算"),QStringLiteral("逐月测算")};
                        const int tab=m_scenario->addTab(category==0 ? recordingTitles.at(m_scenario->count()) :
                            Presentation(scenario.id).value("tabTitle").toString(scenario.title));
                        m_scenario->setTabData(tab,scenario.id); m_scenario->setTabToolTip(tab,scenario.title);
                    }
        }
        int tabIndex=-1;
        for(int tab=0;tab<m_scenario->count();++tab) if(m_scenario->tabData(tab).toString()==id) tabIndex=tab;
        extraTab=category==0 && tabIndex<0;
        if(tabIndex>=0)m_scenario->setCurrentIndex(tabIndex);
        m_scenario->setVisible(m_scenario->count()>1 && category!=14);
    }
    m_activeScenarioId=id;
    m_moreScenarios->hide();
    m_scenario->setStyleSheet(category==0 ? QStringLiteral(
        "QTabBar#smartTaxScenario{font-size:14px;}"
        "QTabBar#smartTaxScenario::tab{min-height:28px;padding:0 6px;margin-right:3px;font-size:14px;}"
        "QTabBar#smartTaxScenario::tab:selected{background:%1;color:%2;border-bottom:%3;}")
        .arg(extraTab?QStringLiteral("#EDF4FB"):QStringLiteral("#1768B3"),
             extraTab?QStringLiteral("#164B82"):QStringLiteral("#FFFFFF"),
             extraTab?QStringLiteral("1px solid #C7D9EE"):QStringLiteral("2px solid #8EC9FF")) : QString());
    m_categoryIndex=category;
    m_categoryTitle->setText(QString::fromUtf8(categories[category].title));
    if(m_home->isVisible())
        if(QScrollArea* scroll=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr))
            m_homeScrollPosition=scroll->verticalScrollBar()->value();
    if(id=="vat-credit" || id=="vat-sales") QueueVatLayoutPaint();
    m_home->hide(); m_detail->show();
    if(changed) ChangeScenario();
    else if(RetirementUi::IsScenario(id) && m_retirementPanel)ShowRetirementPanel();
    else if(id=="loan-personal" || id=="loan-corporate")ShowLoanInterestPanel();
    else if(id=="business-entity" && m_businessEntityPanel)ShowBusinessEntityPanel();
    else if(TaxCost::Owns(id) && m_taxCostPanel)ShowTaxCostPanel();
    else if(id=="monthly-payroll" && m_monthlyPanel)ShowMonthlyPayrollPanel();
    else if(id=="procurement" && m_procurementPanel)ShowProcurementPanel();
    else if(id=="affiliation" && m_affiliationPanel)ShowAffiliationPanel();
    else if((id=="vehicle-purchase" || id=="vehicle-sale") && m_vehiclePanel)ShowVehicleTradePanel();
    else if(id=="capital-reduction" && m_capitalReductionPanel)ShowCapitalReductionPanel();
    else if(id=="annual-planning" && !m_resultHtml.isEmpty())
        setMinimumHeight(m_detail->minimumHeight()+20);
    m_originalHelpFooter->SetScenario(id);
    RecordRecent(id);
    if(id=="capital-assessment" && m_capitalPanel)m_capitalPanel->Amount()->setFocus(Qt::OtherFocusReason);
    else if(id=="procurement" && m_procurementPanel)m_procurementPanel->findChild<QTableWidget*>("procurementNoSaleTable")->setFocus(Qt::OtherFocusReason);
    else if(id=="affiliation" && m_affiliationPanel)m_affiliationPanel->Fields().value("gross")->setFocus(Qt::OtherFocusReason);
    else if(m_scenario->isVisible()) m_scenario->setFocus(Qt::OtherFocusReason);
    else if(id=="individual-company" && m_inputs.value("gross"))m_inputs.value("gross")->setFocus(Qt::OtherFocusReason);
    else if((id=="vehicle-purchase" || id=="vehicle-sale") && m_vehiclePanel)m_vehiclePanel->Input(id=="vehicle-sale"?1:0,"gross")->setFocus(Qt::OtherFocusReason);
    else if(id=="company-closure") {QWidget* first=m_inputs.value("cash");(first && first->isVisible()?first:m_calculate)->setFocus(Qt::OtherFocusReason);}
    else findChild<QPushButton*>("smartTaxBack")->setFocus(Qt::OtherFocusReason);
    ScrollToTop();
    emit ScenarioChanged(id);
    return true;
}

bool SmartTaxWorkspace::HasLibraryArticle(const QString& id) const
{
    if (id.startsWith("original:")) return OriginalHelp::Available(id.mid(9));
    const LibraryEntry* article=m_materialCatalog.Find(id);
    return article && m_materialCatalog.IsAvailable(*article);
}

void SmartTaxWorkspace::OpenLibraryArticle(const QString& id)
{
    if (id.startsWith("original:")) { OriginalHelp::Open(id.mid(9),this); return; }
    if(m_authorization && !m_authorization->Allows("tax-library")) {
        ShowError(QStringLiteral("财税文库权限未开通或已失效，请在“我的”中查看。"));
        return;
    }
    const LibraryEntry* article=m_materialCatalog.Find(id);
    const QString path=article?m_materialCatalog.FilePath(article->path):QString();
    if(path.isEmpty() || !QDesktopServices::openUrl(QUrl::fromLocalFile(path)))
        ShowError(QStringLiteral("文章未能打开，请检查资料包和本机 PDF 阅读器。"));
}

void SmartTaxWorkspace::SetSearchQuery(const QString& query)
{
    m_search->setText(query);
    if(!m_home->isVisible()) ShowCategories();
}

void SmartTaxWorkspace::ShowHome()
{
    ShowCategories();
}

void SmartTaxWorkspace::OpenCategory(int index)
{
    const QStringList ids=CategoryScenarios(index);
    QString target=m_categoryIndex==index ? CurrentScenario().id : ids.first();
    const QString query=m_search->text().trimmed();
    if(!query.isEmpty() && !QString::fromUtf8(categories[index].title).contains(query,Qt::CaseInsensitive)) {
        for(const QString& id:ids) {
            bool found=false;
            for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==id &&
                (scenario.title.contains(query,Qt::CaseInsensitive) || scenario.description.contains(query,Qt::CaseInsensitive))) {target=id;found=true;break;}
            if(found) break;
        }
    }
    if (target == "equity-income" || target == "dividend") {
        if (!m_authorization || m_authorization->Allows("smart-tax")) {
            RecordRecent(target);
            emit CalculatorDialogRequested(target);
        }
        return;
    }
    OpenScenario(target);
}

void SmartTaxWorkspace::ShowCategories()
{
    if(m_individualPanel)m_individualPanel->SetActive(false);
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {
        InvalidateResult();m_retirementPanel->SetActive(false);
    }
    if(CurrentScenario().id=="individual-company" && m_individualCompanyPanel)InvalidateResult();
    if(m_personalInvoicePanel)m_personalInvoicePanel->SetActive(false);
    if(!m_documentResult.isEmpty() || CurrentScenario().id=="vehicle-rental")InvalidateResult();
    if(m_affiliationPanel)m_affiliationPanel->SetActive(false);
    if(m_loanPanel)m_loanPanel->SetActive(false);
    if(m_businessEntityPanel){m_businessEntityPanel->SetActive(false);m_businessEntityPanel->RestoreHost();}
    if(m_taxCostPanel)m_taxCostPanel->SetActive(false);
    if(m_vehiclePanel)m_vehiclePanel->SetActive(false);
    if(m_monthlyPanel)m_monthlyPanel->SetActive(false);
    if(m_capitalReductionPanel)m_capitalReductionPanel->SetActive(false);
    setMinimumHeight(0);
    m_originalHelpFooter->hide();
    m_detail->hide(); m_home->show(); FilterCategories();
    emit ScenarioChanged(QString());
    QWidget* target=m_categoryIndex>=0 && !m_categoryButtons[m_categoryIndex]->isHidden()
        ? static_cast<QWidget*>(m_categoryButtons[m_categoryIndex]) : static_cast<QWidget*>(m_search);
    target->setFocus(Qt::OtherFocusReason);
    QTimer::singleShot(0,this,[this,target](){
        if(m_home->isVisible() && target->isVisible())
            if(QScrollArea* scroll=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr))
                scroll->verticalScrollBar()->setValue(m_homeScrollPosition);
    });
}

void SmartTaxWorkspace::ScrollToTop()
{
    QTimer::singleShot(0,this,[this](){
        if(m_capitalPanel && m_detail->isVisible() && CurrentScenario().id=="capital-assessment") {
            for(QWidget* widget=parentWidget();widget;widget=widget->parentWidget())
                if(auto scroll=qobject_cast<QScrollArea*>(widget)) {
                    scroll->verticalScrollBar()->setValue(0);
                    scroll->horizontalScrollBar()->setValue(0);
                }
        } else if(auto scroll=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr))
            scroll->verticalScrollBar()->setValue(0);
    });
}

void SmartTaxWorkspace::SetDisplayScale(qreal factor)
{
    m_displayScale=qBound(qreal(1),factor,qreal(1.5));
    for(auto* button:m_categoryButtons)static_cast<CategoryButton*>(button)->SetDisplayScale(m_displayScale);
    m_categoryGrid->setFixedWidth(qRound(872*m_displayScale));
    FilterCategories();updateGeometry();
}

void SmartTaxWorkspace::FilterCategories()
{
    // QGridLayout retains its previous row count after reflow. Recreate it so a
    // narrow first paint cannot leave empty rows above the four-column catalog.
    delete m_grid;
    m_grid=new QGridLayout(m_categoryGrid);
    m_grid->setContentsMargins(0,0,0,0);
    m_grid->setHorizontalSpacing(qRound(24*m_displayScale));
    m_grid->setVerticalSpacing(qRound(27*m_displayScale));
    // Keep the reference catalog's four columns at every desktop density.
    // A smaller work area scrolls the existing canvas instead of stretching
    // the recorded card artwork across two wide columns.
    m_gridColumns=4;
    for(int i=0;i<4;++i) m_grid->setColumnStretch(i,i<m_gridColumns?1:0);
    const QString query=m_search->text().trimmed();
    int shown=0;
    m_displayOrder.clear();
    for(QLabel* title:m_groupTitles) title->hide();
    for(int index=0;index<categoryCount;++index) {
        QPushButton* button=m_categoryButtons[index];
        const bool matches=query.isEmpty() || button->text().contains(query,Qt::CaseInsensitive) ||
            button->property("searchCorpus").toString().contains(query,Qt::CaseInsensitive);
        button->setVisible(matches);
        if(!matches) continue;
        m_grid->addWidget(button,shown/m_gridColumns,shown%m_gridColumns);
        m_displayOrder<<index;
        ++shown;
    }
    m_catalogStatus->setText(shown?QStringLiteral("共 %1 类业务场景，选择后填写参数进行测算。").arg(shown):
        m_activeGroup==-2?QStringLiteral("还没有收藏的场景。可在场景卡片上点击“收藏”。"):
        QStringLiteral("没有找到对应业务，请换个关键词或清除筛选。"));
    m_categoryGrid->setVisible(shown>0);
    m_catalogStatus->setVisible(shown==0);
}

void SmartTaxWorkspace::ToggleFavorite(int index)
{
    const QString id=CategoryScenarios(index).first();
    if(m_favorites.contains(id)) m_favorites.removeAll(id);
    else m_favorites<<id;
    if(!QCoreApplication::organizationName().isEmpty() && !QCoreApplication::applicationName().isEmpty()) {
        QSettings settings;
        settings.setValue("ui/smart-tax/favorites",m_favorites);
    }
    QToolButton* favorite=static_cast<CategoryButton*>(m_categoryButtons[index])->favoriteButton();
    favorite->setChecked(m_favorites.contains(id));
    favorite->setText(favorite->isChecked()?QStringLiteral("已收藏"):QStringLiteral("收藏"));
    FilterCategories();
}

void SmartTaxWorkspace::RecordRecent(const QString& id)
{
    if(!m_trackRecent) return;
    bool known=false;
    for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==id) {known=true;break;}
    if(!known) return;
    for(int i=m_recentRecords.size()-1;i>=0;--i)
        if(m_recentRecords[i].section('|',0,0)==id) m_recentRecords.removeAt(i);
    m_recentRecords.prepend(id+"|"+QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    while(m_recentRecords.size()>8) m_recentRecords.removeLast();
    if(!QCoreApplication::organizationName().isEmpty() && !QCoreApplication::applicationName().isEmpty()) {
        QSettings settings;
        settings.setValue("ui/smart-tax/recent",m_recentRecords);
    }
    RefreshRecent();
}

void SmartTaxWorkspace::RefreshRecent()
{
    while(QLayoutItem* item=m_recentLinks->takeAt(0)) {
        if(item->widget() && item->widget()!=m_recentEmpty) item->widget()->deleteLater();
        delete item;
    }
    int shown=0;
    for(const QString& record:m_recentRecords) {
        const QString id=record.section('|',0,0);
        for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==id) {
            QPushButton* recent=new QPushButton(scenario.title,m_home);
            recent->setObjectName("smartTaxRecentLink");
            recent->setToolTip(QStringLiteral("最近使用：")+scenario.title);
            m_recentLinks->addWidget(recent);
            connect(recent,&QPushButton::clicked,this,[this,id](){
                if(id=="equity-income" || id=="dividend") {
                    if(!m_authorization || m_authorization->Allows("smart-tax")) {
                        RecordRecent(id); emit CalculatorDialogRequested(id);
                    }
                } else OpenScenario(id);
            });
            ++shown;
            break;
        }
        if(shown==4) break;
    }
    m_recentEmpty->setVisible(shown==0);
    if(shown==0) m_recentLinks->addWidget(m_recentEmpty);
    m_recentLinks->addStretch();
}

bool SmartTaxWorkspace::IsSampleScenario(const QString& id) const
{
    return id=="invoice-uplift" || id=="annual-planning";
}

QVariantMap SmartTaxWorkspace::CaptureDraft(const QString& id) const
{
    if(RetirementUi::IsScenario(id) && m_retirementPanel)return m_retirementPanel->Draft();
    QVariantMap draft;
    if(id.isEmpty()) return draft;
    if(id=="bonus-planning" && m_bonusPanel)return m_bonusPanel->Draft();
    draft.insert("_unit",int(m_currentUnit));
    if(id=="invoice-uplift")if(auto input=m_inputs.value("burden"))
        draft.insert("_invoiceVatIndustry",input->property("invoiceVatIndustry"));
    if(id=="property-rental")if(auto panel=findChild<QWidget*>("propertyRentalPanel"))
        draft.insert("_leaseMonths",static_cast<PropertyRentalPanel*>(panel)->LeaseMonths());
    if(id=="severance")if(auto panel=findChild<QWidget*>("severancePanel"))
        draft.insert("_severanceRegion",static_cast<SeveranceUi::Panel*>(panel)->RegionIndex());
    for(const SmartTaxScenario& scenario:m_scenarios) if(scenario.id==id)
        for(const SmartTaxField& field:scenario.fields) {
            QWidget* input=m_inputs.value(field.id);
            if(QComboBox* combo=qobject_cast<QComboBox*>(input)) draft.insert(field.id,combo->currentData().toDouble());
            else if(QDateEdit* date=qobject_cast<QDateEdit*>(input)) draft.insert(field.id,date->date());
            else if(QLineEdit* edit=qobject_cast<QLineEdit*>(input)) draft.insert(field.id,edit->text());
        }
    if(m_records) {
        QVariantList rows;
        QList<SmartTaxField> columns;
        for(const SmartTaxScenario& scenario:m_scenarios)
            if(scenario.id==id) {columns=scenario.recordColumns;break;}
        for(int row=0;row<m_records->rowCount();++row) {
            QVariantMap values;
            for(int col=0;col<columns.size();++col) {
                if(QComboBox* choice=qobject_cast<QComboBox*>(m_records->cellWidget(row,col)))
                    values.insert(columns[col].id,choice->currentData());
                else if(QTableWidgetItem* item=m_records->item(row,col))
                    values.insert(columns[col].id,item->text());
            }
            if(QTableWidgetItem* name=m_records->item(row,columns.size()))
                values.insert("_name",name->text());
            rows.append(values);
        }
        draft.insert("_records",rows);
        if(id=="people-planning" && m_peopleSync)
            draft.insert("_peopleSync",m_peopleSync->isChecked());
    }
    if(id=="vat-sales" || id=="vat-credit") {
        const QString alternate=id=="vat-sales"?QStringLiteral("sales"):QStringLiteral("credit");
        if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(alternate)))
            draft.insert(alternate,edit->text());
        if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value("creditBase")))
            draft.insert("creditBase",edit->text());
        if(QLineEdit* burden=qobject_cast<QLineEdit*>(m_inputs.value("burden")))
            draft.insert("_taxBurdenIndustryIndex",burden->property("taxBurdenIndustryIndex"));
    }
    if(m_shareholders) {
        QVariantList owners;
        for(int row=0;row<m_shareholders->rowCount();++row) {
            QVariantMap owner;
            owner.insert("type",qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->currentIndex());
            owner.insert("share",qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1))->text());
            owner.insert("role",qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,2))->currentIndex());
            owner.insert("slot",qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->property("slotIndex"));
            owners.append(owner);
        }
        draft.insert("_shareholders",owners);
        draft.insert("_confirmed",m_ownershipConfirmed && m_ownershipConfirmed->isChecked());
    }
    return draft;
}

QVariantMap SmartTaxWorkspace::DefaultSampleDraft(const SmartTaxScenario& scenario) const
{
    QVariantMap draft;
    draft.insert("_unit",int(SmartTaxRequest::Yuan));
    for(const SmartTaxField& field:scenario.fields) {
        if(field.kind==SmartTaxField::Choice || (scenario.id=="annual-planning" && field.id=="months")) draft.insert(field.id,field.defaultValue);
        else if(field.kind==SmartTaxField::Date) {
            const int value=int(field.defaultValue);
            draft.insert(field.id,QDate(value/10000,value/100%100,value%100));
        } else draft.insert(field.id,field.hasDefault ?
            (field.kind==SmartTaxField::Money?QString::number(field.defaultValue,'f',2):QString::number(field.defaultValue,'g',12)):QString());
    }
    // The recorded legacy dialogs show saved entry values. Reproduce those
    // initial screens in the two samples without changing engine defaults.
    if(scenario.id=="invoice-uplift") {
        draft.insert("incomeRate",5.0);
        draft.insert("general",0.0);
        draft.insert("gross",QString());
        draft.insert("invoiceType",0.0);
        draft.insert("region",1.0);
        draft.insert("burden",QStringLiteral("15"));
        draft.insert("supplierUplift",QStringLiteral("5"));
    } else if(scenario.id=="annual-planning") {
        draft.insert("gross",QString());
        draft.insert("social",QString());
        draft.insert("fund",QString());
        draft.insert("special",QStringLiteral("3000"));
    }
    return draft;
}

void SmartTaxWorkspace::RestoreDraft(const QString& id, bool invoiceTypeOnly)
{
    QVariantMap draft=m_drafts.value(id);
    if(id=="invoice-uplift" && draft.value("_unit").toInt()==int(SmartTaxRequest::TenThousandYuan)) {
        bool valid=false;const double value=draft.value("gross").toString().toDouble(&valid);
        if(valid)draft["gross"]=QString::number(value*10000.0,'f',2);
        draft["_unit"]=int(SmartTaxRequest::Yuan);m_drafts[id]=draft;
    }
    if(draft.isEmpty()) return;
    if(id=="bonus-planning" && m_bonusPanel) {
        if(!invoiceTypeOnly)m_bonusPanel->Restore(draft);
        return;
    }
    for(auto it=draft.constBegin();it!=draft.constEnd();++it) {
        if(it.key().startsWith('_') || (it.key()=="invoiceType")!=invoiceTypeOnly) continue;
        QWidget* input=m_inputs.value(it.key());
        if(!input) continue;
        const QSignalBlocker blocker(input);
        if(QComboBox* combo=qobject_cast<QComboBox*>(input)) {
            const int index=combo->findData(it.value().toDouble());
            if(index>=0) combo->setCurrentIndex(index);
            if(QWidget* cell=m_fieldCells.value(it.key())) {
                const QList<QRadioButton*> radios=cell->findChildren<QRadioButton*>();
                for(QRadioButton* radio:radios)
                    radio->setChecked(radio->objectName()=="sampleChoice_"+it.key()+"_"+QString::number(combo->currentData().toInt()));
                if(it.key()=="linked") {
                    QCheckBox* social=cell->findChild<QCheckBox*>("sampleLinkedSocial");
                    QCheckBox* both=cell->findChild<QCheckBox*>("sampleLinkedBoth");
                    if(social && both) {
                        const QSignalBlocker blockSocial(social),blockBoth(both);
                        social->setChecked(combo->currentData().toInt()==1);
                        both->setChecked(combo->currentData().toInt()==2);
                    }
                }
            }
        } else if(QDateEdit* date=qobject_cast<QDateEdit*>(input)) date->setDate(it.value().toDate());
        else if(QLineEdit* edit=qobject_cast<QLineEdit*>(input)) edit->setText(it.value().toString());
    }
    if((id=="vat-sales" || id=="vat-credit") && !invoiceTypeOnly) {
        if(QLineEdit* burden=qobject_cast<QLineEdit*>(m_inputs.value("burden"))) {
            const int index=draft.value("_taxBurdenIndustryIndex",-1).toInt();
            const QVector<TaxBurdenUi::IndustryRate> rates=TaxBurdenUi::IndustryRates();
            bool valid=index>=0 && index<rates.size();
            if(valid) {
                bool parsed=false;const double value=burden->text().toDouble(&parsed);
                valid=parsed && qAbs(value-rates[index].rate)<0.0000001;
            }
            burden->setProperty("taxBurdenIndustryIndex",valid?index:-1);
            if(auto button=findChild<QToolButton*>("taxBurdenIndustryReference"))
                button->setToolTip(valid?QStringLiteral("已选择：%1（历史参考值）").arg(rates[index].industry):
                    QStringLiteral("选择行业增值税税负率历史参考值"));
        }
    }
    if(id=="invoice-uplift" && !invoiceTypeOnly)if(auto input=m_inputs.value("burden"))
        input->setProperty("invoiceVatIndustry",draft.value("_invoiceVatIndustry",-1));
    if(id=="severance" && !invoiceTypeOnly)if(auto widget=findChild<QWidget*>("severancePanel")) {
        auto panel=static_cast<SeveranceUi::Panel*>(widget);
        panel->RestoreRegion(draft.value("_severanceRegion",panel->RegionIndex()).toInt());
        panel->SetDeparture(qobject_cast<QComboBox*>(m_inputs.value("departure"))->currentData().toInt());
    }
    if(id=="income-forms") {
        auto option=qobject_cast<QComboBox*>(m_inputs.value("extraSocial"));
        auto check=m_resultCards->findChild<QCheckBox*>("smartTaxExtraSocialCheckbox");
        if(option && check) {
            const QSignalBlocker blocker(check);
            check->setChecked(option->currentData().toInt()==1);
        }
    }
}

void SmartTaxWorkspace::RestoreTableDraft(const QString& id)
{
    const QVariantMap draft=m_drafts.value(id);
    if(id=="batch-planning" && m_records && draft.contains("_records")) {
        {const QSignalBlocker blocker(m_records);m_records->setRowCount(0);
            const auto columns=CurrentScenario().recordColumns;
            for(const QVariant& rowValue:draft.value("_records").toList()) {
                if(m_records->rowCount()>=SmartTaxEngine::RecordLimit(id))break;
                AddRecord();const int row=m_records->rowCount()-1;const auto values=rowValue.toMap();
                for(int col=0;col<columns.size();++col)m_records->item(row,col)->setText(values.value(columns[col].id).toString());
                m_records->item(row,4)->setText(values.value("_name").toString());
                m_records->item(row,4)->setToolTip(values.value("_name").toString());
            }
        }
        RefreshRecordPage();return;
    }
    if(id=="people-planning" && m_peopleSync && draft.contains("_peopleSync")) {
        const QSignalBlocker blocker(m_peopleSync);
        m_peopleSync->setChecked(draft.value("_peopleSync").toBool());
    }
    if(m_records && draft.contains("_records")) {
        const QVariantList rows=draft.value("_records").toList();
        const auto columns=CurrentScenario().recordColumns;
        m_records->setRowCount(0);
        for(const QVariant& rowValue:rows) {
            AddRecord();
            const int row=m_records->rowCount()-1;
            const QVariantMap values=rowValue.toMap();
            for(int col=0;col<columns.size();++col) {
                const QVariant value=values.value(columns[col].id);
                if(QComboBox* choice=qobject_cast<QComboBox*>(m_records->cellWidget(row,col)))
                    choice->setCurrentIndex(choice->findData(value.toDouble()));
                else if(QTableWidgetItem* item=m_records->item(row,col))
                    item->setText(value.toString());
            }
            if(QTableWidgetItem* name=m_records->item(row,columns.size()))
                name->setText(values.value("_name").toString());
        }
    }
    if(id=="people-planning" && m_peopleSync && m_peopleSync->isChecked()) {
        if(m_records && m_records->rowCount()==0) AddRecord();
        SyncPeopleDeductions();
    }
    if(m_shareholders && draft.contains("_shareholders")) {
        const QVariantList owners=draft.value("_shareholders").toList();
        m_shareholders->setRowCount(0);
        for(const QVariant& ownerValue:owners) {
            AddShareholder();
            const int row=m_shareholders->rowCount()-1;
            const QVariantMap owner=ownerValue.toMap();
            qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->setCurrentIndex(owner.value("type").toInt());
            qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1))->setText(owner.value("share").toString());
            qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,2))->setCurrentIndex(owner.value("role").toInt());
            const int slot=owner.value("slot",row).toInt();
            if(slot>=0 && slot<m_equitySlots.size() && (EquityRowForSlot(slot)<0 || EquityRowForSlot(slot)==row))
                m_shareholders->cellWidget(row,0)->setProperty("slotIndex",slot);
        }
        UpdateShareholderRoles();
        RefreshEquityBoard();
    }
}

void SmartTaxWorkspace::FitDocumentPageHeight()
{
    // A fixed-height splitter child may extend beyond the workspace on small
    // displays. Propagate its size to the scroll area that the customer uses.
    m_body->setMinimumHeight(m_body->widget(0)->minimumHeight()+m_body->widget(1)->minimumHeight()+m_body->handleWidth());
    m_detail->layout()->invalidate();
    m_detail->setMinimumHeight(m_detail->layout()->totalMinimumSize().height());
    const auto margins=layout()->contentsMargins();
    setMinimumHeight(m_detail->minimumHeight()+margins.top()+margins.bottom());
}

void SmartTaxWorkspace::UpdateInvoiceUpliftGeometry()
{
    m_body->setOrientation(Qt::Vertical);m_body->setHandleWidth(15);
    m_body->setMaximumHeight(QWIDGETSIZE_MAX);
    if(m_bodyLineLayout)m_bodyLineLayout->setAlignment(m_body,Qt::Alignment());
    if(auto layout=qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout()))layout->setSpacing(20);
    m_formScroll->setMinimumHeight(0);m_formScroll->setMaximumHeight(QWIDGETSIZE_MAX);
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_form->invalidate();m_form->activate();
    const int inputHeight=m_inputForm->sizeHint().height()+m_actionRowHost->sizeHint().height()+20;
    m_body->widget(0)->setFixedHeight(inputHeight);
    m_body->widget(1)->setMinimumHeight(180);m_body->widget(1)->setMaximumHeight(QWIDGETSIZE_MAX);
    FitDocumentPageHeight();
    m_body->setStretchFactor(0,0);m_body->setStretchFactor(1,1);m_body->setSizes({inputHeight,1});
    m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_actionGap->setFixedWidth(223);
    m_actionLead->setFixedWidth(qMax(0,(m_actionRowHost->width()-481)/2));
}

void SmartTaxWorkspace::OpenInvoiceUpliftVat()
{
    if(CurrentScenario().id!="invoice-uplift" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    auto type=qobject_cast<QComboBox*>(m_inputs.value("general"));
    QPointer<QLineEdit> input=qobject_cast<QLineEdit*>(m_inputs.value("burden"));
    if(!type || type->currentData().toInt()!=1 || !input)return;
    const auto revision=m_revision;
    TaxBurdenUi::IndustryDialog dialog(input->property("invoiceVatIndustry").toInt(),this);
    if(dialog.exec()!=QDialog::Accepted)return;
    const int index=dialog.SelectedIndex();const auto rates=TaxBurdenUi::IndustryRates();
    if(!input || CurrentScenario().id!="invoice-uplift" || revision!=m_revision ||
        index<0 || index>=rates.size() || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    input->setText(QString::number(rates.at(index).rate,'g',12));
    input->setProperty("invoiceVatIndustry",index);
    Invalidate();
}

void SmartTaxWorkspace::OpenInvoiceUpliftMargin()
{
    if(CurrentScenario().id!="invoice-uplift" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    auto type=qobject_cast<QComboBox*>(m_inputs.value("general"));
    QPointer<QLineEdit> input=qobject_cast<QLineEdit*>(m_inputs.value("burden"));
    if(!type || type->currentData().toInt()!=0 || !input)return;
    const auto revision=m_revision;
    InvoiceUpliftUi::MarginDialog dialog(input->text(),this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(!input || CurrentScenario().id!="invoice-uplift" || revision!=m_revision ||
        (m_authorization && !m_authorization->Allows("smart-tax")))return;
    if(!dialog.SelectedPercent().isEmpty())input->setText(dialog.SelectedPercent());
}

// Read the effective stylesheet's contents rectangle: maximized readability
// scales the padding as well as the font, independently of the screen DPR.
static int ActionTextWidth(QPushButton* button)
{
    button->ensurePolished();
    QStyleOptionButton option;
    option.initFrom(button);option.rect=QRect(0,0,1024,128);option.text=button->text();
    const QRect content=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
    const int padding=option.rect.width()-content.width();
    return qMax(button->sizeHint().width(),button->fontMetrics().width(button->text())+padding+4);
}

// All four VAT actions use their effective styled contents area. Preserve each
// original Chinese label when a large font requires a line break.
static void FitVatButton(QPushButton* button, int available, int preferred)
{
    button->ensurePolished();
    QStyleOptionButton option;
    option.initFrom(button);
    option.rect=QRect(0,0,1024,128);
    const QRect content=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
    const auto metrics=button->fontMetrics();
    const QString label=button->text().remove('\n');
    const int horizontal=option.rect.width()-content.width()+4;
    const int vertical=option.rect.height()-content.height()+4;
    const int width=qMin(available,qMax(preferred,horizontal+metrics.width(label)));
    const int textWidth=qMax(1,width-horizontal);
    QStringList lines;
    QString line;
    for(const QChar ch:label) {
        if(!line.isEmpty() && metrics.width(line+ch)>textWidth) {
            lines.append(line);
            line.clear();
        }
        line+=ch;
    }
    lines.append(line);
    const QString shown=lines.join('\n');
    if(button->text()!=shown)button->setText(shown);
    button->setFixedWidth(width);
    const auto base=button->property("vatOriginalHeight").toSize();
    button->setMinimumHeight(qMax(base.width(),vertical+metrics.lineSpacing()*lines.size()));
}

// A section changes height when buttons wrap or stack. Qt queues layout
// requests; keep the old pixels until these sections have their new geometry.
void SmartTaxWorkspace::QueueVatLayoutPaint()
{
    if(m_vatPaintQueued || !m_formScroll->viewport()->updatesEnabled())return;
    m_vatPaintQueued=true;
    auto viewport=m_formScroll->viewport();
    viewport->setUpdatesEnabled(false);
    QTimer::singleShot(0,this,[this,viewport] {
        if(m_vatSecondaryRow && m_dualCalculate) {
            for(auto button:{m_calculate,m_dualCalculate}) {
                for(auto w=button->parentWidget();w && w!=viewport;w=w->parentWidget())
                    if(w->layout())w->layout()->activate();
            }
            for(auto w=m_formScroll->parentWidget();w && w!=this;w=w->parentWidget())
                if(w->layout())w->layout()->activate();
        }
        // Parent sections receive the child layouts' height changes in the next turn.
        QTimer::singleShot(0,this,[this,viewport] {
            m_vatPaintQueued=false;
            viewport->setUpdatesEnabled(true);
        });
    });
}

void SmartTaxWorkspace::FitVatActions(int viewportWidth)
{
    if(!m_vatSecondaryRow || !m_vatSecondaryClear || m_fittingVat)return;
    QScopedValueRollback<bool> guard(m_fittingVat,true);
    QueueVatLayoutPaint();
    const int available=qMax(1,viewportWidth-4);
    FitVatButton(m_calculate,available,302);
    FitVatButton(m_dualCalculate,available,302);
    FitVatButton(m_clearResult,available,100);
    FitVatButton(m_vatSecondaryClear,available,100);
    const int calculateWidth=qMax(m_calculate->width(),m_dualCalculate->width());
    const int clearWidth=qMax(m_clearResult->width(),m_vatSecondaryClear->width());
    const bool stack=available<calculateWidth+clearWidth+12;
    const bool indented=available>=126+calculateWidth+130+clearWidth+8;
    auto primary=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());
    for(auto row:{primary,m_vatSecondaryRow}) {
        row->setDirection(stack?QBoxLayout::TopToBottom:QBoxLayout::LeftToRight);
        row->setSpacing(indented?(row==primary?2:130):4);
    }
    m_actionLead->setVisible(indented);
    m_actionGap->setVisible(indented);
    m_vatSecondaryRow->setContentsMargins(indented?126:0,0,0,0);
    primary->setAlignment(m_calculate,Qt::AlignLeft);
    primary->setAlignment(m_clearResult,Qt::AlignLeft);
    m_vatSecondaryRow->setAlignment(m_dualCalculate,Qt::AlignLeft);
    m_vatSecondaryRow->setAlignment(m_vatSecondaryClear,Qt::AlignLeft);
}

void SmartTaxWorkspace::UpdateBodyLayout()
{
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel)return;
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel) {
        m_invoiceTaxPanel->FitResult();return;
    }
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {
        m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();m_retirementPanel->Refit();
        m_detail->setMinimumHeight(0);setMinimumHeight(0);return;
    }
    if(CurrentScenario().id=="capital-assessment" && m_capitalPanel)return;
    if(CurrentScenario().id=="property-rental") {
        m_body->setOrientation(Qt::Vertical);m_body->setHandleWidth(4);
        m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(0)->setFixedHeight(285);
        m_body->widget(1)->setMinimumHeight(200);m_body->widget(1)->setMaximumHeight(QWIDGETSIZE_MAX);
        FitDocumentPageHeight();
        m_body->setStretchFactor(0,0);m_body->setStretchFactor(1,1);m_body->setSizes({285,1000});
        m_result->document()->setTextWidth(m_result->viewport()->width());
        m_result->setProperty("propertyRentalCompleteContentFits",m_result->document()->size().height()<=m_result->viewport()->height());
        return;
    }
    if(PersonalInvoicePanel::Handles(CurrentScenario().id) && m_personalInvoicePanel) {
        if(m_detail->isVisible())ShowPersonalInvoicePanel();
        return;
    }
    if(CurrentScenario().id=="vehicle-rental" && m_vehicleRentalPanel) {
        m_body->setOrientation(Qt::Vertical);m_body->setHandleWidth(0);
        m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(0)->setFixedHeight(270);
        m_body->widget(1)->setMinimumHeight(180);m_body->widget(1)->setMaximumHeight(QWIDGETSIZE_MAX);
        FitDocumentPageHeight();
        m_body->setStretchFactor(0,0);m_body->setStretchFactor(1,1);
        m_body->setSizes({270,qMax(180,m_body->height()-270)});
        m_resultSpacer->hide();return;
    }
    if(CurrentScenario().id=="affiliation" && m_affiliationPanel)return;
    if(CurrentScenario().id=="loan-personal" || CurrentScenario().id=="loan-corporate")return;
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel){m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();m_detail->setMinimumHeight(0);setMinimumHeight(0);return;}
    if((CurrentScenario().id=="vehicle-purchase" || CurrentScenario().id=="vehicle-sale") && m_vehiclePanel)return;
    if(CurrentScenario().id=="salary" && m_salaryPanel)return;
    if(CurrentScenario().id=="procurement" && m_procurementPanel)return;
    if(!m_body) return;
    if(CurrentScenario().id=="invoice-uplift") {UpdateInvoiceUpliftGeometry();return;}
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel) {
        m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
        m_detail->setMinimumHeight(0);setMinimumHeight(0);return;
    }
    if(CurrentScenario().id=="boss-income") {UpdateBossIncomeResultGeometry();return;}
    if(CurrentScenario().id=="internet-labor") {
        m_body->setOrientation(Qt::Vertical);
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(0)->setMinimumHeight(0);m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->setMinimumHeight(0);m_body->widget(1)->setMaximumHeight(QWIDGETSIZE_MAX);
        if(m_bodyLineLayout)m_bodyLineLayout->setAlignment(m_body,Qt::Alignment());
        m_bodyLead->hide();m_bodyTrail->hide();
        UpdateInternetLaborResultGeometry();return;
    }
    if(CurrentScenario().id=="people-planning") {
        if(m_bodyLineLayout)m_bodyLineLayout->setAlignment(m_body,Qt::Alignment());
        m_body->setOrientation(Qt::Vertical);
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(0)->setMinimumHeight(0);
        m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->hide();m_body->setHandleWidth(0);m_body->setSizes({1,0});
        if(QVBoxLayout* layout=qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout())) {
            layout->setContentsMargins(10,8,10,8);layout->setSpacing(6);
        }
        m_detail->setMinimumHeight(0);setMinimumHeight(0);
        UpdatePeopleResultGeometry();
        return;
    }
    if(CurrentScenario().id=="severance") {
        m_body->setOrientation(Qt::Vertical);m_body->setHandleWidth(0);
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_detail->setMinimumHeight(0);setMinimumHeight(0);
        m_body->widget(0)->setFixedHeight(430);
        m_body->widget(1)->setMinimumHeight(180);m_body->widget(1)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->setStretchFactor(0,0);m_body->setStretchFactor(1,1);
        m_body->setSizes({430,1});
        m_actionLead->setFixedWidth(qMax(0,(m_actionRowHost->width()-470)/2));
        if(auto panel=findChild<QWidget*>("severancePanel"))static_cast<SeveranceUi::Panel*>(panel)->Refit();
        UpdateSeveranceResultGeometry();return;
    }
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel) {
        m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
        m_detail->setMinimumHeight(0);setMinimumHeight(0);return;
    }
    const bool sample=IsSampleScenario(CurrentScenario().id);
    if(CurrentScenario().id=="bonus-planning" && m_bonusPanel) {
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(0)->setMinimumHeight(m_bonusPanel->minimumSizeHint().height());
        m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->hide();m_body->setHandleWidth(0);m_body->setSizes({1,0});
        m_detail->setMinimumHeight(0);setMinimumHeight(0);return;
    }
    const bool annual=CurrentScenario().id=="annual-planning";
    if(m_bodyLineLayout)m_bodyLineLayout->setAlignment(m_body,
        annual && !m_resultHtml.isEmpty()?Qt::AlignTop:Qt::Alignment());
    const bool sixModes=CurrentScenario().id=="intermediary";
    const bool fourForms=CurrentScenario().id=="income-forms";
    const bool multiSource=CurrentScenario().id=="multi-source-income";
    const bool propertySale=CurrentScenario().id=="property-sale";
    const bool dualVat=CurrentScenario().id=="vat-sales" || CurrentScenario().id=="vat-credit";
    const bool records=!CurrentScenario().recordColumns.isEmpty();
    const int fields=CurrentScenario().fields.size();
    const bool longForm=!sample && !sixModes && !fourForms && !records && fields>=10 &&
        CurrentScenario().id!="equity-structure";
    const bool smallForm=!sample && !sixModes && !fourForms && CurrentScenario().fields.size()<=6 &&
        !records && CurrentScenario().id!="equity-structure";
    if(m_body->orientation()!=Qt::Vertical) m_body->setOrientation(Qt::Vertical);
    if(!sixModes && (!annual || m_resultHtml.isEmpty())) {
        m_body->setMinimumHeight(0);
        m_detail->setMinimumHeight(0);
        setMinimumHeight(0);
    }
    m_body->setMaximumHeight(annual && !m_resultHtml.isEmpty()?
        m_body->widget(0)->maximumHeight()+m_result->minimumHeight()+76:QWIDGETSIZE_MAX);
    if(CurrentScenario().id=="salary-raise" && m_salaryRaisePanel) {
        m_body->widget(0)->setMinimumHeight(0);m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->setMinimumHeight(0);m_body->widget(1)->hide();
        m_body->setHandleWidth(0);m_body->setSizes({1,0});
        m_salaryRaisePanel->FitResult();return;
    }
    if(CurrentScenario().id=="individual-company" && m_individualCompanyPanel) {
        m_body->widget(0)->setMinimumHeight(0);m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->setMinimumHeight(0);m_body->widget(1)->hide();
        m_body->setHandleWidth(0);m_body->setSizes({1,0});
        m_individualCompanyPanel->FitResult();return;
    }
    if(CurrentScenario().id=="batch-planning") {
        m_body->widget(0)->setMinimumHeight(0);m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->setMinimumHeight(0);m_body->widget(1)->hide();
        m_body->setHandleWidth(0);m_body->setSizes({1,0});return;
    }
    const QString scene=CurrentScenario().id;
    if(scene=="company-closure" || scene=="equity-structure" || scene=="business-income" || scene=="corporate-income") {
        const int normal=scene=="company-closure"?180:scene=="equity-structure"?120:150;
        m_calculate->setFixedWidth(qMax(normal,ActionTextWidth(m_calculate)));
        m_clearResult->setFixedWidth(qMax(normal,ActionTextWidth(m_clearResult)));
    }
    if(scene=="company-closure") {
        m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_body->widget(0)->setMinimumHeight(0);m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->hide();m_body->setHandleWidth(0);m_body->setSizes({1,0});return;
    }
    if(dualVat) {
        // Keep both invoice sections reachable inside the available viewport.
        const int margin=qBound(0,(m_detail->width()-820)/2,99);
        m_bodyLead->setFixedWidth(margin);m_bodyTrail->setFixedWidth(margin);
        m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_body->widget(0)->setMinimumHeight(0);
        m_body->widget(0)->setMaximumHeight(QWIDGETSIZE_MAX);
        m_body->widget(1)->hide();
        m_body->setHandleWidth(0);
        m_body->setSizes({1,0});
        FitVatActions(m_formScroll->viewport()->width());
        return;
    }
    m_body->widget(0)->setMinimumHeight(CurrentScenario().id=="salary"?300:
        records || CurrentScenario().id=="equity-structure"?475:sixModes?117:fourForms?130:multiSource?0:propertySale?270:longForm?465:
        smallForm?365:!sample && fields>=7?405:sample?165:195);
    m_body->widget(0)->setMaximumHeight(CurrentScenario().id=="salary"?300:
        annual?248:sample?310:sixModes?117:fourForms?130:multiSource?QWIDGETSIZE_MAX:propertySale?270:QWIDGETSIZE_MAX);
    m_body->widget(1)->setMinimumHeight(records?145:sixModes?365:fourForms?365:longForm?160:annual?155:sample?180:205);
    m_body->widget(1)->setMaximumHeight(annual && !m_resultHtml.isEmpty()?
        m_result->minimumHeight()+72:QWIDGETSIZE_MAX);
    m_resultSpacer->setVisible(annual && m_resultHtml.isEmpty());
    m_body->setStretchFactor(0,sixModes || fourForms?1:annual?3:2);
    m_body->setStretchFactor(1,sixModes || fourForms?2:1);
    if(sample) m_body->setSizes({annual?248:310,1});
    else if(sixModes) {
        FitDocumentPageHeight();
        m_body->setSizes({117,1});
    }
    else if(fourForms) m_body->setSizes({130,1});
    else if(multiSource) m_body->setSizes({320,1});
    else if(propertySale) m_body->setSizes({270,1});
    else if(records) m_body->setSizes({490,155});

    const QString& id=scene;
    if(id=="equity-structure")m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    if(id=="bonus" || id=="salary-bonus" || id=="allocation" || id=="business-income" || id=="corporate-income")
        FitDocumentPageHeight();
}

void SmartTaxWorkspace::ClearFieldErrors()
{
    if(CurrentScenario().id=="salary-raise")for(QWidget* input:m_inputs) {
        input->setProperty("inputError",false);
        input->style()->unpolish(input);input->style()->polish(input);
    }
    for(auto it=m_fieldErrors.begin();it!=m_fieldErrors.end();++it) {
        it.value()->hide();
        if(QWidget* input=m_inputs.value(it.key())) {
            input->setProperty("inputError",false);
            input->style()->unpolish(input);
            input->style()->polish(input);
        }
    }
}

void SmartTaxWorkspace::hideEvent(QHideEvent* event)
{
    // Module navigation preserves the form, so ChangeScenario is not involved.
    // A hide/show ABA must still reject the reply queued before the hide.
    CancelAnnualPreview();
    QWidget::hideEvent(event);
}

void SmartTaxWorkspace::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if(m_resultHtml.isEmpty())QueueAnnualPreview();
}

void SmartTaxWorkspace::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if(m_home->isVisible()) QTimer::singleShot(0,this,[this](){FilterCategories();});
    if(m_detail->isVisible()) QTimer::singleShot(0,this,[this](){
        UpdateBodyLayout();
        if(CurrentScenario().id=="internet-labor")UpdateInternetLaborResultGeometry();
        if(CurrentScenario().id=="annual-planning" && !m_resultHtml.isEmpty())
            UpdateAnnualResultGeometry();
        if(CurrentScenario().id=="multi-source-income")UpdateMultiSourceResultGeometry();
        if(CurrentScenario().id=="income-forms" && !m_resultHtml.isEmpty())
            UpdateIncomeFormsResultGeometry();
        if(CurrentScenario().id=="intermediary" && !m_resultHtml.isEmpty())
            UpdateIntermediaryResultGeometry();
    });
}

bool SmartTaxWorkspace::eventFilter(QObject* watched, QEvent* event)
{
    if(event->type()==QEvent::FontChange && m_vatSecondaryRow &&
       (watched==m_calculate || watched==m_clearResult || watched==m_dualCalculate || watched==m_vatSecondaryClear))
        FitVatActions(m_formScroll->viewport()->width());
    if (event->type() == QEvent::Resize && m_formScroll && watched == m_formScroll->viewport()) {
        const auto id = CurrentScenario().id;
        if (id == "vat-credit" || id == "vat-sales")
            FitVatActions(static_cast<QResizeEvent*>(event)->size().width());
    }
    if(watched==m_result && event->type()==QEvent::Resize && CurrentScenario().id=="people-planning")
        QTimer::singleShot(0,this,[this](){UpdatePeopleResultGeometry();});
    if(watched==m_detail && event->type()==QEvent::Resize) {
        const QRect area=m_detail->rect();
        m_annualFrameOuter->setGeometry(area.adjusted(25,20,-25,-9));
        m_annualFrameInner->setGeometry(area.adjusted(36,31,-36,-19));
        m_annualFrameOuter->lower();
        m_annualFrameInner->stackUnder(m_scenario);
    }
    if(m_shareholders && event->type()==QEvent::FocusIn) {
        for(int row=0;row<m_shareholders->rowCount();++row)
            for(int column=0;column<m_shareholders->columnCount();++column)
                if(m_shareholders->cellWidget(row,column)==watched)
                    m_shareholders->setCurrentCell(row,column);
    }
    QPushButton* button=qobject_cast<QPushButton*>(watched);
    if(button && event->type()==QEvent::KeyPress && m_home->isVisible()) {
        const int key=static_cast<QKeyEvent*>(event)->key();
        const int step=key==Qt::Key_Right?1:key==Qt::Key_Left?-1:key==Qt::Key_Down?m_gridColumns:key==Qt::Key_Up?-m_gridColumns:0;
        if(step) {
            QList<QPushButton*> visible;
            for(int category:m_displayOrder) visible<<m_categoryButtons[category];
            const int index=visible.indexOf(button), next=index+step;
            if(index>=0 && next>=0 && next<visible.size()) {
                visible[next]->setFocus(Qt::OtherFocusReason);
                if(QScrollArea* scroll=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr)) scroll->ensureWidgetVisible(visible[next],0,24);
            }
            return true;
        }
    }
    return QWidget::eventFilter(watched,event);
}

SmartTaxWorkspace::~SmartTaxWorkspace()
{
    CancelAnnualPreview();
    if(m_annualPreviewWorker) {
        disconnect(m_annualPreviewWorker,nullptr,this,nullptr);
        m_annualPreviewWorker->wait();delete m_annualPreviewWorker;
    }
    // Work is bounded (allocation budget <= 10 million); the worker never touches widgets.
    if(m_worker) { disconnect(m_worker,0,this,0); m_worker->wait(); delete m_worker; }
    if(m_importWorker){disconnect(m_importWorker,0,this,0);m_importWorker->wait();delete m_importWorker;}
    delete m_previewDirectory;
}

SmartTaxScenario SmartTaxWorkspace::CurrentScenario() const
{
    for(const SmartTaxScenario& scenario : m_scenarios)
        if(scenario.id==m_activeScenarioId) return scenario;
    return SmartTaxScenario();
}

void SmartTaxWorkspace::ChangeScenario()
{
    m_documentScenario.clear();m_documentResult.clear();
    CancelAnnualPreview();
    if(m_individualPanel){m_individualPanel->SetActive(false);m_individualPanel->hide();}
    if(IndividualTaxPanel::Handles(m_formScenarioId))
        m_scenario->setVisible(m_scenario->count()>1 && m_categoryIndex!=14);
    if(m_invoiceTaxPanel){m_invoiceTaxPanel->SetActive(false);m_invoiceTaxPanel->hide();}
    if(m_retirementPanel) {m_retirementPanel->SetActive(false);m_retirementPanel->hide();}
    if(RetirementUi::IsScenario(m_formScenarioId))m_scenario->setVisible(m_scenario->count()>1);
    RestoreCapitalAssessmentPage();
    if(m_formScenarioId=="invoice-uplift") {
        m_result->setVerticalScrollBarPolicy(m_invoiceResultVertical);
        m_result->setHorizontalScrollBarPolicy(m_invoiceResultHorizontal);
    }
    if(m_personalInvoicePanel) {
        m_personalInvoicePanel->SetActive(false);m_personalInvoicePanel->hide();
        m_personalInvoicePanel->RestoreHostControls();
    }
    if(m_affiliationPanel){m_affiliationPanel->SetActive(false);m_affiliationPanel->hide();}
    if(m_loanPanel){m_loanPanel->SetActive(false);m_loanPanel->hide();}
    if(m_businessEntityPanel){m_businessEntityPanel->SetActive(false);m_businessEntityPanel->hide();m_businessEntityPanel->RestoreHost();}
    if(m_taxCostPanel){m_taxCostPanel->SetActive(false);m_taxCostPanel->hide();}
    if(m_formScenarioId=="internet-labor") {
        InternetLaborPanel::ClearResults(m_inputForm);
        m_actionRowHost->show();
        setProperty("internetLaborMonthlyOnly",false);
        m_result->setProperty("internetLaborOriginalHtml",QString());
        m_body->setOrientation(Qt::Horizontal);
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        for(int index=0;index<2;++index) {
            m_body->widget(index)->setMinimumHeight(0);m_body->widget(index)->setMaximumHeight(QWIDGETSIZE_MAX);
        }
        m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_formScroll->setMinimumHeight(0);m_formScroll->setMaximumHeight(QWIDGETSIZE_MAX);
        m_result->setMinimumHeight(120);m_result->setMaximumHeight(QWIDGETSIZE_MAX);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        QFont resultFont(QStringLiteral("Microsoft YaHei UI"));resultFont.setPixelSize(15);m_result->setFont(resultFont);
        m_detail->setMinimumHeight(0);setMinimumHeight(0);
    }
    m_bossElapsed->hide();m_bossElapsed->clear();m_bossTimer.invalidate();
    if(m_formScenarioId=="boss-income") {
        m_result->setMinimumHeight(120);m_result->setMaximumHeight(QWIDGETSIZE_MAX);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_result->document()->setDocumentMargin(0);
        m_formScroll->widget()->layout()->setSpacing(12);
        m_body->setMinimumHeight(0);m_body->setMaximumHeight(QWIDGETSIZE_MAX);
        for(int index=0;index<2;++index) {
            m_body->widget(index)->setMinimumHeight(0);m_body->widget(index)->setMaximumHeight(QWIDGETSIZE_MAX);
        }
        m_detail->setMinimumHeight(0);setMinimumHeight(0);
    }
    if(m_formScenarioId=="multi-source-income") {
        m_result->setVerticalScrollBarPolicy(m_multiSourceResultVertical);
        m_result->setHorizontalScrollBarPolicy(m_multiSourceResultHorizontal);
        m_result->setProperty("multiSourceOriginalHtml",QVariant());
        m_result->setProperty("multiSourcePreviewFits",QVariant());
        m_result->setProperty("multiSourcePreviewFontPixels",QVariant());
    }
    m_multiSourcePanel=nullptr;
    if(m_monthlyPanel){m_monthlyPanel->SetActive(false);m_monthlyPanel->hide();}
    if(m_procurementPanel)m_procurementPanel->hide();
    if(m_vehiclePanel){m_vehiclePanel->SetActive(false);m_vehiclePanel->hide();}
    if(m_capitalReductionPanel){m_capitalReductionPanel->SetActive(false);m_capitalReductionPanel->hide();}
    m_body->show();m_bodyLead->show();m_bodyTrail->show();
    if(auto root=qobject_cast<QVBoxLayout*>(m_detail->layout()))
        for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,1);
    if(!m_formScenarioId.isEmpty() && m_formScenarioId!="capital-reduction" && !m_skipDraftSnapshot)
        m_drafts[m_formScenarioId]=CaptureDraft(m_formScenarioId);
    if(m_salaryPanel) {
        if(m_formScenarioId=="salary")m_salaryPanel->ClearResults();
        m_salaryPanel->hide();
    }
    m_body->show();m_bodyLead->show();m_bodyTrail->show();
    if(m_formScenarioId=="bonus-planning" && m_bonusPanel) {
        m_body->widget(0)->layout()->removeWidget(m_bonusPanel);
        QWidget* fields=m_formScroll->takeWidget();
        if(fields)fields->setParent(m_bonusPanel);
        m_formScroll->setWidget(m_bonusOriginalForm);m_bonusOriginalForm=nullptr;
        m_formScroll->setMinimumHeight(0);m_formScroll->setMaximumHeight(QWIDGETSIZE_MAX);
        m_formScroll->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
        qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout())->insertWidget(1,m_formScroll,1);
        qobject_cast<QHBoxLayout*>(m_actionRowHost->layout())->insertWidget(1,m_calculate);
        delete m_bonusPanel;m_bonusPanel=nullptr;m_actionRowHost->show();
        m_formScroll->show();m_formScroll->widget()->show();m_calculate->show();
        m_inputForm->setObjectName("smartTaxInputForm");m_result->setObjectName("smartTaxResult");
    }
    if(m_salaryRaisePanel) {m_salaryRaisePanel->ReleaseBorrowedWidgets();delete m_salaryRaisePanel.data();}
    if(m_individualCompanyPanel) {
        m_individualCompanyPanel->Release();delete m_individualCompanyPanel.data();
        m_formScroll->show();
    }
    if(auto saved=findChild<QWidget*>("vehicleRentalBorrowedState")) {
        static_cast<SeveranceUi::BorrowedState*>(saved)->Restore();delete saved;
    }
    if(m_formScenarioId=="people-planning")RestorePeoplePage();
    if(m_formScenarioId=="property-sale")
        if(auto panel=findChild<QWidget*>("smartTaxPropertySaleCommon"))
            static_cast<PropertySaleUi::Panel*>(panel)->RestoreResult();
    if(m_formScenarioId=="property-rental")
        if(auto saved=findChild<QWidget*>("propertyRentalBorrowedState")) {
            static_cast<SeveranceUi::BorrowedState*>(saved)->Restore();delete saved;
        }
    if(m_formScenarioId=="severance")
        if(auto saved=findChild<QWidget*>("severanceBorrowedState")) {
            static_cast<SeveranceUi::BorrowedState*>(saved)->Restore();delete saved;
        }
    for (auto dialog : findChildren<QDialog*>())
        if (dialog->objectName().startsWith("originalHelp_")) dialog->close();
    if(m_formScenarioId=="intermediary")
        for(QDialog* dialog:findChildren<QDialog*>("intermediaryReportDialog"))dialog->close();
    for(QPushButton* link:m_footerLinks)delete link;
    m_footerLinks.clear();
    m_resultActionsLayout->insertWidget(1,m_export);
    m_export->setMinimumWidth(0);m_export->setMaximumWidth(QWIDGETSIZE_MAX);
    auto actionLayout=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());
    if(m_bossElapsed->parentWidget()!=m_actionRowHost) {
        actionLayout->addWidget(m_bossElapsed);m_bossElapsed->hide();
    }
    actionLayout->setSpacing(-1);actionLayout->setStretch(0,0);
    for(int i=0;i<actionLayout->count();++i)if(actionLayout->itemAt(i)->spacerItem())actionLayout->setStretch(i,0);
    m_clearResult->setStyleSheet(QString());
    m_actionLead->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Preferred);
    m_form->setAlignment(Qt::AlignTop);
    m_inputForm->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Preferred);
    m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    if(m_vatSecondaryRow) {
        m_vatSecondaryRow=nullptr;
        m_vatSecondaryClear=nullptr;
        for(auto button:{m_calculate,m_clearResult}) {
            button->removeEventFilter(this);
            const QSize heights=button->property("vatOriginalHeight").toSize();
            button->setMinimumHeight(heights.width());
            button->setMaximumHeight(heights.height());
            actionLayout->setAlignment(button,Qt::Alignment());
        }
        actionLayout->setDirection(QBoxLayout::LeftToRight);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }
    m_formScroll->widget()->layout()->setAlignment(Qt::AlignTop);
    if(m_inputForm->isAncestorOf(m_actionRowHost)) {
        QVBoxLayout* inputLayout=qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout());
        inputLayout->insertWidget(2,m_actionRowHost);
    }
    if(m_inputForm->isAncestorOf(m_openReport))
        m_resultActionsLayout->insertWidget(2,m_openReport);
    delete m_dualReport;
    m_dualReport=nullptr;
    m_openReport->setText(QStringLiteral("打开完整报告"));
    m_openReport->setMinimumWidth(0);
    m_openReport->setMaximumWidth(QWIDGETSIZE_MAX);
    delete m_extraFields;
    m_extraFields=nullptr;
    if(QLayout* payment=m_intermediaryPaymentHost->layout())
        while(QLayoutItem* item=payment->takeAt(0)) {delete item->widget();delete item;}
    if(m_result->parentWidget()!=m_body->widget(1)) {
        QVBoxLayout* resultLayout=qobject_cast<QVBoxLayout*>(m_body->widget(1)->layout());
        resultLayout->insertWidget(1,m_result,1);
        m_result->setMinimumHeight(120);
        m_result->setMaximumHeight(QWIDGETSIZE_MAX);
    }
    if(QGridLayout* cards=qobject_cast<QGridLayout*>(m_resultCards->layout())) {
        while(cards->count()) {
            QLayoutItem* item=cards->takeAt(0);
            delete item->widget(); delete item;
        }
    }
    m_resultCardBrowsers.clear();
    m_dualResult=nullptr;m_dualCalculate=nullptr;m_dualReport=nullptr;m_dualResultHtml.clear();
    m_shareholders=0; m_shareTotal=0; m_ownershipPreview=nullptr; m_ownershipConfirmed=nullptr;
    m_records=0; m_recordImport=0; m_recordPage=0; m_peopleSync=nullptr;
    m_batchCount=nullptr;m_batchSummary=nullptr;m_batchResult=SmartTaxResult();
    m_recordPrevious=nullptr; m_recordNext=nullptr; m_recordPageLabel=nullptr;
    m_equitySlots.clear(); m_equityType=nullptr; m_equityShare=nullptr; m_equityRole=nullptr;
    m_inputs.clear(); m_fieldCells.clear(); m_fieldLabels.clear(); m_fieldGrids.clear(); m_fieldErrors.clear();
    while(m_form->count()) {
        QLayoutItem* item=m_form->takeAt(0);
        if(item->widget()) delete item->widget();
        delete item;
    }
    m_bonusPanel=nullptr;
    const SmartTaxScenario scenario=CurrentScenario();
    // Salary raise stacks the complete form, actions and result in the first pane.
    // Both the pane and the splitter must pass its minimum height to the page scroll area.
    const auto verticalPolicy = scenario.id == "salary-raise" ? QSizePolicy::Preferred : QSizePolicy::Ignored;
    m_body->setSizePolicy(QSizePolicy::Expanding, verticalPolicy);
    m_body->widget(0)->setSizePolicy(QSizePolicy::Expanding, verticalPolicy);
    if(scenario.id=="business-entity") {
        m_formScenarioId=scenario.id;ShowBusinessEntityPanel();return;
    }
    if(scenario.id=="invoice-general" || scenario.id=="invoice-small") {
        m_formScenarioId=scenario.id;ShowInvoiceTaxPanel();return;
    }
    if(scenario.id=="procurement") {
        m_formScenarioId=scenario.id;ShowProcurementPanel();return;
    }
    if(PersonalInvoicePanel::Handles(scenario.id)) {
        m_formScenarioId=scenario.id;ShowPersonalInvoicePanel();return;
    }
    if(scenario.id=="loan-personal" || scenario.id=="loan-corporate") {
        m_formScenarioId=scenario.id;ShowLoanInterestPanel();return;
    }
    if(TaxCost::Owns(scenario.id)) {m_formScenarioId=scenario.id;ShowTaxCostPanel();return;}
    if(scenario.id=="monthly-payroll") {
        m_formScenarioId=scenario.id;ShowMonthlyPayrollPanel();return;
    }
    if(scenario.id=="affiliation") {
        m_formScenarioId=scenario.id;ShowAffiliationPanel();return;
    }
    if(scenario.id=="vehicle-purchase" || scenario.id=="vehicle-sale") {
        m_formScenarioId=scenario.id;ShowVehicleTradePanel();return;
    }
    if(scenario.id=="capital-reduction") {
        m_formScenarioId=scenario.id;ShowCapitalReductionPanel();return;
    }
    if(IsSampleScenario(scenario.id) && !m_drafts.contains(scenario.id))
        m_drafts.insert(scenario.id,DefaultSampleDraft(scenario));
    if(scenario.id=="capital-assessment") {
        auto& draft=m_drafts[scenario.id];
        if(draft.value("_unit").toInt()==int(SmartTaxRequest::TenThousandYuan)) {
            bool valid=false;const double value=draft.value("capitalValue").toString().toDouble(&valid);
            if(valid)draft["capitalValue"]=QString::number(value*10000,'f',2);
        }
        draft["_unit"]=int(SmartTaxRequest::Yuan);
    }
    if(scenario.id=="individual-company" && m_drafts.contains(scenario.id))
        m_drafts[scenario.id]=IndividualCompanyPanel::YuanDraft(m_drafts.value(scenario.id));
    if(scenario.id=="property-rental" && m_drafts.value(scenario.id).value("_unit").toInt()==int(SmartTaxRequest::TenThousandYuan)) {
        auto& draft=m_drafts[scenario.id];bool ok=false;const double rent=draft.value("rent").toString().toDouble(&ok);
        if(ok)draft["rent"]=QString::number(rent*10000.0,'f',2);
        draft["_unit"]=int(SmartTaxRequest::Yuan);
    }
    QVariantMap scenarioDraft=m_drafts.value(scenario.id);
    const int savedUnit=scenarioDraft.value("_unit").toInt();
    if(scenario.id=="company-closure") {
        const QVariantMap normalized=CompanyClosureUi::DraftInYuan(scenarioDraft,scenario.fields);
        if(normalized!=scenarioDraft)m_drafts.insert(scenario.id,normalized);
        scenarioDraft=normalized;
    }
    const int unit=scenario.id=="company-closure"?int(SmartTaxRequest::Yuan):savedUnit;
    m_currentUnit=unit==int(SmartTaxRequest::TenThousandYuan)?SmartTaxRequest::TenThousandYuan:SmartTaxRequest::Yuan;
    if(scenario.id=="batch-planning" || scenario.id=="vat-sales" || scenario.id=="vat-credit" || scenario.id=="invoice-uplift" || scenario.id=="vehicle-rental" || scenario.id=="internet-labor")
        m_currentUnit=SmartTaxRequest::Yuan;
    {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));}
    UpdateMaterialLinks();
    m_description->setText(Presentation(scenario.id).value("description").toString(scenario.description));
    m_sourceHelp->setVisible(true);
    m_basis->setText(QStringLiteral("计税口径\n")+scenario.basis);
    m_sourceHelp->setToolTip(scenario.basis);
    const bool sample=IsSampleScenario(scenario.id);
    const bool sixModes=scenario.id=="intermediary";
    const bool fourForms=scenario.id=="income-forms";
    const bool multiSource=scenario.id=="multi-source-income";
    const bool propertySale=scenario.id=="property-sale";
    const bool dualVat=scenario.id=="vat-sales" || scenario.id=="vat-credit";
    const bool equity=scenario.id=="equity-structure";
    const bool batch=scenario.id=="batch-planning";
    const bool boss=scenario.id=="boss-income";
    const bool comparison=sixModes || fourForms;
    const auto footerLink=[this](const QString& title,const QString& resourceId,QWidget* parent) {
        QPushButton* link=new QPushButton(title,parent);
        link->setObjectName("smartTaxFooterLink");FooterReading::styleLink(link);
        link->setProperty("resourceId",resourceId);
        link->setFixedHeight(24);
        link->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        link->setCursor(Qt::PointingHandCursor);
        link->setFocusPolicy(Qt::StrongFocus);
        link->setStyleSheet(QStringLiteral("QPushButton#smartTaxFooterLink{background:transparent;border:0;"
            "color:#1768B3;text-decoration:underline;font-size:%1px;font-weight:600;padding:0 1px;}"
            "QPushButton#smartTaxFooterLink:disabled{color:#526D88;text-decoration:none;}"
            "QPushButton#smartTaxFooterLink:focus{border:1px solid #1768B3;}")
            .arg(title.size()>16?12:14));
        if (resourceId.startsWith("original:")) {
            OriginalHelp::Bind(link,resourceId.mid(9));
            return link;
        }
        bool available=false;
        if(resourceId=="contract-category") {
            BindBusinessDocument(link,"jjht");return link;
        } else if(!resourceId.isEmpty()) {
            available=HasLibraryArticle(resourceId);
            connect(link,&QPushButton::clicked,this,[this,resourceId](){OpenLibraryArticle(resourceId);});
        }
        link->setEnabled(available);
        link->setToolTip(available?title:QStringLiteral("当前资料包缺少原版文章：")+title);
        return link;
    };
    const bool records=!scenario.recordColumns.isEmpty();
    const bool annualSample=scenario.id=="annual-planning";
    m_annualFrameOuter->setVisible(annualSample || boss);
    m_annualFrameInner->setVisible(annualSample || boss);
    m_annualLinks->setVisible(annualSample);
    if(annualSample || boss) {
        const QRect area=m_detail->rect();
        m_annualFrameOuter->setGeometry(area.adjusted(25,20,-25,-9));
        m_annualFrameInner->setGeometry(area.adjusted(36,31,-36,-19));
        m_annualFrameOuter->lower();
        m_annualFrameInner->stackUnder(m_scenario);
    }
    if(QVBoxLayout* detailLayout=qobject_cast<QVBoxLayout*>(m_detail->layout())) {
        const bool salaryCategory=m_categoryIndex==0;
        detailLayout->setContentsMargins(sixModes || equity?10:scenario.id=="internet-labor"?14:sample?(scenario.id=="annual-planning"?36:31):salaryCategory?35:20,
            sixModes?10:equity?2:scenario.id=="internet-labor"?10:salaryCategory?37:sample?25:dualVat?10:16,
            sixModes || equity?10:scenario.id=="internet-labor"?14:sample?(scenario.id=="annual-planning"?36:31):salaryCategory?35:20,sixModes || equity?10:scenario.id=="internet-labor"?12:sample?18:20);
        detailLayout->setSpacing(sixModes?0:sample?4:scenario.id=="internet-labor"?5:8);
    }
    m_form->setSpacing(equity?0:sample?20:multiSource?1:sixModes || propertySale?2:8);
    m_bodyLead->setFixedWidth(dualVat?99:annualSample?66:0);
    m_bodyTrail->setFixedWidth(dualVat?99:annualSample?66:0);
    for(int panel=0;panel<2;++panel)
        if(QVBoxLayout* layout=qobject_cast<QVBoxLayout*>(m_body->widget(panel)->layout())) {
            layout->setContentsMargins(sample || equity || (sixModes && panel==1) || (propertySale && panel==1)?0:10,
                sample || equity || fourForms || (propertySale && panel==1) || (dualVat && panel==0)?0:sixModes?5:10,
                sample || equity || (sixModes && panel==1)?0:propertySale && panel==1?16:10,
                sample || fourForms || (equity && panel==0)?0:sixModes?5:scenario.id=="people-planning" && panel==0?16:10);
            layout->setSpacing(sample?(scenario.id=="annual-planning"?6:12):sixModes?4:6);
        }
    m_body->setHandleWidth(sample?(scenario.id=="annual-planning"?4:15):fourForms || sixModes || propertySale?2:12);
    if(m_annualShiftAnimation) {
        m_annualShiftAnimation->stop();m_annualShiftAnimation->deleteLater();m_annualShiftAnimation.clear();
    }
    m_introSpacer->setFixedHeight(sample && scenario.id=="annual-planning"?
        (m_resultHtml.isEmpty()?79:0):propertySale?24:0);
    m_introSpacer->setVisible((sample && scenario.id=="annual-planning") || propertySale);
    const bool people=scenario.id=="people-planning";
    m_description->setAlignment(sample || scenario.id=="salary" || fourForms || multiSource || people || propertySale || dualVat?Qt::AlignHCenter:Qt::AlignLeft);
    if(multiSource) m_description->setText(QStringLiteral("如果从多家公司取得收入，可以采取“工资+劳务报酬”的方式，测算整体缴税情况"));
    if(fourForms) m_description->setText(QStringLiteral("四类缴纳个税方式对比测算；这里只考虑全年只取得其中某一项收入，不考虑同时取得多种收入的组合情况"));
    if(people) m_description->setText(QStringLiteral("年收入发放给1个人，和发给多个人，缴税情况对比分析"));
    if(propertySale) m_description->setText(QStringLiteral("个人卖房给公司要交哪些税？"));
    if(dualVat) m_description->setText(QStringLiteral("一般纳税人企业——增值税税负率控制测算"));
    if(batch) {
        m_description->setText(QStringLiteral("导入员工收入与扣除项，批量测算工资和年终奖方案"));
        m_description->setAlignment(Qt::AlignHCenter);
    }
    m_description->setStyleSheet(scenario.id=="salary" || fourForms || multiSource || people || propertySale || dualVat || batch?
        QStringLiteral("color:#164B82;font-size:18px;font-weight:700;"):QString());
    const QString sampleStyle=QStringLiteral(
        "QWidget#smartTaxDetail{background:#EDF4FB;color:#163A5F;border-radius:8px;}"
        "QFrame#smartTaxPanel{background:#FFFFFF;border:0;border-radius:0;}"
        "QLabel#pageDescription{color:#164B82;font-size:20px;font-weight:700;}"
        "QLabel#smartTaxSectionTitle{color:#1768B3;font-size:15px;font-weight:600;}"
        "QLabel#smartTaxFieldLabel,QLabel#smartTaxSampleUnit{color:#163A5F;font-size:14px;}"
        "QLabel#smartTaxInlineError{color:#B4233F;font-size:12px;}"
        "QLabel#smartTaxStatus{color:#4E7399;font-size:12px;}"
        "QWidget#smartTaxInputForm{background:#FFFFFF;}"
        "QLineEdit,QComboBox{background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;border-radius:3px;min-height:25px;padding:0 5px;font-size:14px;}"
        "QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;padding:0 4px;}"
        "QRadioButton,QCheckBox{color:#163A5F;font-size:14px;spacing:5px;}"
        "QRadioButton::indicator,QCheckBox::indicator{width:12px;height:12px;border:1px solid #1768B3;background:#FFFFFF;}"
        "QRadioButton::indicator{border-radius:7px;}"
        "QRadioButton::indicator:checked,QCheckBox::indicator:checked{background:#1768B3;border-color:#1768B3;}"
        "QTabBar#smartTaxScenario{background:#FFFFFF;border:0;font-size:14px;}"
        "QTabBar#smartTaxScenario::tab{background:#EDF4FB;color:#164B82;border:1px solid #C7D9EE;min-height:28px;padding:0 6px;margin-right:3px;font-size:14px;}"
        "QTabBar#smartTaxScenario::tab:selected{background:#1768B3;color:#FFFFFF;border-bottom:2px solid #8EC9FF;}"
        "QPushButton#primaryButton{background:#1768B3;color:#FFFFFF;border:1px solid #1768B3;border-radius:4px;min-height:29px;padding:0 16px;font-size:15px;}"
        "QPushButton#smartTaxClearResult{background:#EEF5FC;color:#1768B3;border:1px solid #C7D9EE;border-radius:4px;min-height:29px;padding:0 16px;font-size:15px;}"
        "QSplitter#smartTaxBodySplitter::handle{background:#FFFFFF;}"
    );
    m_detail->setStyleSheet(sample || boss?sampleStyle:QString());
    m_annualMonthly->hide();
    m_breadcrumb->hide();
    const bool salaryCategory=m_categoryIndex==0;
    const bool individualTax=IndividualTaxPanel::Handles(scenario.id);
    m_categoryTitle->setText(sixModes?QStringLiteral("6种模式接收居间费税负水平对比（单位：元）"):
        dualVat?QStringLiteral("一般纳税人企业——增值税税负率控制测算"):
        salaryCategory?QStringLiteral("个税测算"):QString::fromUtf8(categories[m_categoryIndex].title));
    m_categoryTitle->setStyleSheet(sixModes || dualVat?QStringLiteral("font-size:18px;font-weight:700;color:#164B82;"):
        salaryCategory?QStringLiteral("font-size:14px;font-weight:400;color:#164B82;"):QString());
    m_categoryTitle->setAlignment(sixModes || dualVat?Qt::AlignHCenter:Qt::AlignLeft);
    m_categoryTitle->setVisible(!sample && !salaryCategory && !propertySale && !equity);
    m_intermediaryPaymentHost->setVisible(sixModes);
    m_extraFieldsButton->setVisible(propertySale);
    m_recordingCategory->setVisible(salaryCategory);
    if(salaryCategory) {m_recordingCategory->move(sample && scenario.id=="annual-planning"?36:35,13);
        m_recordingCategory->raise();}
    const bool companyClosure=scenario.id=="company-closure";
    m_status->setTextInteractionFlags(companyClosure?Qt::TextSelectableByMouse:Qt::NoTextInteraction);
    findChild<QPushButton*>("smartTaxBack")->setVisible(!sample && !salaryCategory && !sixModes && !propertySale && !equity && !individualTax && !dualVat && !companyClosure && scenario.id!="internet-labor");
    m_unitLabel->setVisible(!sample && !salaryCategory && !sixModes && !propertySale && !equity && !individualTax && !dualVat && !companyClosure && scenario.id!="internet-labor");
    m_unit->setVisible(!sample && !salaryCategory && !sixModes && !propertySale && !equity && !individualTax && !dualVat && !companyClosure && scenario.id!="internet-labor");
    m_description->setVisible(!sixModes && !dualVat && !equity && scenario.id!="internet-labor");
    // The complete basis remains available through help and in the saved report.
    // Keeping its long paragraph outside the viewport pushed results off the page.
    m_basis->hide();
    m_materialLinks->hide();
    m_materialMenuButton->setVisible(!sample && m_materialGrid->count()>1);
    m_sourceHelp->setVisible(!sample);
    m_supportRow->setVisible(!sample && !salaryCategory && !sixModes && !propertySale && !dualVat && !equity && scenario.id!="internet-labor");
    findChild<QPushButton*>("smartTaxParameters")->setVisible(!sample);
    findChild<QPushButton*>("smartTaxReset")->hide();
    m_copy->setVisible(!sample && !comparison && !batch);m_export->setVisible(!sample && !comparison);
    m_openReport->setVisible(scenario.id!="annual-planning" && scenario.id!="multi-source-income" && scenario.id!="internet-labor" && !companyClosure && !propertySale && scenario.id!="invoice-uplift");
    m_result->setContextMenuPolicy(scenario.id=="annual-planning" || scenario.id=="invoice-uplift" || companyClosure?
        Qt::NoContextMenu:Qt::CustomContextMenu);
    if(!multiSource && !dualVat) {
        m_resultActionsLayout->insertWidget(2,m_openReport);
        m_openReport->setStyleSheet(QString());
        m_openReport->setMinimumHeight(0);
        m_openReport->setMaximumHeight(QWIDGETSIZE_MAX);
    }
    m_resultActionsLayout->setSpacing(comparison?4:12);
    if(QLayoutItem* tail=m_resultActionsLayout->itemAt(m_resultActionsLayout->count()-1))
        if(tail->spacerItem()) {m_resultActionsLayout->takeAt(m_resultActionsLayout->count()-1);delete tail;}
    if(comparison) {
        const QList<QPair<QString,QString>> links=sixModes ? QList<QPair<QString,QString>>{
            {QStringLiteral("签订居间合同"),QStringLiteral("contract-category")},
            {QStringLiteral("居间费合规"),QString()},
            {QStringLiteral("居间费与项目金额比例"),QString()},
            {QStringLiteral("超大居间费如何处理"),QString()},
            {QStringLiteral("公司接收居间费分配方式"),QString()}}
            : QList<QPair<QString,QString>>{
            {QStringLiteral("工资和劳务报酬哪个更省税?"),"original:gzlwbclower"},
            {QStringLiteral("工资劳务报酬缴税对比"),"original:gzlwbcjsdb"},
            {QStringLiteral("工资和劳务报酬6大差异"),"original:gzvslwbc"},
            {QStringLiteral("个体户老板又在其他公司上班，个税如何缴?"),"original:gzandgth"}};
        for(const auto& item:links) {
            QPushButton* link=footerLink(item.first,item.second,m_body->widget(1));
            m_resultActionsLayout->insertWidget(m_resultActionsLayout->indexOf(m_openReport),link);
            m_footerLinks<<link;
        }
        m_openReport->setStyleSheet(QStringLiteral("QPushButton#smartTaxOpenReport{background:transparent;border:0;"
            "color:#1768B3;text-decoration:underline;font-weight:600;font-size:12px;padding:0 1px;}"));
        m_openReport->setFixedHeight(22);
        m_openReport->setMaximumWidth(100);
        m_openReport->hide();
    } else {
        m_resultActionsLayout->addStretch();
    }
    if(people) {
        QPushButton* link=footerLink(QStringLiteral("发工资的8个证据链"),
            QStringLiteral("original:gzzjl"),m_actionRowHost);
        link->setFixedWidth(151);
        qobject_cast<QHBoxLayout*>(m_actionRowHost->layout())->addWidget(link);
        link->show();
        m_footerLinks<<link;
    }
    m_clearResult->setVisible(true);
    m_calculate->setEnabled(!m_worker);
    m_actionLead->setVisible(true);m_actionGap->setVisible(true);
    if(sample) {
        const bool annual=scenario.id=="annual-planning";
        m_actionLead->setFixedWidth(annual?177:231);
        m_actionGap->setFixedWidth(annual?178:189);
        m_calculate->setFixedWidth(annual?145:120);
        m_clearResult->setFixedWidth(annual?145:120);
    } else {
        m_actionLead->setFixedWidth(equity?344:dualVat?120:scenario.id=="people-planning"?160:
            multiSource?224:propertySale?293:sixModes?275:salaryCategory?240:255);
        m_actionGap->setFixedWidth(equity?72:dualVat?121:scenario.id=="people-planning"?165:
            multiSource?201:propertySale?75:sixModes?146:salaryCategory?195:155);
        m_calculate->setFixedWidth(equity?120:dualVat?302:150);
        m_clearResult->setFixedWidth(equity?120:dualVat?100:150);
    }
    m_inputTitle->setVisible(!sample && !records && !comparison && !equity && !(scenario.fields.size()>=10 && !comparison));
    m_resultTitle->setVisible(!sample && scenario.id!="salary");
    m_resultUnitLabel->setVisible(!sample);
    m_status->setVisible(!sample && !comparison && scenario.id!="salary" && !propertySale && !people && !multiSource && !dualVat && !equity);
    m_resultCards->setVisible(comparison);
    m_result->setVisible(!comparison);
    m_body->widget(1)->setVisible(!records && !equity && !multiSource && !dualVat);
    m_resultTitle->setVisible(!sample && !comparison && scenario.id!="equity-structure" && scenario.id!="salary" && !multiSource && !propertySale && !dualVat);
    m_resultUnitLabel->setVisible(!sample && !comparison && scenario.id!="equity-structure" && scenario.id!="salary" && !propertySale);
    const bool report=scenario.id=="equity-structure" || scenario.id=="company-closure";
    m_calculate->setText(sample?(scenario.id=="annual-planning"?QStringLiteral("测 算"):QStringLiteral("计 算")):
        sixModes?QStringLiteral("测算居间费税费"):propertySale?QStringLiteral("计 算"):
        dualVat?(scenario.id=="vat-sales"?QStringLiteral("计算当月能够开具的销项发票金额"):QStringLiteral("计算当月能够抵扣的进项税额")):
        equity?QStringLiteral("开始评估"):
        salaryCategory?QStringLiteral("测 算"):
        report?QStringLiteral("生成分析报告"):QStringLiteral("开始计算"));
    m_clearResult->setText(equity?QStringLiteral("重置"):QStringLiteral("清空结果"));
    m_actionRowHost->setSizePolicy(QSizePolicy::Preferred,
        equity?QSizePolicy::Maximum:QSizePolicy::Preferred);
    m_calculate->setAccessibleName(m_calculate->text());
    m_export->setText(report?QStringLiteral("保存 HTML 报告"):QStringLiteral("保存测算单"));
    m_unit->setEnabled(scenario.id!="equity-structure" && scenario.id!="internet-labor" && !batch && !dualVat && scenario.id!="invoice-uplift");
    if(IndividualTaxPanel::Handles(scenario.id)) {
        setMinimumHeight(0);m_detail->setMinimumHeight(0);
        if(auto layout=qobject_cast<QVBoxLayout*>(m_detail->layout())){layout->setContentsMargins(10,5,10,5);layout->setSpacing(3);}
        m_categoryTitle->hide();m_breadcrumb->hide();m_scenario->hide();m_introSpacer->hide();
        m_description->hide();m_supportRow->hide();m_status->hide();
        m_materialMenuButton->hide();m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
        if(m_individualPanel->UsesWan())m_individualPanel->ChangeUnit(false);
        m_currentUnit=SmartTaxRequest::Yuan;
        {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(0);}
        int mode=0;while(mode<3 && IndividualTaxPanel::Id(mode)!=scenario.id)++mode;
        m_inputs=m_individualPanel->Inputs(mode);m_formScenarioId=scenario.id;
        m_individualPanel->show();m_individualPanel->SetActive(true);
        m_detail->setProperty("layoutMode","individual-tax");
        ++m_revision;m_resultHtml=m_individualPanel->ResultHtml();
        m_export->setEnabled(!m_resultHtml.isEmpty());m_copy->setEnabled(!m_resultHtml.isEmpty());m_openReport->setEnabled(!m_resultHtml.isEmpty());
        return;
    }
    if(scenario.id=="internet-labor") {
        m_body->setOrientation(Qt::Vertical);
        m_body->setHandleWidth(6);
        m_bodyLead->hide();m_bodyTrail->hide();
        m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_inputTitle->setText(QStringLiteral("全年互联网劳务与扣除条件"));
        m_resultTitle->setText(QStringLiteral("逐月预扣与年度汇算"));
    }
    if(scenario.id=="salary") {
        setMinimumHeight(0);m_detail->setMinimumHeight(0);
        m_description->hide();m_supportRow->hide();m_status->hide();
        m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
        m_salaryPanel->ChangeUnit(m_currentUnit==SmartTaxRequest::TenThousandYuan);
        m_inputs=m_salaryPanel->Inputs();m_formScenarioId=scenario.id;
        m_salaryPanel->RefreshArticleAvailability();m_salaryPanel->show();
        m_detail->setProperty("layoutMode","salary-measurement");
        ++m_revision;m_resultHtml=m_salaryPanel->ResultHtml();
        m_result->setHtml(m_resultHtml);
        m_export->setEnabled(!m_resultHtml.isEmpty());m_copy->setEnabled(!m_resultHtml.isEmpty());m_openReport->setEnabled(!m_resultHtml.isEmpty());
        return;
    }
    if(scenario.id=="bonus-planning") {BuildBonusPlanningPanel();return;}
    if(RetirementUi::IsScenario(scenario.id)) {m_formScenarioId=scenario.id;ShowRetirementPanel();return;}
    for(const SmartTaxField& f : scenario.fields) {
        QWidget* input=0;
        if(f.kind==SmartTaxField::Choice) {
            QComboBox* combo=new QComboBox(this);
            for(int i=0;i<f.options.size();++i) combo->addItem(f.options.at(i),f.optionValues.at(i));
            combo->setCurrentIndex(f.optionValues.indexOf(f.defaultValue));
            connect(combo,SIGNAL(currentIndexChanged(int)),this,SLOT(UpdateConditionalFields()));
            connect(combo,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate())); input=combo;
        } else if(f.kind==SmartTaxField::Date) {
            QDateEdit* edit=new QDateEdit(this); const int date=int(f.defaultValue);
            edit->setLocale(QLocale(QLocale::Chinese,QLocale::China));
            edit->setDateRange(QDate(1900,1,1),QDate(2100,12,31)); edit->setCalendarPopup(true); edit->setDisplayFormat("yyyy-MM-dd");
            edit->setDate(QDate(date/10000,date/100%100,date%100));
            connect(edit,&QDateEdit::dateChanged,this,&SmartTaxWorkspace::Invalidate); input=edit;
        } else if((scenario.id=="annual-planning" || scenario.id=="people-planning") && f.id=="months") {
            QComboBox* combo=new QComboBox(this);
            for(int month=1;month<=12;++month) combo->addItem(QString::number(month),month);
            combo->setCurrentIndex(combo->findData(f.defaultValue));
            connect(combo,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate())); input=combo;
        } else {
            QLineEdit* edit=scenario.id=="annual-planning" && (f.id=="social" || f.id=="fund")?
                new QLineEdit(this):new HintLineEdit(f.hasDefault ? QStringLiteral("可填 0") : QStringLiteral("请输入金额"),this);
            if(f.hasDefault) edit->setText(f.kind==SmartTaxField::Money?QString::number(f.defaultValue/(m_currentUnit==SmartTaxRequest::Yuan?1:10000),'f',m_currentUnit==SmartTaxRequest::Yuan?2:6):QString::number(f.defaultValue,'g',12));
            edit->setMaxLength(32);
            connect(edit,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
            connect(edit,&QLineEdit::returnPressed,this,&SmartTaxWorkspace::Calculate); input=edit;
        }
        input->setObjectName("smartTaxInput_"+f.id); input->setAccessibleName(f.label);
        if(sample) input->setAccessibleDescription(QString());
        input->setToolTip(f.hint); input->setMinimumWidth(160); input->setMinimumHeight(34);
        const QString display=sample?SampleFieldLabel(scenario.id,f):f.label+(f.kind==SmartTaxField::Money ? (m_currentUnit==SmartTaxRequest::Yuan ? QStringLiteral("（元）") : QStringLiteral("（万元）")) : QString());
        QLabel* label=Label(display,"smartTaxFieldLabel",this);
        label->setWordWrap(true);
        label->setBuddy(input);
        QWidget* cell=new QWidget(m_inputForm); cell->setObjectName("smartTaxField_"+f.id);
        if(sample) cell->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        QVBoxLayout* cellLayout=new QVBoxLayout(cell); cellLayout->setContentsMargins(0,0,0,0); cellLayout->setSpacing(sample?2:6);
        auto inputRow=new QHBoxLayout; inputRow->setSpacing(sample?5:scenario.id=="income-forms"?2:6);
        const bool choiceGroup=sample && ((scenario.id=="invoice-uplift" && (f.id=="incomeRate" || f.id=="general")) ||
            (scenario.id=="annual-planning" && f.id=="linked"));
        if(sample) {
            if(f.id!="linked") {
                if(scenario.id=="invoice-uplift" && !choiceGroup) inputRow->addSpacing(25);
                if(scenario.id=="annual-planning") inputRow->addSpacing(14);
                label->setFixedWidth(scenario.id=="invoice-uplift"?(choiceGroup?115:301):164);
                inputRow->addWidget(label);
            } else {label->hide();inputRow->addSpacing(80);}
            if(choiceGroup) {
                QComboBox* combo=qobject_cast<QComboBox*>(input); combo->setParent(cell);combo->hide();
                if(f.id=="linked") {
                    QCheckBox* social=new QCheckBox(QStringLiteral("社保缴费基数以实际月工资为准的模式"),cell);
                    QCheckBox* both=new QCheckBox(QStringLiteral("社保、公积金缴费基数都以实际月工资为准的模式"),cell);
                    social->setObjectName("sampleLinkedSocial"); both->setObjectName("sampleLinkedBoth");
                    inputRow->addWidget(social); inputRow->addSpacing(12); inputRow->addWidget(both); inputRow->addStretch();
                    connect(social,&QCheckBox::clicked,this,[this](bool checked){SelectAnnualSocialMode(checked?1:0);});
                    connect(both,&QCheckBox::clicked,this,[this](bool checked){SelectAnnualSocialMode(checked?2:0);});
                    connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[combo,social,both](){
                        const QSignalBlocker blockSocial(social),blockBoth(both);
                        social->setChecked(combo->currentData().toInt()==1);both->setChecked(combo->currentData().toInt()==2);
                    });
                } else {
                    const QList<int> values=f.id=="incomeRate"?QList<int>{25,15,5}:QList<int>{1,0};
                    const QStringList titles=f.id=="incomeRate"?QStringList{QStringLiteral("一般企业(所得税25%)"),QStringLiteral("高新企业(所得税15%)"),QStringLiteral("小微企业(所得税5%)")}:
                        QStringList{QStringLiteral("一般纳税人"),QStringLiteral("小规模纳税人")};
                    for(int option=0;option<values.size();++option) {
                        QRadioButton* radio=new QRadioButton(titles[option],cell);
                        radio->setObjectName("sampleChoice_"+f.id+"_"+QString::number(values[option]));
                        radio->setChecked(combo->currentData().toInt()==values[option]);
                        inputRow->addWidget(radio);
                        connect(radio,&QRadioButton::clicked,this,[combo,values,option](){combo->setCurrentIndex(combo->findData(values[option]));});
                        connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[combo,radio,values,option](){radio->setChecked(combo->currentData().toInt()==values[option]);});
                    }
                    inputRow->addStretch();
                }
            } else {
                inputRow->addWidget(input,1);
                if(f.id=="gross" || f.kind==SmartTaxField::Money) {
                    QLabel* suffix=Label(m_currentUnit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"),"smartTaxSampleUnit",cell);
                    if(scenario.id=="annual-planning")suffix->setFixedWidth(30);
                    inputRow->addWidget(suffix);
                } else if(f.id=="months") {
                    QLabel* suffix=Label(QStringLiteral("月"),"smartTaxSampleUnit",cell);
                    if(scenario.id=="annual-planning")suffix->setFixedWidth(30);
                    inputRow->addWidget(suffix);
                }
                else if(f.kind==SmartTaxField::Number && f.id!="months") inputRow->addWidget(Label(QStringLiteral("%"),"smartTaxSampleUnit",cell));
            }
        } else {
            label->setFixedWidth(132);
            inputRow->addWidget(label);
            inputRow->addWidget(input,1);
            if(scenario.id=="people-planning" && (f.kind==SmartTaxField::Money || f.id=="months")) {
                QLabel* unit=Label(f.id=="months"?QStringLiteral("月"):
                    m_currentUnit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"),
                    "smartTaxPeopleUnit",cell);
                unit->setObjectName("smartTaxPeopleUnit_"+f.id);
                inputRow->setSpacing(4);
                unit->setWordWrap(false);
                unit->setStyleSheet(QStringLiteral("color:#163A5F;font-size:13px;"));
                unit->setFixedWidth(unit->fontMetrics().width(unit->text())+2);
                inputRow->addWidget(unit);
                if(f.kind==SmartTaxField::Money)
                    connect(m_unit,QOverload<int>::of(&QComboBox::currentIndexChanged),unit,[this,unit](int){
                        unit->setText(m_currentUnit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"));
                        unit->setFixedWidth(unit->fontMetrics().width(unit->text())+2);
                    });
            }
            if(scenario.id=="income-forms" || scenario.id=="intermediary") {
                static const QMap<QString,QString> originalUnits={
                    {"gross",QStringLiteral("元")},{"social",QStringLiteral("元")},
                    {"fund",QStringLiteral("元")},{"special",QStringLiteral("元")},
                    {"assessedRate",QStringLiteral("%")},
                    {"exemptAmount",QStringLiteral("元/月")},{"cost",QStringLiteral("元")}};
                static const QMap<QString,QString> intermediaryUnits={
                    {"assessedRate",QStringLiteral("%")},{"exemptAmount",QStringLiteral("元/月")},
                    {"cost",QStringLiteral("元")},
                    {"partnershipCost",QStringLiteral("元")},{"companyCost",QStringLiteral("元")},
                    {"bossSalary",QStringLiteral("元")}};
                const QString unitText=scenario.id=="intermediary"?
                    intermediaryUnits.value(f.id):originalUnits.value(f.id);
                if(!unitText.isEmpty()) {
                    QLabel* unit=Label(unitText,"smartTaxOriginalUnit",cell);
                    unit->setObjectName("smartTaxOriginalUnit_"+f.id);
                    QFont font=unit->font();font.setPixelSize(12);unit->setFont(font);
                    unit->setStyleSheet(QStringLiteral("color:#163A5F;"));
                    unit->setWordWrap(false);unit->setFixedWidth(unit->fontMetrics().width(unitText)+2);
                    unit->setAccessibleName(f.label+QStringLiteral("单位：")+unitText);
                    inputRow->addWidget(unit);
                }
            }
        }
        const bool peopleFieldAction=scenario.id=="people-planning" &&
            (f.id=="social" || f.id=="special");
        const bool internetLaborFieldAction=scenario.id=="internet-labor" &&
            (f.id=="social" || f.id=="special");
        const bool annualFieldAction=scenario.id=="annual-planning" &&
            (f.id=="gross" || f.id=="social" || f.id=="special");
        const bool incomeFormsFieldAction=scenario.id=="income-forms" &&
            (f.id=="social" || f.id=="special");
        const bool intermediaryDeduction=scenario.id=="intermediary" && f.id=="special";
        const bool intermediarySocial=scenario.id=="intermediary" && f.id=="social";
        if(!companyClosure && scenario.id!="boss-income" && scenario.id!="invoice-uplift" && !dualVat && scenario.id!="property-sale" && (scenario.id!="intermediary" || intermediaryDeduction || intermediarySocial) &&
            (scenario.id!="annual-planning" || annualFieldAction) &&
            (scenario.id!="income-forms" || incomeFormsFieldAction) &&
            (scenario.id!="people-planning" || peopleFieldAction) &&
            (scenario.id!="internet-labor" || internetLaborFieldAction)) {
            auto help=new QToolButton(cell);help->setText("?");help->setObjectName("smartTaxFieldHelp_"+f.id);
            if(intermediaryDeduction || intermediarySocial) {
                help->setText(QString());help->setIcon(FieldIcons::edit());
                help->setIconSize(QSize(18,18));help->setFixedSize(20,20);
                help->setStyleSheet(QStringLiteral("QToolButton{background:transparent;border:0;padding:0;}"));
                help->setAccessibleName(intermediarySocial?QStringLiteral("编辑每月社保公积金"):QStringLiteral("编辑月度专项附加扣除"));
                help->setToolTip(intermediarySocial?QStringLiteral("配置地区社保与公积金"):QStringLiteral("配置月度专项附加扣除"));inputRow->addWidget(help);
                connect(help,&QToolButton::clicked,this,intermediarySocial?
                    &SmartTaxWorkspace::OpenIntermediarySocialContribution:&SmartTaxWorkspace::OpenIntermediaryDeductionItems);
                if(intermediaryDeduction)connect(qobject_cast<QLineEdit*>(input),&QLineEdit::textEdited,this,[this](){m_intermediaryDeductions=DeductionSnapshot();});
            } else if(internetLaborFieldAction) {
                help->setText(QString());help->setIcon(FieldIcons::edit());
                help->setIconSize(QSize(18,18));help->setFixedSize(20,20);
                help->setStyleSheet(QStringLiteral("QToolButton{background:transparent;border:0;padding:0;}"));
                help->setAccessibleName(QStringLiteral("编辑")+f.label);
                const bool socialAction=f.id=="social";
                help->setToolTip(socialAction?QStringLiteral("配置地区社保与公积金"):
                    QStringLiteral("配置专项附加扣除"));
                inputRow->addWidget(help);
                connect(help,&QToolButton::clicked,this,socialAction?
                    &SmartTaxWorkspace::OpenInternetLaborSocialContribution:
                    &SmartTaxWorkspace::OpenInternetLaborDeductionItems);
                if(!socialAction)connect(qobject_cast<QLineEdit*>(input),&QLineEdit::textChanged,this,[this](){
                    m_internetLaborDeductions=DeductionSnapshot();
                });
            } else if(incomeFormsFieldAction) {
                help->setText(QString());help->setIcon(FieldIcons::edit());
                help->setIconSize(QSize(18,18));help->setFixedSize(20,20);
                help->setStyleSheet(QStringLiteral("QToolButton{background:transparent;border:0;padding:0;}"));
                help->setAccessibleName(QStringLiteral("编辑")+f.label);
                const bool socialAction=f.id=="social";
                help->setToolTip(socialAction?QStringLiteral("配置地区社保与公积金"):
                    QStringLiteral("配置月度专项附加扣除"));
                inputRow->addWidget(help);
                connect(help,&QToolButton::clicked,this,socialAction?
                    &SmartTaxWorkspace::OpenIncomeFormsSocialContribution:&SmartTaxWorkspace::OpenIncomeFormsDeductionItems);
                if(!socialAction)connect(qobject_cast<QLineEdit*>(input),&QLineEdit::textChanged,this,[this](){
                    m_incomeFormsDeductions=DeductionSnapshot();
                });
            } else if(annualFieldAction || peopleFieldAction) {
                const bool edit=f.id!="gross";
                help->setText(QString());help->setIcon(edit?FieldIcons::edit():FieldIcons::help());
                help->setIconSize(peopleFieldAction?QSize(18,18):QSize(20,20));
                help->setFixedSize(peopleFieldAction?QSize(20,20):QSize(24,28));
                help->setStyleSheet(QStringLiteral("QToolButton{background:transparent;border:0;padding:0;}"));
                help->setAccessibleName((edit?QStringLiteral("编辑"):QStringLiteral("查看"))+f.label);
                const bool socialAction=f.id=="social";
                const bool deductionAction=f.id=="special";
                help->setAccessibleDescription(socialAction?QStringLiteral("打开社保公积金配置窗口"):deductionAction?QStringLiteral("打开扣除项配置窗口"):
                    QStringLiteral("播放工资收入的6个部分"));
                help->setToolTip(socialAction?QStringLiteral("配置地区社保与公积金"):deductionAction?QStringLiteral("配置扣除项明细"):
                    help->accessibleName());
                if (!edit) OriginalHelp::BindIcon(help,"gzzc");
                inputRow->addWidget(help);
                if(socialAction)connect(help,&QToolButton::clicked,this,&SmartTaxWorkspace::OpenSocialContribution);
                if(deductionAction) {
                    connect(help,&QToolButton::clicked,this,&SmartTaxWorkspace::OpenDeductionItems);
                    if(peopleFieldAction)connect(qobject_cast<QLineEdit*>(input),&QLineEdit::textEdited,this,[this](){
                        m_peopleDeductions=DeductionSnapshot();
                        ComputedFieldStyle::Manual(qobject_cast<QLineEdit*>(m_inputs.value("special")));
                    });
                    else connect(qobject_cast<QLineEdit*>(input),&QLineEdit::textChanged,this,[this](){
                        m_deductions=DeductionSnapshot();
                        ComputedFieldStyle::Manual(qobject_cast<QLineEdit*>(m_inputs.value("special")));
                    });
                }
            } else {
                help->setAccessibleName(QStringLiteral("查看%1帮助").arg(f.label));
                help->setToolTip(help->accessibleName());
                if(sample && scenario.id=="invoice-uplift") {
                    help->setFixedSize(17,17);
                    help->setStyleSheet(QStringLiteral("QToolButton{background:#D42B48;color:white;border:0;border-radius:8px;font-size:12px;font-weight:bold;padding:0;}"));
                    const int labelStart=choiceGroup?0:25;
                    const int labelEnd=choiceGroup?115:326;
                    const int x=qMin(labelStart+QFontMetrics(label->font()).width(display)+10,labelEnd-17);
                    help->move(x,8);help->raise();
                } else if(!sample || f.id!="linked") inputRow->addWidget(help);
                else help->hide();
                connect(help,&QToolButton::clicked,this,[this,scenario,f](){OpenHelp(scenario,"field-"+f.id);});
            }
        } else if(scenario.id=="annual-planning" && f.id!="linked") {
            QWidget* actionSlot=new QWidget(cell);actionSlot->setObjectName("smartTaxAnnualActionSlot_"+f.id);
            actionSlot->setFixedSize(24,28);inputRow->addWidget(actionSlot);
        }
        cellLayout->addLayout(inputRow);
        if(sample && ((scenario.id=="invoice-uplift" && (f.id=="gross" || f.id=="invoiceType" || f.id=="region" || f.id=="burden")) ||
            (scenario.id=="annual-planning" && f.id=="gross"))) {
            QLabel* required=new QLabel(QStringLiteral("*"),cell);
            required->setStyleSheet(QStringLiteral("color:#E82943;font-size:18px;border:0;background:transparent;"));
            required->setFixedSize(12,22);required->move(0,5);required->raise();
        }
        QLabel* error=Label(QString(),"smartTaxInlineError",cell);
        error->hide(); cellLayout->addWidget(error);
        m_fieldErrors.insert(f.id,error);
        m_inputs.insert(f.id,input); m_fieldCells.insert(f.id,cell); m_fieldLabels.insert(f.id,label);
    }
    if(scenario.id=="company-closure") {
        m_detail->setProperty("layoutMode","company-closure");
        m_description->setText(QStringLiteral("中小企业注销要缴哪些税？"));
        m_description->setAlignment(Qt::AlignHCenter);
        m_description->setStyleSheet(QStringLiteral("color:#164B82;font-size:18px;font-weight:700;"));
        m_form->setSpacing(4);
        QWidget* groups=new QWidget(m_inputForm);groups->setObjectName("companyClosureGroups");
        auto* groupsLayout=new QVBoxLayout(groups);
        groupsLayout->setContentsMargins(0,0,0,0);groupsLayout->setSpacing(8);
        m_form->addWidget(groups);
        auto* instruction=Label(QStringLiteral("导入资产负债表自动回填，或手工填写期末余额（单位：元）"),"companyClosureInstruction",groups);
        instruction->setAlignment(Qt::AlignCenter);groupsLayout->addWidget(instruction);
        auto tutorial=new QPushButton(QStringLiteral("如何在电子税局下载财务报表"),groups);
        tutorial->setObjectName("closureDownloadTutorial");
        tutorial->setFlat(true);
        tutorial->setStyleSheet(QStringLiteral("QPushButton{background:transparent;border:0;padding:0 2px;}"
                                              "QPushButton:focus{border:1px dotted #1768B3;}"));
        OriginalHelp::Bind(tutorial,"xzbb");
        groupsLayout->addWidget(tutorial,0,Qt::AlignHCenter);
        QWidget* conditions=new QWidget(groups);conditions->setObjectName("companyClosureSection_0");
        auto* conditionRow=new QHBoxLayout(conditions);
        conditionRow->setContentsMargins(0,0,0,4);conditionRow->setSpacing(8);
        QWidget* importSlot=new QWidget(conditions);importSlot->setObjectName("companyClosureImportSlot");
        auto* importLayout=new QVBoxLayout(importSlot);importLayout->setContentsMargins(0,0,0,0);
        conditionRow->addWidget(importSlot,1);
        const QMap<QString,QString> conditionLabels={{"taxpayer",QStringLiteral("企业类型")},
            {"enterprise",QStringLiteral("企业属性")},{"region",QStringLiteral("所在地区")}};
        for(const QString& id:{QStringLiteral("taxpayer"),QStringLiteral("enterprise"),QStringLiteral("region")}) {
            m_fieldLabels.value(id)->setText(conditionLabels.value(id));
            m_fieldLabels.value(id)->setFixedWidth(56);
            m_fieldLabels.value(id)->setWordWrap(false);
            auto* choice=qobject_cast<QComboBox*>(m_inputs.value(id));
            choice->ensurePolished();int textWidth=0;
            for(int index=0;index<choice->count();++index)
                textWidth=qMax(textWidth,choice->fontMetrics().width(choice->itemText(index)));
            choice->setMinimumWidth(textWidth+40);
            choice->setSizeAdjustPolicy(QComboBox::AdjustToContents);
            conditionRow->addWidget(m_fieldCells.value(id));
        }
        groupsLayout->addWidget(conditions);
        const QList<QStringList> balances={
            {"cash","receivables","inventory","fixedAssets","intangibles","otherReceivables","totalAssets"},
            {"shortLoans","longLoans","payables","payroll","taxPayable","otherPayables","totalLiabilities"},
            {"capital","capitalReserve","surplusReserve","retainedProfit"}};
        const QStringList titles={QStringLiteral("资产类"),QStringLiteral("负债类"),QStringLiteral("所有者权益")};
        for(int index=0;index<balances.size();++index) {
            auto* section=new QWidget(groups);section->setObjectName("companyClosureSection_"+QString::number(index+1));
            auto* sectionLayout=new QHBoxLayout(section);
            sectionLayout->setContentsMargins(0,8,0,8);sectionLayout->setSpacing(16);
            auto* heading=Label(titles.at(index),"smartTaxGroupTitle",section);
            heading->setFixedWidth(84);heading->setAlignment(Qt::AlignCenter);sectionLayout->addWidget(heading);
            auto* fields=new QWidget(section);
            fields->setProperty("fieldIds",balances.at(index));fields->setProperty("columns",3);
            auto* grid=new QGridLayout(fields);grid->setContentsMargins(0,0,0,0);
            grid->setHorizontalSpacing(16);grid->setVerticalSpacing(8);
            int position=0;
            for(const QString& id:balances.at(index)) {
                QLabel* label=m_fieldLabels.value(id);
                for(const SmartTaxField& field:scenario.fields)if(field.id==id)label->setText(field.label);
                label->setFixedWidth(84);label->setWordWrap(false);
                auto* input=m_inputs.value(id);
                input->setMinimumWidth(input->fontMetrics().width(QStringLiteral("-1000000000.00"))+24);
                auto* cellLayout=qobject_cast<QVBoxLayout*>(m_fieldCells.value(id)->layout());
                auto* row=qobject_cast<QHBoxLayout*>(cellLayout->itemAt(0)->layout());
                auto* unit=Label(QStringLiteral("元"),"companyClosureYuan",m_fieldCells.value(id));
                unit->setFixedWidth(16);row->addWidget(unit);
                grid->addWidget(m_fieldCells.value(id),position/3,position%3);++position;
            }
            sectionLayout->addWidget(fields,1);groupsLayout->addWidget(section);m_fieldGrids<<grid;
            auto* divider=new QFrame(groups);divider->setFrameShape(QFrame::HLine);
            divider->setStyleSheet(QStringLiteral("color:#C5D5E5;"));groupsLayout->addWidget(divider);
        }
    } else ArrangeFields();
    if(multiSource) {
        m_form->addWidget(m_actionRowHost);
        m_result->setFixedHeight(282);
        m_form->addWidget(m_result);
        auto footer=new QWidget(m_inputForm);footer->setObjectName("multiSourceFooter");
        auto footerLayout=new FooterReading::Row(footer);
        footerLayout->setContentsMargins(0,0,0,0);footerLayout->setSpacing(6);
        const QList<QPair<QString,QString>> links={
            {QStringLiteral("签订劳务合同"),QStringLiteral("labor-contract-category")},
            {QStringLiteral("劳务报酬8项证据链"),"original:lwbczjl"},
            {QStringLiteral("工资和劳务报酬6大差异"),"original:gzvslwbc"},
            {QStringLiteral("一家公司能同时领工资+劳务报酬吗?"),"original:gzandlwbc"},
            {QStringLiteral("手机上代开劳务报酬发票"),"original:lwbckp"}};
        for(const auto& item:links) {
            auto link=footerLink(item.first,item.second=="labor-contract-category"?QString():item.second,footer);
            if (item.second=="original:lwbczjl") {
                const QString hint=QStringLiteral("一个人在多家公司上班的 4 点注意事项：打开劳务报酬 8 项证据链");
                link->setToolTip(hint);
                link->setAccessibleDescription(hint);
            }
            if(item.second=="labor-contract-category") {
                link->setProperty("resourceId",item.second);
                BindBusinessDocument(link,"lwht");
            }
            footerLayout->addWidget(link);m_footerLinks<<link;
        }
        m_form->addWidget(footer);
        m_openReport->setStyleSheet(QStringLiteral("QPushButton#smartTaxOpenReport{background:transparent;border:0;color:#1768B3;text-decoration:underline;font-weight:600;font-size:14px;min-height:0;max-height:20px;padding:0;}"));
        m_openReport->setFixedHeight(20);
        m_form->addWidget(m_openReport,0,Qt::AlignRight);
    }
    if(sample) {
        m_description->setText(scenario.id=="invoice-uplift"?QStringLiteral("开票加点测算"):
            scenario.id=="annual-planning"?QStringLiteral("根据年薪总收入，设计“月工资+年终奖”发放方案"):
            QStringLiteral("之前与客户协商好了产品价格，现客户要求按协商的价格开票，要另外加收几个点，才能确保到手利润一致"));
        m_inputTitle->setText(scenario.id=="annual-planning"?
            QStringLiteral("直接输入税前年收入总额，点击【测算】按钮，获取工资和年终奖发放方案"):QString());
        m_inputTitle->setVisible(scenario.id=="annual-planning");
        m_inputTitle->setAlignment(Qt::AlignHCenter);
        m_resultTitle->setText(scenario.id=="annual-planning"?QStringLiteral("结果："):QString());
        m_resultTitle->setVisible(scenario.id=="annual-planning");
        m_result->setMinimumHeight(scenario.id=="annual-planning"?130:160);
        m_result->setMaximumHeight(scenario.id=="annual-planning"?130:QWIDGETSIZE_MAX);
    }
    if(scenario.id=="company-closure"){
        auto* importSlot=findChild<QWidget*>("companyClosureImportSlot");
        auto import=new QPushButton(QStringLiteral("一键从【资产负债表】导入以下数据"),importSlot);
        import->setObjectName("closureImportBalances");importSlot->layout()->addWidget(import);
        m_supportRow->hide();m_status->hide();
        m_calculate->setText(QStringLiteral("出具注销算税报告"));
        m_calculate->setAccessibleName(m_calculate->text());
        m_clearResult->setText(QStringLiteral("清空以上内容"));
        findChild<QPushButton*>("smartTaxReset")->hide();
        m_actionLead->setFixedWidth(0);m_actionGap->setFixedWidth(48);
        auto* actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());
        actions->setStretch(0,1);actions->setStretch(actions->count()-1,1);
        m_calculate->setFixedWidth(180);m_clearResult->setFixedWidth(180);
        auto* footer=new QWidget(m_inputForm);footer->setObjectName("companyClosureFooter");
        auto* links=new FooterReading::Row(footer);links->setContentsMargins(0,12,0,0);
        const QList<QPair<QString,QString>> topics = {{QStringLiteral("企业注销流程"),"original:zxlc"},
            {QStringLiteral("注销要关注哪些财务指标？"),"original:zxzb"},{QStringLiteral("注销债务偿还顺序"),"original:chsx"}};
        for (const auto& topic : topics) links->addWidget(footerLink(topic.first,topic.second,footer));
        m_form->addWidget(m_actionRowHost);m_form->addWidget(footer);
        connect(import,&QPushButton::clicked,this,[this](){
            if(m_authorization && !m_authorization->Allows("smart-tax"))return;
            const auto revision=m_revision;
            auto fileOptions=QFileDialog::Options();
            if(QApplication::testAttribute(Qt::AA_DontUseNativeDialogs))fileOptions|=QFileDialog::DontUseNativeDialog;
            const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("选择注销时点的财报"),QString(),"Financial statements (*.xlsx *.xls *.pdf)",nullptr,fileOptions);
            if(path.isEmpty())return;
            if(revision!=m_revision || CurrentScenario().id!="company-closure" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
            ClosureBalanceImportDialog dialog(this);dialog.SetAuthorization(m_authorization);
            if(!dialog.Start(path))return;
            if(dialog.exec()!=QDialog::Accepted){
                if(revision==m_revision && CurrentScenario().id=="company-closure" &&
                    (!m_authorization || m_authorization->Allows("smart-tax")) && !dialog.Error().isEmpty()) {
                    m_status->setText(dialog.Error());m_status->show();
                }
                return;
            }
            if(revision!=m_revision || CurrentScenario().id!="company-closure" || (m_authorization && !m_authorization->Allows("smart-tax"))){
                if(CurrentScenario().id=="company-closure" && (!m_authorization || m_authorization->Allows("smart-tax"))) {
                    m_status->setText(QStringLiteral("输入已变化，本次导入未回填，请重新导入。"));m_status->show();
                }
                return;
            }
            const auto values=dialog.Values();
            for(const auto& field:CurrentScenario().fields)if(field.kind==SmartTaxField::Money){
                auto edit=qobject_cast<QLineEdit*>(m_inputs.value(field.id));if(!edit)continue;
                edit->setText(QString::number(values.value(field.id,0),'f',2));
            }
            Invalidate();m_status->setText(QStringLiteral("已按元回填18项，金额四舍五入到分，空白或缺项已填0。"));m_status->show();
        });
    }
    if(batch)BuildBatchPlanningPanel();
    if(!scenario.recordColumns.isEmpty() && !batch) {
        QWidget* resultHeading=new QWidget(m_inputForm);
        QHBoxLayout* headingLayout=new QHBoxLayout(resultHeading);
        headingLayout->setContentsMargins(0,0,0,0);
        QLabel* personTitle=Label(scenario.id=="people-planning"?QStringLiteral("1个人领取收入的情况"):
            Presentation(scenario.id).value("resultTitle").toString(QStringLiteral("计算结果")),
            "smartTaxGroupTitle",resultHeading);
        if(scenario.id=="people-planning")personTitle->setFixedWidth(183);
        headingLayout->addWidget(personTitle,scenario.id=="people-planning"?0:1);
        if(scenario.id!="people-planning") {
            QPushButton* resultMenu=new QPushButton(QStringLiteral("测算单操作"),resultHeading);
            resultMenu->setObjectName("smartTaxRecordResultMenu");
            headingLayout->addWidget(resultMenu);
            connect(resultMenu,&QPushButton::clicked,this,[this,resultMenu](){
                QMenu menu(resultMenu);
                for(QPushButton* button:{m_copy,m_export,m_openReport}) {
                    QAction* action=menu.addAction(button->text());
                    action->setEnabled(button->isEnabled());
                    connect(action,&QAction::triggered,button,&QPushButton::click);
                }
                menu.exec(resultMenu->mapToGlobal(QPoint(0,resultMenu->height())));
            });
        }
        if(scenario.id=="people-planning") {
            m_peopleSync=new QCheckBox(QStringLiteral("将这1个人的信息，自动同步到下方多人处，并显示在第1行"),resultHeading);
            m_peopleSync->setObjectName("smartTaxPeopleSync");
            m_peopleSync->setStyleSheet(QStringLiteral("color:#164B82;font-size:12px;"));
            m_peopleSync->setChecked(true);
            headingLayout->addWidget(m_peopleSync);
        }
        if(scenario.id=="people-planning")headingLayout->addStretch();
        m_form->addWidget(resultHeading);
        if(scenario.id=="people-planning")
            if(QWidget* deductions=m_inputForm->findChild<QWidget*>("smartTaxPeopleDeductions"))
                m_form->addWidget(deductions);
        if(scenario.id=="people-planning") {
            m_peopleResultVerticalPolicy=m_result->verticalScrollBarPolicy();
            m_peopleFormVerticalPolicy=m_formScroll->verticalScrollBarPolicy();
            m_peopleFormContentsSpacing=m_formScroll->widget()->layout()->spacing();
            m_peopleResultMinimumHeight=m_result->minimumHeight();
            m_peopleResultMaximumHeight=m_result->maximumHeight();
            m_peopleResultTextWidth=m_result->document()->textWidth();
            m_peopleResultDocumentMargin=m_result->document()->documentMargin();
            m_result->document()->setDocumentMargin(8);
            m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            m_formScroll->widget()->layout()->setSpacing(0);
            m_form->setSpacing(6);
            m_result->installEventFilter(this);
        }
        m_result->setFixedHeight(scenario.id=="people-planning"?110:55);
        m_form->addWidget(m_result);
        m_result->show();
        QWidget* panel=new QWidget(this);QVBoxLayout* layout=new QVBoxLayout(panel);layout->setContentsMargins(0,0,0,0);layout->setSpacing(4);
        const bool peopleRecords=scenario.id=="people-planning";
        QLabel* recordTitle=Label(scenario.id=="people-planning"?QStringLiteral("多人领取收入的情况"):
            Presentation(scenario.id).value("recordColumns").toObject().value("title").toString(),
            "smartTaxGroupTitle",panel);
        QHBoxLayout* peopleHeading=nullptr;
        if(peopleRecords) {
            layout->setAlignment(Qt::AlignTop);
            layout->setContentsMargins(0,9,0,0);
            peopleHeading=new QHBoxLayout;
            peopleHeading->setContentsMargins(0,0,0,0);
            peopleHeading->setSpacing(6);
            recordTitle->setFixedWidth(170);
            recordTitle->setStyleSheet(QStringLiteral("color:#164B82;font-size:16px;font-weight:600;padding-top:0;"));
            peopleHeading->addWidget(recordTitle);
        } else layout->addWidget(recordTitle);
        m_records=peopleRecords?static_cast<QTableWidget*>(new PeopleRecordTable(panel)):
            new QTableWidget(0,scenario.recordColumns.size()+1,panel);
        m_records->setObjectName("smartTaxRecords");
        m_records->setFixedHeight(scenario.id=="people-planning"?242:120);
        m_records->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        m_records->horizontalHeader()->setMinimumSectionSize(40);
        m_records->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_records->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        QStringList headers;
        if(peopleRecords) {
            m_records->setStyleSheet(QStringLiteral("QTableWidget{font-size:14px;}"
                "QHeaderView::section{background:#DDEBFA;color:#164B82;font-size:13px;}"));
            m_records->setProperty("peopleUnitDecimals",m_currentUnit==SmartTaxRequest::Yuan?2:6);
            QTableWidget* peopleTable=m_records;
            connect(m_unit,QOverload<int>::of(&QComboBox::currentIndexChanged),peopleTable,[this,peopleTable](int){
                peopleTable->setProperty("peopleUnitDecimals",m_currentUnit==SmartTaxRequest::Yuan?2:6);
                peopleTable->viewport()->update();
            });
            m_records->verticalHeader()->setDefaultSectionSize(35);
            static_cast<PeopleRecordTable*>(m_records)->SetAddPerson([this](){AddRecord();});
            headers=QStringList{QStringLiteral("月社保"),QStringLiteral("月公积金"),QStringLiteral("月附加扣除"),
                QStringLiteral("人员名称"),QStringLiteral("发月工资"),QStringLiteral("发年终奖"),
                QStringLiteral("缴个税金额"),QStringLiteral("税负率"),QStringLiteral("税后到手"),
                QStringLiteral("单位支出"),QStringLiteral("序号")};
            m_records->setColumnHidden(3,true); // Keep the optional name in the request/draft model.
            m_records->horizontalHeader()->moveSection(10,0);
            m_records->verticalHeader()->hide();
            m_records->setToolTip(QStringLiteral("白色列填写扣除；浅蓝列显示测算结果。右键可编辑人员名称。"));
            m_records->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(m_records,&QTableWidget::customContextMenuRequested,this,[this](const QPoint& point){
                const int row=m_records->rowAt(point.y());
                QMenu menu(m_records);
                QAction* rename=menu.addAction(QStringLiteral("编辑人员名称"));rename->setEnabled(row>=0);
                QAction* removeOne=menu.addAction(QStringLiteral("删除此人"));
                removeOne->setEnabled(row>=0 && (!m_peopleSync || !m_peopleSync->isChecked() || row>0));
                menu.addSeparator();
                QAction* templateAction=menu.addAction(QStringLiteral("下载表格模板"));
                QAction* importAction=menu.addAction(QStringLiteral("导入 Excel / CSV"));
                QAction* chosen=menu.exec(m_records->viewport()->mapToGlobal(point));
                if(chosen==templateAction) {if(QPushButton* button=findChild<QPushButton*>("smartTaxTemplate"))button->click();return;}
                if(chosen==importAction) {if(m_recordImport)m_recordImport->click();return;}
                if(chosen==removeOne) {m_records->removeRow(row);RefreshRecordPage();Invalidate();return;}
                if(chosen!=rename)return;
                bool accepted=false;
                const QString value=QInputDialog::getText(this,QStringLiteral("人员名称"),
                    QStringLiteral("名称（选填）"),QLineEdit::Normal,m_records->item(row,3)->text(),&accepted);
                if(accepted)m_records->item(row,3)->setText(value);
            });
        } else {for(const auto& f:scenario.recordColumns)headers<<f.label;headers<<QStringLiteral("名称（选填）");}
        m_records->setHorizontalHeaderLabels(headers);
        layout->addWidget(m_records);
        QPushButton* tableHelp=nullptr;
        if(!peopleRecords) {
            tableHelp=new QPushButton(QStringLiteral("表格填写帮助"),panel);tableHelp->setObjectName("smartTaxRecordHelp");
            connect(tableHelp,&QPushButton::clicked,this,[this,scenario](){OpenHelp(scenario,"record-"+scenario.recordColumns.first().id);});
            connect(m_records->horizontalHeader(),&QHeaderView::sectionDoubleClicked,this,[this,scenario](int column){if(column<scenario.recordColumns.size())OpenHelp(scenario,"record-"+scenario.recordColumns[column].id);});
        }
        QHBoxLayout* actions=peopleRecords?peopleHeading:new QHBoxLayout;
        QPushButton* add=new QPushButton(scenario.id=="monthly-payroll"?QStringLiteral("添加月份"):scenario.id=="capital-reduction"?QStringLiteral("添加股东"):QStringLiteral("添加人员"),panel);add->setObjectName("smartTaxAddRecord");
        QPushButton* remove=new QPushButton(peopleRecords?QStringLiteral("清空人员"):QStringLiteral("删除选中行"),panel);remove->setObjectName("smartTaxRemoveRecord");
        if(peopleRecords) {
            add->setFixedWidth(85);remove->setFixedWidth(95);
            actions->addWidget(add);actions->addSpacing(34);actions->addWidget(remove);actions->addStretch();
            layout->insertLayout(0,actions);
            QWidget* guidance=new QWidget(panel);guidance->setFixedHeight(15);
            QHBoxLayout* guidanceRow=new QHBoxLayout(guidance);
            guidanceRow->setContentsMargins(0,0,0,0);guidanceRow->setSpacing(0);
            QLabel* hint=Label(QStringLiteral("注意：双击某条记录可修改人员信息，右键可删除单条记录　最多允许添加5个人员信息"),
                "smartTaxPeopleHint",guidance);
            hint->setStyleSheet(QStringLiteral("color:#1768B3;font-size:12px;"));
            hint->setWordWrap(false);
            guidanceRow->addWidget(hint,1);
            QLabel* count=Label(QString(),"smartTaxPeopleCount",guidance);
            count->setStyleSheet(QStringLiteral("color:#164B82;font-size:12px;font-weight:600;"));
            count->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
            count->setWordWrap(false);count->setFixedWidth(110);
            guidanceRow->addWidget(count);
            layout->insertWidget(1,guidance);
        } else {actions->addWidget(add);actions->addWidget(remove);actions->addWidget(tableHelp);}
        QHBoxLayout* secondary=peopleRecords?new QHBoxLayout:actions;
        m_recordPrevious=new QPushButton(QStringLiteral("上一页"),panel);
        m_recordPrevious->setObjectName("smartTaxRecordPrevious");
        m_recordPageLabel=Label(QString(),"smartTaxRecordPage",panel);
        m_recordNext=new QPushButton(QStringLiteral("下一页"),panel);
        m_recordNext->setObjectName("smartTaxRecordNext");
        secondary->addWidget(m_recordPrevious);secondary->addWidget(m_recordPageLabel);
        secondary->addWidget(m_recordNext);
        connect(m_recordPrevious,&QPushButton::clicked,this,[this](){--m_recordPage;RefreshRecordPage();});
        connect(m_recordNext,&QPushButton::clicked,this,[this](){++m_recordPage;RefreshRecordPage();});
        m_form->addWidget(panel);connect(add,&QPushButton::clicked,this,&SmartTaxWorkspace::AddRecord);
        if(peopleRecords) {
            connect(m_peopleSync,&QCheckBox::toggled,this,[this](bool checked){
                if(checked) {
                    const int previous=m_records->rowCount();
                    if(previous>=5) {
                        const QSignalBlocker blocker(m_peopleSync);
                        m_peopleSync->setChecked(false);
                        m_status->setText(QStringLiteral("最多 5 人；请先删除一人再启用同步。"));
                        return;
                    }
                    AddRecord();
                    const QSignalBlocker blocker(m_records);
                    for(int row=previous;row>0;--row)
                        for(int col=0;col<4;++col)
                            m_records->item(row,col)->setText(m_records->item(row-1,col)->text());
                    m_records->item(0,3)->setText(QString());
                    SyncPeopleDeductions();
                } else if(m_records->rowCount()>0) m_records->removeRow(0);
                RefreshRecordPage();Invalidate();
            });
            for(const char* id:{"social","fund","special"})
                if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(id)))
                    connect(edit,&QLineEdit::textChanged,this,[this](){SyncPeopleDeductions();});
        }
        connect(remove,&QPushButton::clicked,this,[this](){
            if(CurrentScenario().id=="people-planning") {
                const QSignalBlocker blocker(m_records);
                m_records->setRowCount(m_peopleSync && m_peopleSync->isChecked()?1:0);
                SyncPeopleDeductions();
                RefreshRecordPage();Invalidate();
            } else {const int row=m_records->currentRow();if(row>=0){m_records->removeRow(row);RefreshRecordPage();Invalidate();}}
        });
        connect(m_records,&QTableWidget::cellChanged,this,&SmartTaxWorkspace::Invalidate);
        AddRecord();if(peopleRecords)SyncPeopleDeductions();else AddRecord();
        QPushButton* download=new QPushButton(QStringLiteral("下载表格模板"),panel);download->setObjectName("smartTaxTemplate");
        m_recordImport=new QPushButton(QStringLiteral("导入 Excel / CSV"),panel);m_recordImport->setObjectName("smartTaxImport");m_recordImport->setEnabled(!m_importWorker);
        secondary->addWidget(download);secondary->addWidget(m_recordImport);secondary->addStretch();
        if(peopleRecords) {
            download->hide();m_recordImport->hide();
            layout->addLayout(secondary);
            layout->addSpacing(8);
        } else layout->addLayout(actions);
        m_recordImport->setToolTip(scenario.id=="monthly-payroll"?
            QStringLiteral("导入金额固定为元；按本页模板填写同一员工的连续月份（最多 12 行）。无金额请填 0，月份不能缺失或重复。前期累计金额在上方填写。"):
            QStringLiteral("导入金额固定为元；支持本页模板及原版批量工资、减资模板。"));
        connect(download,&QPushButton::clicked,this,[this](){const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存输入模板（元）"),CurrentScenario().title+QStringLiteral("_模板_元.csv"),"CSV (*.csv)");if(path.isEmpty())return;QSaveFile file(path);const auto bytes=SmartTaxTabularIo::Template(CurrentScenario());if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit())ShowError(QStringLiteral("模板保存失败：")+file.errorString());});
        connect(m_recordImport,&QPushButton::clicked,this,[this](){const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入输入表（金额单位：元）"),QString(),"Excel / CSV (*.xlsx *.xls *.csv)");if(!path.isEmpty())StartRecordImport(path);});
    }
    if(scenario.id=="equity-structure") {
        QWidget* panel=new QWidget(m_inputForm); panel->setObjectName("smartTaxEquityBoard");
        panel->setFixedHeight(554);
        QVBoxLayout* layout=new QVBoxLayout(panel); layout->setContentsMargins(0,0,0,0); layout->setSpacing(5);
        auto title=Label(QStringLiteral("拖动股东到方框内，填写股权比例，进行股权架构优劣势评估，以及获取推荐的股权架构模型"),"smartTaxGroupTitle",panel);
        title->setWordWrap(false);
        title->setStyleSheet(QStringLiteral("color:#164B82;font-size:16px;font-weight:700;padding-top:0px;"));
        layout->addWidget(title);
        auto instruction=new QHBoxLayout;
        auto instructionText=Label(QStringLiteral("注意填写的股权比例之和需为100%；如果要取消下方方框中的股东，可以在方框内卡片上鼠标右键点击，或将其拖入到方框以外的区域松开鼠标即可"),"smartTaxFieldLabel",panel);
        instructionText->setWordWrap(false);
        instructionText->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
        instructionText->setStyleSheet(QStringLiteral("color:#163A5F;font-size:15px;"));
        instructionText->setToolTip(instructionText->text());
        instruction->addWidget(instructionText,1);
        layout->addLayout(instruction);
        layout->addSpacing(1);
        QFrame* board=new EquityBoardFrame(panel);board->setObjectName("smartTaxEquityFrame");
        board->setStyleSheet(QStringLiteral("QFrame#smartTaxEquityFrame{background:#F2F7FD;border:1px solid #D3DDE7;border-radius:4px;}"));
        QVBoxLayout* boardLayout=new QVBoxLayout(board);
        boardLayout->setContentsMargins(10,9,10,12);boardLayout->setSpacing(0);
        m_shareholders=new QTableWidget(0,3,panel); m_shareholders->setObjectName("smartTaxShareholders");
        m_shareholders->setAccessibleName(QStringLiteral("股东身份、持股比例及合伙人角色"));
        m_shareholders->setHorizontalHeaderLabels({QStringLiteral("股东身份"),QStringLiteral("比例（%）"),QStringLiteral("合伙角色")});
        m_shareholders->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_shareholders->setSelectionMode(QAbstractItemView::SingleSelection);
        m_shareholders->hide(); // The table remains the request/draft model; the slot board is its visible editor.
        QHBoxLayout* kinds=new QHBoxLayout; kinds->setSpacing(8);kinds->addSpacing(38);
        const QStringList names={QStringLiteral("自然人"),QStringLiteral("有限公司"),
            QStringLiteral("个人独资"),QStringLiteral("合伙企业")};
        for(int kind=0;kind<names.size();++kind) {
            auto choice=new EquityKindCard(kind,board);
            kinds->addWidget(choice);
            connect(choice,&QPushButton::clicked,this,[this,kind](){
                if(m_shareholders->rowCount()>=10) { m_status->setText(QStringLiteral("原版最多支持 10 位股东。")); return; }
                AddShareholder();
                const int row=m_shareholders->rowCount()-1;
                qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->setCurrentIndex(kind);
                m_shareholders->setCurrentCell(row,0);
                RefreshEquityBoard();
            });
        }
        kinds->addStretch();boardLayout->addLayout(kinds);
        boardLayout->addSpacing(15);
        QHBoxLayout* slotLayout=new QHBoxLayout; slotLayout->setSpacing(3);
        for(int index=0;index<10;++index) {
            auto slot=new EquitySlotButton(index,board);slot->setFixedHeight(213);
            slotLayout->addWidget(slot,1);m_equitySlots<<slot;
            slot->onKindDropped=[this](int target,int kind){
                int row=EquityRowForSlot(target);
                if(row<0) {
                    const int before=m_shareholders->rowCount();
                    AddShareholder();
                    if(m_shareholders->rowCount()==before)return false;
                    row=m_shareholders->rowCount()-1;
                    m_shareholders->cellWidget(row,0)->setProperty("slotIndex",target);
                }
                qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->setCurrentIndex(kind);
                m_shareholders->setCurrentCell(row,0);RefreshEquityBoard();
                return true;
            };
            slot->onSlotDropped=[this](int source,int target){
                const int row=EquityRowForSlot(source);
                if(row<0)return false;
                if(source==target)return true;
                if(EquityRowForSlot(target)>=0) {
                    m_status->setText(QStringLiteral("该席位已有股东，请选择空位。"));
                    return false;
                }
                m_shareholders->cellWidget(row,0)->setProperty("slotIndex",target);
                m_shareholders->setCurrentCell(row,0);
                Invalidate();RefreshEquityBoard();
                return true;
            };
            slot->onEditRequested=[this](int target){
                const int row=EquityRowForSlot(target);
                if(row<0)return;
                auto share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1));
                bool ok=false;const double current=share->text().toDouble(&ok);
                const double value=QInputDialog::getDouble(this,QStringLiteral("设置股东持股比例"),
                    QStringLiteral("第 %1 位股东持股比例（%）").arg(target+1),ok?current:0,0,100,2,&ok);
                if(ok)share->setText(QString::number(value,'f',2));
            };
            slot->onDraggedOutside=[this](int target){
                const int row=EquityRowForSlot(target);
                if(row<0)return;
                m_shareholders->removeRow(row);
                if(m_shareholders->rowCount())
                    m_shareholders->setCurrentCell(qMin(row,m_shareholders->rowCount()-1),0);
                Invalidate();RefreshEquityBoard();
            };
            slot->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(slot,&QWidget::customContextMenuRequested,this,[this,index,slot](const QPoint& pos){
                const int row=EquityRowForSlot(index);
                if(row<0)return;
                QMenu menu(slot);QAction* edit=menu.addAction(QStringLiteral("设置持股比例"));
                QAction* roleAction=nullptr;
                QComboBox* role=qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,2));
                if(qobject_cast<QComboBox*>(m_inputs.value("targetType"))->currentData().toInt()==1)
                    roleAction=menu.addAction(role->currentIndex()==1?
                        QStringLiteral("改为LP（有限合伙人）"):QStringLiteral("改为GP（普通合伙人）"));
                QAction* remove=menu.addAction(QStringLiteral("移除股东"));
                QAction* chosen=menu.exec(slot->mapToGlobal(pos));
                if(chosen==edit)static_cast<EquitySlotButton*>(slot)->onEditRequested(index);
                if(chosen==roleAction && roleAction)role->setCurrentIndex(role->currentIndex()==1?0:1);
                if(chosen==remove) {
                    m_shareholders->removeRow(row);
                    if(m_shareholders->rowCount())m_shareholders->setCurrentCell(qMin(row,m_shareholders->rowCount()-1),0);
                    Invalidate();RefreshEquityBoard();
                }
            });
            connect(slot,&QPushButton::clicked,this,[this,index](){
                int row=EquityRowForSlot(index);
                if(row<0) {
                    const int before=m_shareholders->rowCount();
                    AddShareholder();row=m_shareholders->rowCount()-1;
                    if(m_shareholders->rowCount()==before)return;
                    m_shareholders->cellWidget(row,0)->setProperty("slotIndex",index);
                }
                if(row>=0)m_shareholders->setCurrentCell(row,0);
                RefreshEquityBoard();
            });
        }
        boardLayout->addLayout(slotLayout);
        QWidget* editorHost=new QWidget(panel);editorHost->hide();
        QHBoxLayout* editor=new QHBoxLayout(editorHost); editor->setSpacing(6);
        editor->addWidget(Label(QStringLiteral("选中股东"),"smartTaxFieldLabel",editorHost));
        m_equityType=new QComboBox(editorHost); m_equityType->setObjectName("smartTaxEquityType");
        m_equityType->addItems(names);m_equityType->setAccessibleName(QStringLiteral("选中股东身份"));
        editor->addWidget(m_equityType,2);
        editor->addWidget(Label(QStringLiteral("持股比例 %"),"smartTaxFieldLabel",editorHost));
        m_equityShare=new QLineEdit(editorHost);m_equityShare->setObjectName("smartTaxEquityShare");
        m_equityShare->setPlaceholderText(QStringLiteral("输入比例"));
        m_equityShare->setAccessibleName(QStringLiteral("选中股东持股比例"));
        editor->addWidget(m_equityShare,1);
        m_equityRole=new QComboBox(editorHost);m_equityRole->setObjectName("smartTaxEquityRole");
        m_equityRole->addItems({QStringLiteral("LP 有限合伙人"),QStringLiteral("GP 普通合伙人")});
        m_equityRole->setAccessibleName(QStringLiteral("选中股东合伙人角色"));
        editor->addWidget(m_equityRole,2);
        QPushButton* add=new QPushButton(QStringLiteral("添加股东"),editorHost); add->setObjectName("smartTaxAddShareholder");
        QPushButton* remove=new QPushButton(QStringLiteral("删除选中"),editorHost); remove->setObjectName("smartTaxRemoveShareholder");
        editor->addWidget(add);editor->addWidget(remove);
        connect(m_shareholders,&QTableWidget::currentCellChanged,this,[this](){RefreshEquityBoard();});
        connect(m_equityType,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int value){
            const int row=m_shareholders->currentRow();if(row>=0)
                qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->setCurrentIndex(value);
        });
        connect(m_equityShare,&QLineEdit::textChanged,this,[this](const QString& value){
            const int row=m_shareholders->currentRow();if(row>=0)
                qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1))->setText(value);
        });
        connect(m_equityRole,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int value){
            const int row=m_shareholders->currentRow();if(row>=0)
                qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,2))->setCurrentIndex(value);
        });
        boardLayout->addSpacing(42);
        QWidget* targetBar=new QWidget(board);targetBar->setObjectName("smartTaxEquityTarget");
        targetBar->setFixedHeight(52);
        QHBoxLayout* target=new QHBoxLayout(targetBar);target->setContentsMargins(0,0,0,0);
        target->addStretch();
        m_fieldLabels.value("targetType")->hide();
        editor->addWidget(m_fieldCells.value("targetType"));
        auto targetChoice=new EquityTargetButton(targetBar);
        auto targetKind=qobject_cast<QComboBox*>(m_inputs.value("targetType"));
        targetChoice->onToggle=[targetKind](){targetKind->setCurrentIndex(targetKind->currentIndex()==0?1:0);};
        connect(targetKind,QOverload<int>::of(&QComboBox::currentIndexChanged),targetChoice,
            [targetChoice](int value){targetChoice->SetPartnership(value==1);});
        targetChoice->SetPartnership(targetKind->currentIndex()==1);
        target->addWidget(targetChoice);target->addStretch();
        boardLayout->addWidget(targetBar);
        layout->addWidget(board);
        m_shareTotal=Label(QString(),"smartTaxShareTotal",panel);m_shareTotal->setWordWrap(true);
        m_shareTotal->hide();
        m_ownershipPreview=new ShareholderPreview(panel);m_ownershipPreview->setFixedHeight(60);
        m_ownershipPreview->hide();
        m_ownershipConfirmed=new QCheckBox(QStringLiteral("已核对本次股东身份、比例及合伙角色"),panel);
        m_ownershipConfirmed->setObjectName("smartTaxOwnershipConfirmed");
        m_ownershipConfirmed->setEnabled(false);m_ownershipConfirmed->hide();
        connect(m_ownershipConfirmed,&QCheckBox::toggled,this,[this](){InvalidateResult();});
        m_form->addWidget(panel);
        connect(add,&QPushButton::clicked,this,[this](){
            const int before=m_shareholders->rowCount();AddShareholder();
            if(m_shareholders->rowCount()>before) m_shareholders->setCurrentCell(before,0);
        });
        connect(remove,&QPushButton::clicked,this,[this]() {
            const int row=m_shareholders->currentRow();
            if(row<0) { m_status->setText(QStringLiteral("请先点击要删除的股东行。")); return; }
            m_shareholders->removeRow(row);
            if(m_shareholders->rowCount()) m_shareholders->setCurrentCell(qMin(row,m_shareholders->rowCount()-1),0);
            Invalidate();RefreshEquityBoard();
        });
        connect(qobject_cast<QComboBox*>(m_inputs.value("targetType")),SIGNAL(currentIndexChanged(int)),this,SLOT(UpdateShareholderRoles()));
        UpdateShareholderRoles();RefreshEquityBoard();
        m_form->addSpacing(14);
        m_form->addWidget(m_actionRowHost);
        m_form->addSpacing(0);
        m_result->setFixedHeight(100);
        m_form->addWidget(m_result);m_result->show();
        QLayout* resultOverlay=m_result->viewport()->layout();
        if(!resultOverlay) {
            auto overlay=new QHBoxLayout(m_result->viewport());
            overlay->setContentsMargins(0,8,12,0);
            overlay->setAlignment(Qt::AlignRight|Qt::AlignTop);
            resultOverlay=overlay;
        }
        m_openReport->setText(QStringLiteral("打开股权分析完整报告"));
        m_openReport->setStyleSheet(QStringLiteral("QPushButton#smartTaxOpenReport{background:transparent;border:0;color:#E8F4FF;text-decoration:underline;font-size:13px;padding:0;}"));
        m_openReport->setFixedSize(176,20);
        resultOverlay->addWidget(m_openReport);
        QWidget* links=new QWidget(m_inputForm);links->setObjectName("smartTaxEquityFooter");
        links->setFixedHeight(30);
        auto linkRow=new QHBoxLayout(links);
        linkRow->setContentsMargins(140,0,160,0);linkRow->setSpacing(0);
        const QList<QPair<QString,QString>> equityLinks={
            {QStringLiteral("股权杠杆指什么?"),"original:gqgg"},
            {QStringLiteral("存在问题的6种股权设计模式"),"original:gqsjywt"},
            {QStringLiteral("股权9条生命线"),"original:gqsmx"}};
        for(const auto& item:equityLinks) {
            QPushButton* link=footerLink(item.first,item.second,links);
            linkRow->addWidget(link);
            if(item!=equityLinks.last())linkRow->addStretch();
        }
        m_form->addWidget(links);
        links->show();
    }
    if(!sample && !m_initialDrafts.contains(scenario.id))
        m_initialDrafts.insert(scenario.id,CaptureDraft(scenario.id));
    if(sample) m_initialDrafts.insert(scenario.id,DefaultSampleDraft(scenario));
    RestoreDraft(scenario.id,false);
    UpdateConditionalFields();
    RestoreDraft(scenario.id,true);
    if(scenario.id=="property-sale")
        if(QDateEdit* asOf=qobject_cast<QDateEdit*>(m_inputs.value("asOfDate")))
            asOf->setDate(QDate::currentDate());
    if(scenario.id=="property-rental")if(auto widget=findChild<QWidget*>("propertyRentalPanel")) {
        auto panel=static_cast<PropertyRentalPanel*>(widget);panel->Sync();
        panel->SetLeaseMonths(m_drafts.value(scenario.id).value("_leaseMonths",QStringLiteral("12")).toString());
    }
    RestoreTableDraft(scenario.id);
    m_form->invalidate(); m_form->activate();
    RefreshFormGeometry();
    m_formScenarioId=scenario.id;
    if(scenario.id=="salary-raise")BuildSalaryRaisePanel();
    if(scenario.id=="individual-company")BuildIndividualCompanyPanel();
    if(scenario.id=="vehicle-rental")BuildVehicleRentalPanel();
    // A result belongs to the previous scenario, not to this page's empty state.
    m_resultHtml.clear();
    Invalidate();
    if(m_ownershipConfirmed && m_drafts.value(scenario.id).value("_confirmed").toBool() &&
        m_ownershipConfirmed->isEnabled()) m_ownershipConfirmed->setChecked(true);
    UpdateBodyLayout();
    if(sample) QTimer::singleShot(0,this,[this](){UpdateBodyLayout();});
    if(scenario.id=="boss-income") QTimer::singleShot(0,this,[this](){
        // New fields are polished and their size hints settle after the scene is shown.
        if(CurrentScenario().id=="boss-income")UpdateBossIncomeResultGeometry();
    });
    if(scenario.id=="capital-assessment")BuildCapitalAssessmentPanel();
}

void SmartTaxWorkspace::RestoreCapitalAssessmentPage()
{
    if(!m_capitalPanel)return;
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    root->removeWidget(m_capitalPanel);delete m_capitalPanel;m_capitalPanel=nullptr;
    root->setContentsMargins(m_capitalMargins);root->setSpacing(m_capitalSpacing);
    for(int i=0;i<m_capitalRootStretches.size();++i)root->setStretch(i,m_capitalRootStretches[i]);
    m_capitalRootStretches.clear();
    for(const auto& widget:m_capitalVisibleWidgets)if(widget)widget->show();
    m_capitalVisibleWidgets.clear();
}


namespace {
bool RequiresCalculation(const QString& kind)
{
    return kind=="kpjdht" || kind=="zfht" || kind=="zcht" || kind.endsWith("-receipt") || kind=="tax-proof";
}
}

void SmartTaxWorkspace::BindBusinessDocument(QPushButton* button,const QString& kind)
{
    button->setProperty("businessDocument",kind);
    OriginalHelp::StyleLink(button);
    const bool available=kind=="tax-proof" || QFileInfo::exists(BusinessContractDialog::TemplatePath(kind,m_materialCatalog.Directory()));
    button->setProperty("documentAvailable",available);
    button->setEnabled(available && !RequiresCalculation(kind));
    button->setToolTip(!available?QStringLiteral("资料包缺少对应模板"):RequiresCalculation(kind)?QStringLiteral("请先完成本次测算"):button->text());
    connect(button,&QPushButton::clicked,this,[this,kind](){OpenBusinessDocument(kind);});
}

void SmartTaxWorkspace::SetBusinessResult(const SmartTaxResult& result)
{
    const QString scenario=CurrentScenario().id;
    if(scenario!="invoice-uplift" && scenario!="vehicle-rental" && scenario!="property-rental")return;
    m_documentResult.clear();const auto input=result.inputsInYuan;
    if(scenario=="invoice-uplift"){
        const int invoice=int(input.value("invoiceType"));
        m_documentResult["gross"]=QString::number(input.value("gross"),'f',2).remove(QRegularExpression("\\.00$|(?<=\\.[0-9])0$"));
        m_documentResult["uplift"]=QString::number(result.invoiceUpliftPercent,'f',2);
        m_documentResult["chooseInvoice"]=input.value("general")==1;
        m_documentResult["invoice"]=invoice==2 || invoice==3?"增值税专用发票":invoice==4?"免税发票":"普通发票";
    }else{
        QMap<QString,double> amounts;for(const auto& row:result.rows)amounts[row.id]=row.value;
        const int months=int(input.value("months"));if(months<=0)return;
        const bool house=scenario=="property-rental";
        const bool receipt=house && input.value("receipt")==1 && input.value("rent")<1010;
        const double rent=house && !receipt?amounts.value("gross")/months:input.value("rent");
        m_documentResult["rent"]=QString::number(rent,'f',2);m_documentResult["cycle"]=QString::number(months);
        m_documentResult["receipt"]=receipt;
        if(house){
            if(auto lease=findChild<QLineEdit*>("propertyRentalLeaseMonths"))m_documentResult["leaseMonths"]=lease->text();
            m_documentResult["invoice"]=receipt?"收据（不开发票）":input.value("ordinaryInvoice")==1?"普通发票":"专用发票";
            for(const QString key:{"vat","surcharge","property","stamp","incomeTax","tax"})m_documentResult[key]=amounts.value(key);
        }
    }
    m_documentScenario=scenario;m_documentRevision=m_revision;
    RefreshBusinessDocuments();
}

void SmartTaxWorkspace::RefreshBusinessDocuments()
{
    for(auto button:findChildren<QPushButton*>()){
        const auto kind=button->property("businessDocument").toString();
        if(kind.isEmpty() || !RequiresCalculation(kind))continue;
        const bool fresh=!m_documentResult.isEmpty() && m_documentRevision==m_revision && m_documentScenario==CurrentScenario().id;
        const bool mode=kind!="house-receipt" || m_documentResult.value("receipt").toBool();
        const bool available=button->property("documentAvailable").toBool();
        button->setEnabled(available && fresh && mode);
        button->setToolTip(!available?"资料包缺少对应模板":!fresh?"请先完成本次测算":!mode?"勾选收据入账且月租低于 1,010 元时可生成房租收据":button->text());
    }
}

void SmartTaxWorkspace::OpenBusinessDocument(const QString& kind)
{
    const auto scenario=CurrentScenario().id;const auto revision=m_revision;const bool gated=RequiresCalculation(kind);
    auto* authorization=m_authorization;
    const auto grant=authorization?authorization->Revision():0;
    auto current=[this,kind,scenario,revision,gated,authorization,grant](){
        if(m_authorization!=authorization || (authorization && authorization->Revision()!=grant))return false;
        if(m_authorization && (!m_authorization->Allows("smart-tax") || !m_authorization->Allows("contract-library")))return false;
        return CurrentScenario().id==scenario && (!gated || (m_revision==revision && m_documentRevision==revision &&
               !property("contractClientChanged").toBool() && m_documentScenario==scenario && !m_documentResult.isEmpty() &&
               (kind!="house-receipt" || m_documentResult.value("receipt").toBool())));
    };
    if(m_authorization && !m_authorization->Allows("contract-library")){
        QMessageBox::information(this,QStringLiteral("合同资料"),QStringLiteral("合同资料尚未开通或权限已失效，请在“我的”中查看。"));return;
    }
    if(!current()){ShowError(QStringLiteral("请核对资料权限并重新测算。"));return;}
    if(kind=="tax-proof"){
        QDialog preview(this);preview.setObjectName("businessContract_tax-proof");preview.setWindowTitle("完税证明 · 测算示例");
        auto layout=new QVBoxLayout(&preview);auto heading=new QLabel("房屋出租完税证明（测算示例）",&preview);layout->addWidget(heading);
        auto period=new QDateEdit(QDate::currentDate().addDays(1-QDate::currentDate().day()),&preview);
        period->setDisplayFormat("yyyy-MM-dd");period->setCalendarPopup(true);
        auto row=new QFormLayout;row->addRow("本期起始日期",period);layout->addLayout(row);
        auto browser=new QTextBrowser(&preview);layout->addWidget(browser);
        auto render=[this,browser,period](){
            const int months=m_documentResult.value("receipt").toBool()?1:m_documentResult.value("cycle").toInt();
            QString html=QString("<p>税款所属期　%1 至 %2</p><table cellpadding='5'><tr><th>税种</th><th>本期测算税额（元）</th></tr>")
                .arg(period->date().toString(Qt::ISODate),period->date().addMonths(months).addDays(-1).toString(Qt::ISODate));
            const QList<QPair<QString,QString>> taxes={{"vat","增值税"},{"surcharge","附加税"},{"property","房产税"},{"stamp","印花税"},{"incomeTax","个人所得税"},{"tax","合计"}};
            for(const auto& item:taxes)html+=QString("<tr><td>%1</td><td align='right'>%2</td></tr>").arg(item.second,QString::number(m_documentResult.value(item.first).toDouble(),'f',2));
            browser->setHtml(html+"</table>");
        };
        connect(period,&QDateEdit::dateChanged,&preview,[render](){render();});render();
        auto close=new QPushButton("关闭",&preview);layout->addWidget(close);connect(close,&QPushButton::clicked,&preview,&QDialog::accept);
        preview.resize(520,360);preview.exec();return;
    }
    BusinessContractDialog form(kind,m_materialCatalog.Directory(),gated?m_documentResult:QVariantMap(),this,current);
    form.exec();
    if(property("contractClientChanged").toBool()){setProperty("contractClientChanged",false);InvalidateResult();}
}

void SmartTaxWorkspace::BuildCapitalAssessmentPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    m_capitalMargins=root->contentsMargins();m_capitalSpacing=root->spacing();
    for(int i=0;i<root->count();++i) {
        m_capitalRootStretches.append(root->stretch(i));root->setStretch(i,0);
    }
    for(auto widget:m_detail->findChildren<QWidget*>(QString(),Qt::FindDirectChildrenOnly)) {
        if(!widget->isHidden())m_capitalVisibleWidgets.append(widget);
        widget->hide();
    }
    root->setContentsMargins(0,0,0,0);root->setSpacing(0);
    m_capitalPanel=new CapitalAssessmentPanel(m_detail);root->addWidget(m_capitalPanel,1);
    auto kind=qobject_cast<QComboBox*>(m_inputs.value("capitalKind"));
    auto amount=qobject_cast<QLineEdit*>(m_inputs.value("capitalValue"));
    m_capitalPanel->SetKind(kind->currentData().toInt());m_capitalPanel->Amount()->setText(amount->text());
    m_capitalPanel->Amount()->setValidator(amount->validator());
    m_capitalPanel->SetBusy(m_worker!=nullptr);
    // Keyboard and programmatic selection share the same hidden legacy input.
    for(auto button:m_capitalPanel->Kinds()->buttons())connect(button,&QAbstractButton::toggled,m_capitalPanel,[kind,button](bool checked){
        if(checked)kind->setCurrentIndex(kind->findData(double(button->objectName().section('_',-1).toInt())));
    });
    connect(kind,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),m_capitalPanel,[this,kind](int){
        m_capitalPanel->SetKind(kind->currentData().toInt());
    });
    connect(m_capitalPanel->Amount(),&QLineEdit::textChanged,amount,&QLineEdit::setText);
    connect(amount,&QLineEdit::textChanged,m_capitalPanel->Amount(),&QLineEdit::setText);
    connect(m_capitalPanel->CalculateButton(),&QPushButton::clicked,this,[this](){
        Calculate();m_capitalPanel->SetBusy(m_worker!=nullptr);
    });
    connect(m_capitalPanel->Amount(),&QLineEdit::returnPressed,m_capitalPanel->CalculateButton(),&QPushButton::click);
    connect(m_capitalPanel->ClearButton(),&QPushButton::clicked,this,&SmartTaxWorkspace::InvalidateResult);
    m_capitalPanel->MaterialButton()->setEnabled(HasLibraryArticle("article-4-1"));
    connect(m_capitalPanel->MaterialButton(),&QPushButton::clicked,this,[this](){OpenLibraryArticle("article-4-1");});
    m_detail->setMinimumHeight(0);setMinimumHeight(0);m_capitalPanel->show();
}

void SmartTaxWorkspace::UpdateMaterialLinks()
{
    while (m_materialGrid->count()) {
        QLayoutItem* item = m_materialGrid->takeAt(0);
        delete item->widget(); delete item;
    }
    const QString scenario = CurrentScenario().id;
    const QList<LibraryEntry> documents = m_materialCatalog.Related(scenario);
    const QStringList categories = m_materialCatalog.RelatedCategories(scenario);
    m_materialLinks->setVisible(!documents.isEmpty() || !categories.isEmpty());
    if (documents.isEmpty() && categories.isEmpty()) return;
    m_materialGrid->addWidget(Label(QStringLiteral("本场景资料"), "smartTaxGroupTitle", m_materialLinks), 0, 0, 1, 2);
    int index = 0;
    for (const LibraryEntry& entry : documents) {
        QPushButton* link = new QPushButton(entry.title, m_materialLinks);
        link->setObjectName("smartTaxMaterialLink"); link->setProperty("resourceId", entry.id);
        link->setIcon(style()->standardIcon(QStyle::SP_FileIcon)); link->setToolTip(entry.note);
        link->setCursor(Qt::PointingHandCursor); link->setEnabled(m_materialCatalog.IsAvailable(entry));
        connect(link, &QPushButton::clicked, this, [this, entry]() {
            if (m_authorization && !m_authorization->Allows("contract-library")) {
                ShowError(QStringLiteral("合同资料尚未开通或权限已失效，请在“我的”中查看。")); return;
            }
            const QString file = m_materialCatalog.FilePath(entry.path);
            if (file.isEmpty() || !QDesktopServices::openUrl(QUrl::fromLocalFile(file)))
                ShowError(QStringLiteral("文件未能打开，请从“合同下载”另存为副本，或检查对应的文档软件。"));
        });
        m_materialGrid->addWidget(link, 1 + index / 2, index % 2, Qt::AlignLeft); ++index;
        const auto path=m_materialCatalog.FilePath(entry.path);
        if(m_materialCatalog.IsAvailable(entry) && ContractTemplate::IsSupported(path)){
            auto fill=new QPushButton(QStringLiteral("填写%1…").arg(entry.title),m_materialLinks);
            fill->setObjectName("smartTaxFillTemplate");fill->setProperty("resourceId",entry.id);
            QString businessKind;
            for(const QString kind:{"ldht","lwht","jjht","xsht","jkht-person","kpjdht","zfht","zcht"}){
                if(QFileInfo(path).fileName()==QFileInfo(BusinessContractDialog::TemplatePath(kind,m_materialCatalog.Directory())).fileName()){
                    businessKind=kind;break;
                }
            }
            if(!businessKind.isEmpty())BindBusinessDocument(fill,businessKind);
            else connect(fill,&QPushButton::clicked,this,[this,path](){
                if(m_authorization && !m_authorization->Allows("contract-library")){ShowError(QStringLiteral("合同资料权限已失效，请重新登录。"));return;}
                auto& dialog=m_contractDialogs[path];
                if(dialog && !dialog->SourceCurrent()){delete dialog;dialog=nullptr;}
                if(!dialog)dialog=new ContractTemplateDialog(path,m_materialCatalog.Directory(),m_authorization,this);
                dialog->SetAuthorization(m_authorization);dialog->exec();
            });
            m_materialGrid->addWidget(fill,1+index/2,index%2,Qt::AlignLeft);++index;
        }
    }
    for (const QString& category : categories) {
        const QString title = category.contains(QStringLiteral("】")) ? category.mid(category.indexOf(QStringLiteral("】")) + 1) : category;
        QPushButton* link = new QPushButton(QStringLiteral("浏览") + title, m_materialLinks);
        link->setObjectName("smartTaxMaterialCategory"); link->setProperty("resourceCategory", category);
        link->setIcon(style()->standardIcon(QStyle::SP_DirOpenIcon)); link->setCursor(Qt::PointingHandCursor);
        connect(link, &QPushButton::clicked, this, [this, category]() { emit BrowseMaterialsRequested(category); });
        m_materialGrid->addWidget(link, 1 + index / 2, index % 2, Qt::AlignLeft); ++index;
    }
}

void SmartTaxWorkspace::ShowInvoiceTaxPanel()
{
    if(!m_invoiceTaxPanel) {
        m_invoiceTaxPanel=new InvoiceTaxPanel(m_detail);
        m_invoiceTaxPanel->allowed=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
        m_invoiceTaxPanel->scenarioRequested=[this](const QString& id){OpenScenario(id);};
        m_invoiceTaxPanel->renderReport=[this](const SmartTaxResult& result){
            auto report=result;
            // Original formula colors require the existing dark explanation block
            // in saved HTML as well; the native panel keeps its own blue preview.
            report.detailHtml=QStringLiteral("<div style='background-color:#050f28;color:#F0F0F0;padding:18px;line-height:1.8'>")+result.detailHtml+QStringLiteral("</div>");
            return RenderResult(report);
        };
        connect(m_invoiceTaxPanel->findChild<CalculatorController*>(),&CalculatorController::BusyChanged,this,[this](bool busy){
            if(CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small")m_calculate->setEnabled(!busy);
        });
        m_invoiceTaxPanel->resultChanged=[this](){
            if(CurrentScenario().id!="invoice-general" && CurrentScenario().id!="invoice-small")return;
            ++m_revision;m_resultHtml=m_invoiceTaxPanel->ResultHtml();m_result->setHtml(m_resultHtml);
            m_export->setEnabled(!m_resultHtml.isEmpty());m_copy->setEnabled(!m_resultHtml.isEmpty());m_openReport->setEnabled(!m_resultHtml.isEmpty());
        };
        m_invoiceTaxPanel->materialRequested=[this](const QString& title){
            if(title==QStringLiteral("签订销售合同")) {
                OpenBusinessDocument("xsht");
                return;
            }
            if (title == QStringLiteral("一般纳税人计算抵扣汇总"))
                QMessageBox::information(this,title,InvoiceTaxDetail::Help("label_cbfplx_tip")
                    + QStringLiteral("\n\n原版进项抵扣汇总讲解组件未提供，当前显示已有的成本发票说明。"));
        };
        m_bodyLineLayout->addWidget(m_invoiceTaxPanel,1);
    }
    m_invoiceTaxPanel->SetScenario(CurrentScenario().id);m_invoiceTaxPanel->SetActive(true);
    m_inputs=m_invoiceTaxPanel->Inputs();m_invoiceTaxPanel->SetUnit(SmartTaxRequest::Yuan);m_currentUnit=SmartTaxRequest::Yuan;
    {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));}
    UpdateMaterialLinks();
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
    m_detail->setStyleSheet(QString());m_detail->setProperty("layoutMode","invoice-tax");
    m_detail->layout()->setContentsMargins(10,4,10,6);m_detail->layout()->setSpacing(3);
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    m_categoryTitle->clear();m_categoryTitle->show(); // Keep the existing header's stretch between compact controls.
    m_scenario->hide();m_moreScenarios->hide();m_description->hide();m_basis->hide();
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_recordingCategory->hide();m_breadcrumb->hide();m_introSpacer->hide();
    m_materialLinks->hide();m_supportRow->hide();m_annualLinks->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();m_unit->setEnabled(true);
    m_calculate->setEnabled(!m_invoiceTaxPanel->findChild<CalculatorController*>()->IsBusy());
    m_invoiceTaxPanel->show();m_resultHtml.clear();
    }
void SmartTaxWorkspace::ShowRetirementPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_retirementPanel) {
        m_retirementPanel=new RetirementUi::Panel(m_detail);root->addWidget(m_retirementPanel,1);
        m_retirementPanel->calculate=[this](){Calculate();};
        m_retirementPanel->changed=[this](){if(RetirementUi::IsScenario(CurrentScenario().id))InvalidateResult();};
        m_retirementPanel->changeUnit=[this](int unit){ChangeUnit(unit);};
        m_retirementPanel->save=[this](){Export();};
        m_retirementPanel->allowed=[this](){return m_detail->isVisible() && RetirementUi::IsScenario(CurrentScenario().id) &&
            (!m_authorization || m_authorization->Allows("smart-tax"));};
    }
    root->setContentsMargins(20,16,20,14);root->setSpacing(6);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_inputs=m_retirementPanel->Fields();m_currentUnit=SmartTaxRequest::Unit(m_retirementPanel->Unit());
    {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));}
    m_scenario->hide();m_categoryTitle->hide();m_description->hide();m_unitLabel->hide();m_unit->hide();
    m_supportRow->hide();m_introSpacer->hide();m_materialLinks->hide();m_materialMenuButton->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();
    m_retirementPanel->SetMode(CurrentScenario().id);m_retirementPanel->SetActive(true);m_retirementPanel->show();
    m_retirementPanel->SetBusy(m_worker!=nullptr);InvalidateResult();UpdateBodyLayout();
    }
void SmartTaxWorkspace::ShowProcurementPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_procurementPanel) {
        m_procurementPanel=new ProcurementUi::Panel(m_detail);root->addWidget(m_procurementPanel,1);
        m_procurementPanel->canCalculate=[this](){return CurrentScenario().id=="procurement" && m_detail->isVisible() && (!m_authorization || m_authorization->Allows("smart-tax"));};
        m_procurementPanel->changed=[this](){if(CurrentScenario().id=="procurement"){++m_revision;m_resultHtml=m_procurementPanel->ResultHtml();}};
    }
    root->setContentsMargins(12,8,12,8);root->setSpacing(5);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#FFFFFF;color:#163A5F;}"));
    m_recordingCategory->hide();m_scenario->hide();
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();m_procurementPanel->show();
    ++m_revision;m_resultHtml=m_procurementPanel->ResultHtml();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
    }
void SmartTaxWorkspace::ShowPersonalInvoicePanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_personalInvoicePanel) {
        m_personalInvoicePanel=new PersonalInvoicePanel(m_detail);
        root->addWidget(m_personalInvoicePanel,1);
        m_personalInvoicePanel->render=[this](const SmartTaxResult& result,const QString& id){
            for(const auto& scenario:m_scenarios)if(scenario.id==id)return RenderResult(result,&scenario);
            return QString();
        };
        m_personalInvoicePanel->resultChanged=[this](){
            if(PersonalInvoicePanel::Handles(CurrentScenario().id)) {
                ++m_revision;m_resultHtml=m_personalInvoicePanel->ResultHtml();
            }
        };
        m_personalInvoicePanel->entered=[this](){ShowPersonalInvoicePanel();};
    }
    m_personalInvoicePanel->SetAuthorization(m_authorization);
    m_personalInvoicePanel->Activate(CurrentScenario().id);
    const QList<QPair<QString,QString>> referenceArticles={
        {QStringLiteral("article-1-16"),QStringLiteral("工资和劳务报酬6大差异")},
        {QStringLiteral("article-1-17"),QStringLiteral("工资和劳务报酬哪个更省税")},
        {QStringLiteral("article-1-18"),QStringLiteral("劳务报酬如何开票")},
        {QStringLiteral("article-1-30-1"),QStringLiteral("劳务报酬没有发票怎么办")},
        {QStringLiteral("article-1-38"),QStringLiteral("发放劳务报酬的8项证据链")}};
    const bool contractAvailable=QFileInfo::exists(BusinessContractDialog::TemplatePath("lwht",m_materialCatalog.Directory()));
    m_personalInvoicePanel->SetReferenceLink("labor-contract",QStringLiteral("签订劳务合同"),contractAvailable,[this](){OpenBusinessDocument("lwht");});
    const QMap<QString,QString> media = {{"article-1-16","gzvslwbc"},{"article-1-17","gzlwbclower"},
        {"article-1-18","lwbckp"},{"article-1-38","lwbczjl"}};
    for(const auto& article:referenceArticles) {
        const QString id=article.first;
        const QString target=media.contains(id) ? "original:"+media.value(id) : id;
        m_personalInvoicePanel->SetReferenceLink(id,article.second,HasLibraryArticle(target),[this,target](){OpenLibraryArticle(target);},media.value(id));
    }
    UpdateMaterialLinks();
    m_personalInvoicePanel->SetMaterialActions(m_materialLinks->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly));
    root->setContentsMargins(8,8,8,8);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_personalInvoicePanel->HideHostControls({m_breadcrumb,m_categoryTitle,m_scenario,m_moreScenarios,
        findChild<QPushButton*>("smartTaxBack"),m_unitLabel,m_unit,m_introSpacer,m_description,
        m_recordingCategory,m_annualFrameOuter,m_annualFrameInner,m_annualLinks,m_materialLinks,
        m_materialMenuButton,m_basis,m_intermediaryPaymentHost,m_body,m_bodyLead,m_bodyTrail});
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
    m_personalInvoicePanel->show();m_personalInvoicePanel->SetActive(true);
    m_resultHtml=m_personalInvoicePanel->ResultHtml();
    }
void SmartTaxWorkspace::ShowAffiliationPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_affiliationPanel) {
        m_affiliationPanel=new AffiliationPanel(m_detail);root->addWidget(m_affiliationPanel,1);
        m_affiliationPanel->authorized=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
        m_affiliationPanel->renderResult=[this](const SmartTaxResult& result){
            for(const auto& scenario:m_scenarios)if(scenario.id=="affiliation")return RenderResult(result,&scenario);
            return QString();
        };
        m_affiliationPanel->resultChanged=[this](const QString& html){
            if(CurrentScenario().id=="affiliation"){++m_revision;m_resultHtml=html;}
        };
    }
    root->setContentsMargins(10,8,10,8);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#FFFFFF;}"));
    m_detail->setProperty("layoutMode","affiliation");
    m_breadcrumb->hide();m_categoryTitle->hide();m_recordingCategory->hide();m_intermediaryPaymentHost->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_scenario->hide();m_moreScenarios->hide();m_introSpacer->hide();m_description->hide();m_basis->hide();
    m_materialLinks->hide();m_materialMenuButton->hide();m_annualLinks->hide();
    m_annualFrameOuter->hide();m_annualFrameInner->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    m_inputs=m_affiliationPanel->Fields();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::TenThousandYuan;m_unit->setCurrentIndex(1);}
    ++m_revision;m_resultHtml=m_affiliationPanel->ResultHtml();
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
    m_affiliationPanel->SetActive(true);m_affiliationPanel->show();
    }
void SmartTaxWorkspace::ShowTaxCostPanel()
{
    // This page must not inherit a sibling module's host stylesheet on ABA.
    m_detail->setStyleSheet(QString());
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_taxCostPanel) {
        m_taxCostPanel=new TaxCost::Panel(m_detail);root->addWidget(m_taxCostPanel,1);
        m_taxCostPanel->authorized=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
        m_taxCostPanel->changed=[this](){if(TaxCost::Owns(CurrentScenario().id)){++m_revision;m_resultHtml=m_taxCostPanel->ResultHtml();}};
    }
    root->setContentsMargins(12,12,12,12);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();m_recordingCategory->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();m_scenario->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_taxCostPanel->show();m_taxCostPanel->SetActive(true);m_taxCostPanel->setFocus(Qt::OtherFocusReason);
    ++m_revision;m_resultHtml=m_taxCostPanel->ResultHtml();m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::ShowVehicleTradePanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_vehiclePanel) {
        m_vehiclePanel=new VehicleTradePanel(m_detail);
        m_vehiclePanel->SetAuthorizationCheck([this](){return !m_authorization || m_authorization->Allows("smart-tax");});
        root->addWidget(m_vehiclePanel,1);
    }
    root->setContentsMargins(8,4,8,4);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#EDF4FB;color:#163A5F;}"));
    m_recordingCategory->hide();m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();m_scenario->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    m_vehiclePanel->show();m_vehiclePanel->SetActive(true);
    ++m_revision;m_resultHtml=m_vehiclePanel->ResultHtml();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::ShowMonthlyPayrollPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_monthlyPanel) {
        m_monthlyPanel=new MonthlyPayrollPanel(MonthlyEmployeePayroll::PriorPeriodBasic,true,m_detail);
        m_monthlyPanel->SetAuthorizationCheck([this](){return !m_authorization || m_authorization->Allows("smart-tax");});
        root->addWidget(m_monthlyPanel,1);
        connect(m_monthlyPanel,&MonthlyPayrollPanel::ResultChanged,this,[this](){
            if(CurrentScenario().id=="monthly-payroll"){++m_revision;m_resultHtml=m_monthlyPanel->ResultHtml();}
        });
    }
    root->setContentsMargins(12,37,12,14);root->setSpacing(6);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_scenario->setStyleSheet(QStringLiteral("QTabBar#smartTaxScenario{font-size:14px;}"
        "QTabBar#smartTaxScenario::tab{background:#EDF4FB;color:#164B82;border:1px solid #C7D9EE;min-height:28px;padding:0 6px;margin-right:3px;font-size:14px;}"
        "QTabBar#smartTaxScenario::tab:selected{background:#1768B3;color:white;border-bottom:2px solid #8EC9FF;}"));
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#FFFFFF;color:#163A5F;}"
        "QTabBar#smartTaxScenario{font-size:14px;}"
        "QTabBar#smartTaxScenario::tab{background:#EDF4FB;color:#164B82;border:1px solid #C7D9EE;min-height:28px;padding:0 6px;margin-right:3px;font-size:14px;}"
        "QTabBar#smartTaxScenario::tab:selected{background:#1768B3;color:white;border-bottom:2px solid #8EC9FF;}"));
    m_recordingCategory->move(20,13);m_recordingCategory->show();m_recordingCategory->raise();
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    m_monthlyPanel->show();m_monthlyPanel->SetActive(true);
    ++m_revision;m_resultHtml=m_monthlyPanel->ResultHtml();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::ShowBusinessEntityPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_businessEntityPanel) {
        m_businessEntityPanel=new BusinessEntityPanel(m_detail);root->addWidget(m_businessEntityPanel,1);
        m_businessEntityPanel->authorization=[this](){return m_authorization;};
        const auto scenario=CurrentScenario();
        m_businessEntityPanel->render=[this,scenario](const SmartTaxResult& result){return RenderResult(result,&scenario);};
        m_businessEntityPanel->resultChanged=[this](){
            if(CurrentScenario().id=="business-entity") {++m_revision;m_resultHtml=m_businessEntityPanel->ResultHtml();}
        };
    }
    m_businessEntityPanel->BorrowHost(m_detail,{m_annualFrameOuter,m_annualFrameInner,m_annualLinks,m_recordingCategory,
        m_breadcrumb,m_categoryTitle,m_intermediaryPaymentHost,m_scenario,m_moreScenarios,findChild<QPushButton*>("smartTaxBack"),
        m_unitLabel,m_unit,m_introSpacer,m_description,m_materialLinks,m_materialMenuButton,m_basis,m_body,m_bodyLead,m_bodyTrail});
    root->setContentsMargins(20,12,20,12);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#EDF4FB;color:#163A5F;}"));
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();m_recordingCategory->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();m_scenario->hide();m_moreScenarios->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_businessEntityPanel->show();m_businessEntityPanel->SetActive(true);
    ++m_revision;m_resultHtml=m_businessEntityPanel->ResultHtml();m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::ShowLoanInterestPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_loanPanel) {
        m_loanPanel=new LoanInterestPanel(m_detail);root->addWidget(m_loanPanel,1);
        m_loanPanel->authorization=[this](){return m_authorization;};
        m_loanPanel->resultChanged=[this](){
            if(CurrentScenario().id=="loan-personal" || CurrentScenario().id=="loan-corporate") {
                ++m_revision;m_resultHtml=m_loanPanel->ResultHtml();
            }
        };
        m_loanPanel->openContract=[this](){
            OpenBusinessDocument(m_loanPanel->SelectedSide()==1?"jkht-company":"jkht-person");
        };
    }
    root->setContentsMargins(20,12,20,12);root->setSpacing(0);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#FFFFFF;color:#164B82;}"));
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();m_recordingCategory->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();m_scenario->hide();m_moreScenarios->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_introSpacer->hide();m_description->hide();m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_loanPanel->SelectSide(CurrentScenario().id=="loan-personal"?0:1);
    m_loanPanel->show();m_loanPanel->SetActive(true);
    ++m_revision;m_resultHtml=m_loanPanel->ResultHtml();m_detail->setMinimumHeight(0);setMinimumHeight(0);
    }
void SmartTaxWorkspace::ShowCapitalReductionPanel()
{
    auto root=qobject_cast<QVBoxLayout*>(m_detail->layout());
    if(!m_capitalReductionPanel) {
        m_capitalReductionPanel=new CapitalReductionPanel(m_detail);
        m_capitalReductionPanel->SetAuthorizationCheck([this](){return !m_authorization || m_authorization->Allows("smart-tax");});
        SmartTaxScenario scenario;
        for(const SmartTaxScenario& candidate:m_scenarios)if(candidate.id=="capital-reduction")scenario=candidate;
        m_capitalReductionPanel->SetRenderer([this,scenario](const SmartTaxResult& result){return RenderResult(result,&scenario);});
        root->addWidget(m_capitalReductionPanel,1);
        connect(m_capitalReductionPanel,&CapitalReductionPanel::ResultChanged,this,[this](){
            if(CurrentScenario().id=="capital-reduction") {++m_revision;m_resultHtml=m_capitalReductionPanel->ResultHtml();}
        });
    }
    root->setContentsMargins(10,14,10,12);root->setSpacing(6);
    for(int i=0;i<root->count();++i)if(root->itemAt(i)->layout()==m_bodyLineLayout)root->setStretch(i,0);
    m_annualFrameOuter->hide();m_annualFrameInner->hide();m_annualLinks->hide();
    m_breadcrumb->hide();m_categoryTitle->hide();m_intermediaryPaymentHost->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();
    m_scenario->hide();m_moreScenarios->hide();m_introSpacer->hide();m_description->hide();
    m_materialLinks->hide();m_materialMenuButton->hide();m_basis->hide();m_supportRow->hide();
    m_sourceHelp->hide();m_recordingCategory->hide();
    m_body->hide();m_bodyLead->hide();m_bodyTrail->hide();
    m_capitalReductionPanel->show();m_capitalReductionPanel->SetActive(true);
    ++m_revision;m_resultHtml=m_capitalReductionPanel->ResultHtml();
    {const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);}
    m_detail->setStyleSheet(QStringLiteral("QWidget#smartTaxDetail{background:#FFFFFF;color:#163A5F;}"));
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::ArrangeFields()
{
    if(CurrentScenario().id=="vehicle-rental" && m_vehicleRentalPanel)return;
    const auto scenario=CurrentScenario(); const auto plan=Presentation(scenario.id);
    if(scenario.id=="property-rental") {BuildPropertyRentalPanel();return;}
    if(scenario.id=="severance") {BuildSeverancePanel();return;}
    if(scenario.id=="batch-planning") {
        for(QWidget* cell:m_fieldCells)cell->hide();
        return;
    }
    const auto cardActions=[this](ResultBrowser* browser) {
        browser->setToolTip(QStringLiteral("右键可复制结果、保存测算单或打开完整报告"));
        browser->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(browser,&QWidget::customContextMenuRequested,this,[this,browser](const QPoint& point){
            QMenu menu(browser);
            for(QPushButton* button:{m_copy,m_export,m_openReport}) {
                QAction* action=menu.addAction(button->text());
                action->setEnabled(button->isEnabled());
                connect(action,&QAction::triggered,button,&QPushButton::click);
            }
            menu.exec(browser->mapToGlobal(point));
        });
    };
    if(scenario.id=="equity-structure") {
        m_detail->setProperty("layoutMode","equity-board");
        m_inputTitle->setText(QStringLiteral("股权架构评估"));
        m_form->setSpacing(4);
        return;
    }
    if(scenario.id=="invoice-uplift") {
        m_invoiceResultVertical=m_result->verticalScrollBarPolicy();
        m_invoiceResultHorizontal=m_result->horizontalScrollBarPolicy();
        m_form->addWidget(InvoiceUpliftUi::Fields(m_inputForm,m_fieldCells,m_inputs,m_fieldLabels,
            FieldIcons::edit(),[this](){OpenInvoiceUpliftMargin();},[this](){OpenInvoiceUpliftVat();}));
        if(auto input=qobject_cast<QLineEdit*>(m_inputs.value("burden"))) {
            input->setProperty("invoiceVatIndustry",-1);
            connect(input,&QLineEdit::textChanged,input,[input](){input->setProperty("invoiceVatIndustry",-1);});
        }
        const auto links=InvoiceUpliftUi::FooterLinks(m_result->parentWidget());
        BindBusinessDocument(links.first(),"kpjdht");
        if(auto item=m_resultActionsLayout->itemAt(m_resultActionsLayout->count()-1))
            if(item->spacerItem()) {m_resultActionsLayout->takeAt(m_resultActionsLayout->count()-1);delete item;}
        m_resultActionsLayout->setSpacing(8);
        for(auto link:links) {m_resultActionsLayout->addWidget(link,1);m_footerLinks<<link;}
        return;
    }
    if(IsSampleScenario(scenario.id)) {
        const QStringList ids={"linked","gross","social","fund","special","months","socialMin","socialMax",
            "pensionRate","medicalRate","unemploymentRate","fundMin","fundMax","fundRate","extraFundRate"};
        QWidget* fields=new QWidget(m_inputForm);
        fields->setProperty("fieldIds",ids); fields->setProperty("columns",1);
        QGridLayout* grid=new QGridLayout(fields);
        grid->setContentsMargins(0,0,0,0); grid->setHorizontalSpacing(0); grid->setVerticalSpacing(5);
        for(int i=0;i<ids.size();++i) if(m_fieldCells.contains(ids[i])) {
            grid->addWidget(m_fieldCells[ids[i]],i,0);
            m_fieldCells[ids[i]]->show();
        }
        m_form->addWidget(fields);fields->show();m_fieldGrids<<grid;
        return;
    }
    if(scenario.id=="salary") {
        m_inputTitle->hide();
        const QStringList ids={"salary","social","fund","special","months"};
        QWidget* fields=new QWidget(m_inputForm);
        fields->setProperty("fieldIds",ids);fields->setProperty("columns",1);
        QGridLayout* grid=new QGridLayout(fields);
        grid->setContentsMargins(0,0,0,0);
        grid->setVerticalSpacing(3);
        for(int index=0;index<ids.size();++index) {
            m_fieldLabels.value(ids[index])->setFixedWidth(215);
            grid->addWidget(m_fieldCells.value(ids[index]),index,0);
        }
        m_form->addWidget(fields);m_fieldGrids<<grid;
        return;
    }
    if(scenario.id=="multi-source-income") {
        m_multiSourceResultVertical=m_result->verticalScrollBarPolicy();
        m_multiSourceResultHorizontal=m_result->horizontalScrollBarPolicy();
        m_inputTitle->setText(QStringLiteral("直接输入从多处取得的年收入总额，点击【测算】按钮，获取工资和劳务报酬发放方案"));
        m_inputTitle->setAlignment(Qt::AlignHCenter);
        const auto oldCells=m_fieldCells.values();
        m_multiSourcePanel=new MultiSourceIncomePanel(m_inputs,m_multiSourceState,FieldIcons::edit(),m_inputForm);
        m_multiSourcePanel->SetUnit(m_currentUnit);
        m_multiSourcePanel->changed=[this](){Invalidate();};
        m_multiSourcePanel->canEdit=[this](){return CurrentScenario().id=="multi-source-income" &&
            (!m_authorization || m_authorization->Allows("smart-tax"));};
        m_multiSourcePanel->revision=[this](){return m_revision;};
        m_multiSourcePanel->errorReported=[this](const QString& error,const QString& field){ShowError(error,field);};
        m_fieldCells=m_multiSourcePanel->Cells();
        m_fieldLabels=m_multiSourcePanel->Labels();m_fieldErrors=m_multiSourcePanel->Errors();
        for(QWidget* cell:oldCells)delete cell;
        m_form->addWidget(m_multiSourcePanel);
        return;
    }
    if(scenario.id=="people-planning") {
        m_inputTitle->hide();
        QWidget* fields=new QWidget(m_inputForm);
        fields->setObjectName("smartTaxPeopleCommon");
        const QStringList ids={"gross","months","social","fund","special"};
        fields->setProperty("fieldIds",QStringList{"gross","months"});fields->setProperty("columns",3);
        QGridLayout* grid=new QGridLayout(fields);
        grid->setContentsMargins(0,0,0,0);
        grid->setHorizontalSpacing(8);grid->setVerticalSpacing(2);
        QWidget* deductions=new QWidget(m_inputForm);
        deductions->setObjectName("smartTaxPeopleDeductions");
        deductions->setProperty("fieldIds",QStringList{"social","fund","special"});
        deductions->setProperty("columns",3);
        QGridLayout* deductionGrid=new QGridLayout(deductions);
        deductionGrid->setContentsMargins(0,0,0,0);
        deductionGrid->setHorizontalSpacing(8);deductionGrid->setVerticalSpacing(2);
        m_peopleFormStyle=m_inputForm->styleSheet();
        m_inputForm->setStyleSheet(QStringLiteral(
            "QLineEdit{min-height:24px;max-height:24px;padding:0 5px;font-size:14px;}"
            "QLabel#smartTaxFieldLabel{font-size:13px;}"));
        const QMap<QString,QString> labels={
            {"gross",QStringLiteral("税前年收入总额")},
            {"months",QStringLiteral("工资一年发放总月份")},
            {"social",QStringLiteral("个人每月交社保")},
            {"fund",QStringLiteral("个人每月交公积金")},
            {"special",QStringLiteral("每月专项附加扣除")}};
        for(const QString& id:ids) {
            m_fieldLabels.value(id)->setText(labels.value(id));
            m_fieldLabels.value(id)->setFixedWidth(id=="gross"?130:id=="months"?145:125);
            m_fieldLabels.value(id)->setWordWrap(false);
            m_inputs.value(id)->setMinimumWidth(80);
            m_inputs.value(id)->setFixedHeight(26);
            if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(id)))
                edit->setAlignment(Qt::AlignRight);
            if(id=="months") {
                QComboBox* months=qobject_cast<QComboBox*>(m_inputs.value(id));
                months->setEditable(true);
                months->lineEdit()->setReadOnly(true);
                months->lineEdit()->setAlignment(Qt::AlignRight);
            }
            m_fieldCells.value(id)->layout()->setSpacing(0);
            if(id=="gross")grid->addWidget(m_fieldCells.value(id),0,0,1,2);
            else if(id=="months")grid->addWidget(m_fieldCells.value(id),0,2);
            else deductionGrid->addWidget(m_fieldCells.value(id),0,id=="social"?0:id=="fund"?1:2);
        }
        m_form->addWidget(fields);m_fieldGrids<<grid<<deductionGrid;
        return;
    }
    if(scenario.id=="internet-labor") {
        QWidget* page=InternetLaborPanel::BuildInput(m_inputForm,m_form,m_fieldCells,m_inputs,m_fieldLabels);
        m_inputTitle->hide();m_actionRowHost->hide();m_body->widget(1)->hide();
        for(const char* name:{"internetLaborCalculateMonthly","internetLaborCalculateAnnual"}) {
            QPushButton* button=page->findChild<QPushButton*>(QLatin1String(name));
            const bool monthly=QLatin1String(name)==QLatin1String("internetLaborCalculateMonthly");
            connect(button,&QPushButton::clicked,this,[this,monthly](){
                if(m_worker)return;
                setProperty("internetLaborMonthlyOnly",monthly);Calculate();
            });
        }
        for(const char* name:{"internetLaborClearMonthly","internetLaborClearAnnual"})
            connect(page->findChild<QPushButton*>(QLatin1String(name)),&QPushButton::clicked,this,[this](){InvalidateResult();});
        connect(page->findChild<QPushButton*>("internetLaborExport"),&QPushButton::clicked,m_export,&QPushButton::click);
        return;
    }
    if(scenario.id=="property-sale") {
        m_inputTitle->hide();
        // Keep the calculation input in the request contract without displaying
        // a condition users do not need to maintain.
        if(QWidget* asOfCell=m_fieldCells.value("asOfDate")) {
            asOfCell->hide();
            m_form->addWidget(asOfCell); // Keep the automatic request field within this page's rebuild lifetime.
        }
        m_extraFields=new PropertySaleUi::ExtrasDialog(m_inputs,m_fieldCells,m_fieldLabels,this);
        auto extrasHover = new SourceHover(m_extraFields);
        extrasHover->setScenario(scenario.id);
        m_form->addWidget(new PropertySaleUi::Panel(m_inputs,m_fieldCells,m_fieldLabels,m_result,m_unit,
            static_cast<PropertySaleUi::ExtrasDialog*>(m_extraFields),m_inputForm));
        return;
    }
    if(scenario.id=="vat-sales" || scenario.id=="vat-credit") {
        m_inputTitle->hide();
        m_form->setSpacing(5);
        m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        const bool primarySales=scenario.id=="vat-sales";
        const QString alternateId=primarySales?QStringLiteral("vat-credit"):QStringLiteral("vat-sales");
        const QString alternateField=primarySales?QStringLiteral("sales"):QStringLiteral("credit");
        SmartTaxScenario alternate;
        for(const SmartTaxScenario& candidate:m_scenarios)
            if(candidate.id==alternateId) {alternate=candidate;break;}
        auto alternateCell=new QWidget(m_inputForm);
        auto alternateRow=new QHBoxLayout(alternateCell);
        alternateRow->setContentsMargins(0,0,0,0);alternateRow->setSpacing(8);
        auto alternateLabel=Label(alternateField=="sales"?
            QStringLiteral("当月开具的增值税销项发票不含税金额"):
            QStringLiteral("当月准备抵扣的进项发票税额"),"smartTaxFieldLabel",alternateCell);
        alternateLabel->setFixedWidth(320);
        auto alternateInput=new QLineEdit(alternateCell);
        alternateInput->setObjectName("smartTaxInput_"+alternateField);
        alternateInput->setAccessibleName(alternateLabel->text());
        alternateInput->setFixedHeight(26);
        alternateInput->setText(QStringLiteral("0.00"));
        alternateRow->addWidget(alternateLabel);alternateRow->addWidget(alternateInput,1);
        alternateRow->addWidget(Label(QStringLiteral("元"),"smartTaxSampleUnit",alternateCell));
        m_inputs.insert(alternateField,alternateInput);
        m_fieldCells.insert(alternateField,alternateCell);
        m_fieldLabels.insert(alternateField,alternateLabel);
        connect(alternateInput,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
        auto shared=new QWidget(m_inputForm);
        auto sharedLayout=new QVBoxLayout(shared);
        sharedLayout->setContentsMargins(0,0,0,0);sharedLayout->setSpacing(3);
        auto sharedHeading=new QHBoxLayout;
        QLabel* sharedTitle=Label(QStringLiteral("一般纳税人企业，需要关注增值税税负率指标，指标异常有可能引起税务侧的预警"),
            "smartTaxFieldLabel",shared);
        sharedTitle->setWordWrap(false);sharedTitle->setMinimumWidth(420);
        sharedHeading->addWidget(sharedTitle);
        sharedHeading->addStretch();
        m_openReport->setStyleSheet(QStringLiteral("QPushButton#smartTaxOpenReport{background:transparent;border:0;color:#1768B3;text-decoration:underline;font-weight:600;font-size:13px;padding:0;}"));
        m_openReport->setFixedHeight(17);
        sharedLayout->addLayout(sharedHeading);
        sharedLayout->addWidget(Label(QStringLiteral("增值税税负率＝（销项税额－进项税额）÷ 不含税销售额"),
            "smartTaxFieldLabel",shared));
        for(const QString& id:QStringList{"burden","outputRate"}) {
            m_fieldLabels.value(id)->setText(id=="burden"?
                QStringLiteral("本企业所在行业增值税税负率"):
                QStringLiteral("本企业销项发票增值税税率"));
            m_fieldLabels.value(id)->setFixedWidth(226);
            m_inputs.value(id)->setFixedHeight(26);
            sharedLayout->addWidget(m_fieldCells.value(id));
        }
        for(const QString& id:QStringList{"burden",primarySales?"credit":"sales"}) {
            auto row=qobject_cast<QHBoxLayout*>(m_fieldCells.value(id)->layout()->itemAt(0)->layout());
            row->addWidget(Label(id=="burden"?QStringLiteral("%"):QStringLiteral("元"),"smartTaxSampleUnit",m_fieldCells.value(id)));
        }
        auto burdenRow=qobject_cast<QHBoxLayout*>(m_fieldCells.value("burden")->layout()->itemAt(0)->layout());
        // The optional table is a historical VAT reference, separate from invoice-uplift margin data.
        auto reference=new QToolButton(shared);reference->setObjectName("taxBurdenIndustryReference");
        reference->setIcon(FieldIcons::edit());reference->setIconSize(QSize(18,18));
        reference->setAccessibleName(QStringLiteral("行业增值税税负率参考"));
        reference->setToolTip(QStringLiteral("选择行业增值税税负率历史参考值"));
        auto burdenInput=qobject_cast<QLineEdit*>(m_inputs.value("burden"));
        if(burdenInput) {
            burdenInput->setProperty("taxBurdenIndustryIndex",-1);
            connect(burdenInput,&QLineEdit::textChanged,this,[burdenInput,reference](const QString&){
                burdenInput->setProperty("taxBurdenIndustryIndex",-1);
                reference->setToolTip(QStringLiteral("选择行业增值税税负率历史参考值"));
            });
        }
        connect(reference,&QToolButton::clicked,this,[this,burdenInput,reference](){
            if(!burdenInput)return;
            TaxBurdenUi::IndustryDialog dialog(burdenInput->property("taxBurdenIndustryIndex").toInt(),this);
            if(dialog.exec()!=QDialog::Accepted)return;
            const int index=dialog.SelectedIndex();
            const QVector<TaxBurdenUi::IndustryRate> rates=TaxBurdenUi::IndustryRates();
            if(index<0 || index>=rates.size())return;
            const QSignalBlocker blocker(burdenInput);
            burdenInput->setText(QString::number(rates[index].rate,'g',12));
            burdenInput->setProperty("taxBurdenIndustryIndex",index);
            reference->setToolTip(QStringLiteral("已选择：%1（历史参考值）").arg(rates[index].industry));
            Invalidate();
        });
        if(burdenRow)burdenRow->addWidget(reference);
        else sharedHeading->addWidget(reference);
        m_form->addWidget(shared);
        QPushButton* secondaryClear=nullptr;
        auto addSection=[this,primarySales,alternateField,alternateCell,&secondaryClear](bool salesSection) {
            auto section=new QWidget(m_inputForm);
            section->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
            auto layout=new QVBoxLayout(section);
            layout->setContentsMargins(0,3,0,0);layout->setSpacing(3);
            QLabel* heading=Label(salesSection?QStringLiteral("场景一：由进项控销项"):
                QStringLiteral("场景二：由销项控进项"),"smartTaxGroupTitle",section);
            heading->setWordWrap(false);
            heading->setMinimumWidth(300);
            heading->setAlignment(Qt::AlignHCenter);
            layout->addWidget(heading);
            layout->addWidget(Label(salesSection?
                QStringLiteral("场景描述：已知当月准备抵扣的进项税额，推算当月的销项发票应该开具多少"):
                QStringLiteral("场景描述：已知当月已开具的增值税发票金额，推算当月应该抵扣多少进项"),
                "smartTaxFieldLabel",section));
            if(salesSection) {
                auto optionalCell=new QWidget(section);auto row=new QHBoxLayout(optionalCell);
                row->setContentsMargins(0,0,0,0);row->setSpacing(8);
                auto label=Label(QStringLiteral("当月准备抵扣的进项发票不含税金额（选填）"),"smartTaxFieldLabel",optionalCell);
                label->setFixedWidth(320);row->addWidget(label);
                auto edit=new QLineEdit(optionalCell);edit->setObjectName("smartTaxInput_creditBase");
                edit->setAccessibleName(label->text());edit->setFixedHeight(26);
                row->addWidget(edit,1);row->addWidget(Label(QStringLiteral("元"),"smartTaxSampleUnit",optionalCell));
                m_inputs.insert("creditBase",edit);m_fieldCells.insert("creditBase",optionalCell);
                m_fieldLabels.insert("creditBase",label);layout->addWidget(optionalCell);
                connect(edit,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
            }
            const QString field=salesSection?QStringLiteral("credit"):QStringLiteral("sales");
            if(field==alternateField)layout->addWidget(alternateCell);
            else {
                m_fieldLabels.value(field)->setText(salesSection?
                    QStringLiteral("当月准备抵扣的进项发票税额"):
                    QStringLiteral("当月开具的增值税销项发票不含税金额"));
                m_fieldLabels.value(field)->setFixedWidth(320);
                m_inputs.value(field)->setFixedHeight(26);
                layout->addWidget(m_fieldCells.value(field));
            }
            const bool primary=salesSection==primarySales;
            if(primary)layout->addWidget(m_actionRowHost);
            else {
                auto actions=new QHBoxLayout;
                actions->setContentsMargins(0,0,0,0);
                m_vatSecondaryRow=actions;
                m_dualCalculate=new QPushButton(salesSection?
                    QStringLiteral("计算当月能够开具的销项发票金额"):
                    QStringLiteral("计算当月能够抵扣的进项税额"),section);
                m_dualCalculate->setObjectName("smartTaxDualCalculate");
                m_dualCalculate->setStyleSheet(QStringLiteral("background:#1768B3;color:#FFFFFF;border:1px solid #1768B3;border-radius:4px;font-size:14px;font-weight:600;min-height:32px;"));
                m_dualCalculate->setFixedWidth(302);actions->addWidget(m_dualCalculate);

                auto clear=new QPushButton(QStringLiteral("清空结果"),section);
                secondaryClear=clear;
                m_vatSecondaryClear=clear;
                clear->setObjectName("smartTaxDualClear");clear->setFixedWidth(100);
                clear->setStyleSheet(QStringLiteral("background:#FFFFFF;color:#164B82;border:1px solid #88AFE0;border-radius:4px;min-height:32px;"));
                actions->addWidget(clear);actions->addStretch();layout->addLayout(actions);
            }
            QTextBrowser* browser=nullptr;
            if(primary)browser=m_result;
            else {
                auto secondary=new ResultBrowser(section);
                secondary->setObjectName("smartTaxDualResult");
                secondary->setAccessibleName(salesSection?QStringLiteral("由进项倒算销售额结果"):
                    QStringLiteral("由销项倒算进项结果"));
                secondary->setFont(m_result->font());
                secondary->SetNotice(QStringLiteral("尚未测算"));
                SetResultAppearance(secondary,false);
                m_dualResult=secondary;
                m_resultCardBrowsers<<secondary;
                browser=secondary;
            }
            browser->setFixedHeight(salesSection?120:70);
            browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            layout->addWidget(browser);
            if(!primary) {
                m_dualReport=new QPushButton(QStringLiteral("打开本场景完整报告"),section);
                m_dualReport->setObjectName("smartTaxDualOpenReport");
                m_dualReport->setFlat(true);m_dualReport->setEnabled(false);
                m_dualReport->setStyleSheet(QStringLiteral("color:#1768B3;text-decoration:underline;font-weight:600;border:0;background:transparent;font-size:13px;"));
                m_dualReport->setFixedHeight(17);
                m_dualReport->hide();
            }
            m_form->addWidget(section);
        };
        auto separator=[this](){
            auto line=new QFrame(m_inputForm);line->setFixedHeight(1);
            line->setStyleSheet("background:#C7D9EE;border:0;");m_form->addWidget(line);
        };
        separator();
        addSection(true);
        separator();
        addSection(false);
        for(auto button:{m_calculate,m_clearResult,m_dualCalculate,m_vatSecondaryClear}) {
            button->setProperty("vatOriginalHeight",QSize(button->minimumHeight(),button->maximumHeight()));
            button->setMaximumHeight(QWIDGETSIZE_MAX);
            button->installEventFilter(this);
        }
        FitVatActions(m_formScroll->viewport()->width());
        m_openReport->setText(primarySales?QStringLiteral("打开场景一完整报告"):
            QStringLiteral("打开场景二完整报告"));
        m_dualReport->setText(primarySales?QStringLiteral("打开场景二完整报告"):
            QStringLiteral("打开场景一完整报告"));
        m_form->addStretch();
        separator();
        m_openReport->hide();
        auto helpLinksWidget=new QWidget(m_inputForm);
        auto helpLinks=new FooterReading::Row(helpLinksWidget);
        helpLinks->setContentsMargins(0,0,0,0);
        for(bool abnormal:{false,true}) {
            auto help=new QPushButton(abnormal?QStringLiteral("税负率异常指什么"):
                QStringLiteral("增值税税负率计算方式"),helpLinksWidget);
            help->setObjectName(abnormal?"taxBurdenAbnormalHelp":"taxBurdenCalculationHelp");FooterReading::styleLink(help);
            help->setFlat(true);help->setStyleSheet("color:#1768B3;border:0;text-decoration:underline;font-weight:600;");
            helpLinks->addWidget(help);helpLinks->addStretch();
            connect(help,&QPushButton::clicked,this,[this,abnormal](){TaxBurdenUi::HelpDialog dialog(abnormal,this);dialog.exec();});
        }
        m_form->addWidget(helpLinksWidget);
        connect(m_dualCalculate,&QPushButton::clicked,this,[this,alternate](){
            const auto clearStaleResult=[this](const QString& notice){
                m_dualResultHtml.clear();m_dualReport->setEnabled(false);
                auto browser=static_cast<ResultBrowser*>(m_dualResult);
                browser->FinishReveal();browser->clear();SetResultAppearance(browser,false);
                browser->SetNotice(notice);
            };
            SmartTaxRequest request;request.scenarioId=alternate.id;request.unit=m_currentUnit;
            for(const SmartTaxField& field:alternate.fields) {
                QWidget* input=m_inputs.value(field.id);
                if(QComboBox* combo=qobject_cast<QComboBox*>(input))request.values.insert(field.id,combo->currentData().toDouble());
                else if(QLineEdit* edit=qobject_cast<QLineEdit*>(input)) {
                    bool ok=false;const double value=edit->text().trimmed().toDouble(&ok);
                    if(!ok) {clearStaleResult(QStringLiteral("请填写有效的")+field.label);return;}
                    request.values.insert(field.id,value);
                }
            }
            const SmartTaxResult result=SmartTaxEngine::Calculate(request);
            if(!result.ok) {clearStaleResult(result.error);return;}
            m_dualResultHtml=result.reportHtml.isEmpty()?RenderResult(result,&alternate):result.reportHtml;
            auto browser=static_cast<ResultBrowser*>(m_dualResult);
            browser->SetNotice(QString());SetResultAppearance(browser,true);
            browser->setHtml(TaxBurdenUi::ResultHtml(result,alternate.id=="vat-sales"));
            browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            browser->verticalScrollBar()->setValue(0);browser->StartReveal();
            m_dualReport->setEnabled(true);
        });
        connect(secondaryClear,&QPushButton::clicked,this,[this](){
                m_dualResultHtml.clear();m_dualReport->setEnabled(false);
                auto browser=static_cast<ResultBrowser*>(m_dualResult);
                browser->FinishReveal();browser->clear();SetResultAppearance(browser,false);
                browser->SetNotice(QStringLiteral("结果已清空。输入参数仍保留。"));
            });
        connect(m_dualReport,&QPushButton::clicked,this,[this](){
            if(m_dualResultHtml.isEmpty())return;
            if(!m_previewDirectory)m_previewDirectory=new QTemporaryDir(QDir::tempPath()+"/caishui-smart-tax-XXXXXX");
            if(!m_previewDirectory->isValid())return;
            const QString path=m_previewDirectory->filePath(QUuid::createUuid().toString()+".html");
            QSaveFile file(path);const QByteArray bytes=m_dualResultHtml.toUtf8();
            if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit())return;
            QDesktopServices::openUrl(QUrl::fromLocalFile(path));
        });
        // These compact rows include their borders in the fixed height. Override only
        // the inherited content minimum, which otherwise expands the painted frame.
        for(const QString& id:QStringList{"burden","outputRate","creditBase","credit","sales"}) {
            m_inputs.value(id)->setStyleSheet(QStringLiteral("min-height:0px;"));
            m_inputs.value(id)->setFixedHeight(26);
        }
        m_detail->setProperty("layoutMode","vat-dual");
        return;
    }
    if(scenario.id=="income-forms") {
        // The historical page compares four complete branches in a 2x2 result grid.
        // Keep every existing input widget and the original engine request unchanged.
        m_inputTitle->setText(QStringLiteral("四种收入方式的共同条件"));
        m_form->setSpacing(4);
        const QStringList shared={"gross","region","social","fund","special","socialMode"};
        const QMap<QString,QString> labels={
            {"gross",QStringLiteral("税前年收入总额")},{"region",QStringLiteral("所在地区")},
            {"social",QStringLiteral("每月社保个人承担")},{"fund",QStringLiteral("每月公积金个人承担")},
            {"special",QStringLiteral("每月专项附加扣除金额")},
            {"socialMode",QStringLiteral("劳务报酬、个体户模式下社保/公积金缴纳方式")},
            {"extraSocial",QStringLiteral("单位社保负担")},
            {"laborPayment",QStringLiteral("劳务发放方式")},
            {"assessedRate",QStringLiteral("个税税率")},
            {"exemptAmount",QStringLiteral("个税免税额度")},
            {"cost",QStringLiteral("一年能取得的有效成本费用")}};
        QWidget* fields=new QWidget(m_inputForm);
        fields->setObjectName("smartTaxIncomeFormCommon");
        if(m_skipDraftSnapshot) {
            m_incomeFormsSocialRules=SocialContributionRules();
            m_incomeFormsDeductions=DeductionSnapshot();
        }
        const auto alignNumber=[this](const QString& id){
            if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(id)))edit->setAlignment(Qt::AlignLeft);
        };
        for(const auto& field:scenario.fields)alignNumber(field.id);
        for(const char* id:{"social","fund"})
            connect(qobject_cast<QLineEdit*>(m_inputs.value(id)),&QLineEdit::textChanged,this,[this](){
                m_incomeFormsSocialRules=SocialContributionRules();
            });
        fields->setProperty("fieldIds",shared);fields->setProperty("columns",3);
        QGridLayout* sharedGrid=new QGridLayout(fields);
        sharedGrid->setContentsMargins(0,0,0,0);
        sharedGrid->setHorizontalSpacing(8);sharedGrid->setVerticalSpacing(1);
        for(int index=0;index<shared.size();++index) {
            const QString id=shared[index];
            m_fieldLabels.value(id)->setText(labels.value(id));
            m_fieldLabels.value(id)->setFixedWidth(id=="socialMode"?305:id=="region"?92:155);
            m_fieldLabels.value(id)->setWordWrap(false);
            m_inputs.value(id)->setMinimumWidth(100);
            m_inputs.value(id)->setFixedHeight(26);
            m_fieldCells.value(id)->layout()->setSpacing(0);
            auto inputRow=qobject_cast<QHBoxLayout*>(m_fieldCells.value(id)->layout()->itemAt(0)->layout());
            inputRow->setSpacing(0);
            // Match the editor-button width so money fields share the same trailing edge.
            if(id=="gross" || id=="fund")inputRow->addSpacing(20);
            if(id=="gross")sharedGrid->addWidget(m_fieldCells.value(id),0,0,1,2);
            else if(id=="region")sharedGrid->addWidget(m_fieldCells.value(id),0,2);
            else if(id=="socialMode")sharedGrid->addWidget(m_fieldCells.value(id),2,0,1,3);
            else sharedGrid->addWidget(m_fieldCells.value(id),1,index-2);
        }
        m_form->addWidget(fields);m_fieldGrids<<sharedGrid;
        const QStringList titles={QStringLiteral("工资+年终奖模式"),QStringLiteral("发放劳务报酬的模式"),
            QStringLiteral("核定个体户"),QStringLiteral("查账个体户")};
        const QList<QStringList> modeFields={{"extraSocial"},{"laborPayment"},
            {"assessedRate","exemptAmount"},{"cost"}};
        QGridLayout* cards=qobject_cast<QGridLayout*>(m_resultCards->layout());
        for(int index=0;index<titles.size();++index) {
            QFrame* card=new QFrame(m_resultCards);card->setObjectName("smartTaxModeCard");
            QVBoxLayout* layout=new QVBoxLayout(card);
            layout->setContentsMargins(0,0,0,3);layout->setSpacing(2);
            QHBoxLayout* heading=new QHBoxLayout;
            heading->setContentsMargins(0,0,0,0);heading->setSpacing(4);
            QLabel* title=Label(titles[index],"smartTaxModeTitle",card);
            title->setWordWrap(false);
            title->setFixedWidth(title->fontMetrics().width(titles[index])+5);
            heading->addWidget(title);
            heading->addStretch();
            if(index==0) {
                auto option=qobject_cast<QComboBox*>(m_inputs.value("extraSocial"));
                QWidget* unusedCell=m_fieldCells.value("extraSocial");
                unusedCell->setParent(card); unusedCell->hide();
                QCheckBox* check=new QCheckBox(QStringLiteral("单位额外还承担社保公积金单位方面的费用"),card);
                check->setObjectName("smartTaxExtraSocialCheckbox");
                check->setAccessibleName(check->text());
                check->setToolTip(QStringLiteral("全年收入全部发给个人，单位另外支付员工社保、公积金的单位承担部分时勾选。"));
                QFont optionFont=check->font();optionFont.setPixelSize(12);check->setFont(optionFont);
                check->setFixedSize(check->fontMetrics().width(check->text())+24,26);
                check->setChecked(option->currentData().toInt()==1);
                connect(check,&QCheckBox::toggled,option,[option](bool checked){
                    option->setCurrentIndex(option->findData(checked?1:0));
                });
                connect(option,QOverload<int>::of(&QComboBox::currentIndexChanged),check,[option,check](){
                    const QSignalBlocker blocker(check);
                    check->setChecked(option->currentData().toInt()==1);
                });
                heading->addWidget(check);
            }
            for(const QString& id:modeFields[index]) {
                if(index==0)continue;
                m_fieldLabels.value(id)->setText(labels.value(id));
                m_fieldLabels.value(id)->setFixedWidth(id=="cost"?170:
                    index==2?(id=="assessedRate"?55:90):index==0?85:95);
                m_fieldLabels.value(id)->setWordWrap(false);
                m_inputs.value(id)->setMinimumWidth(index==2?55:75);
                m_inputs.value(id)->setFixedHeight(26);
                m_fieldCells.value(id)->setFixedWidth(id=="cost"?290:
                    index==2?(id=="assessedRate"?150:205):index==0?270:260);
                heading->addWidget(m_fieldCells.value(id));
            }
            layout->addLayout(heading);
            ResultBrowser* browser=new ResultBrowser(card);
            browser->setObjectName("smartTaxModeResult"+QString::number(index));
            browser->setAccessibleName(titles[index]+QStringLiteral("测算结果"));
            browser->setFont(m_result->font());browser->setMinimumHeight(40);
            browser->SetNotice(QStringLiteral("尚未测算"));SetResultAppearance(browser,false);
            cardActions(browser);
            layout->addWidget(browser,1);
            m_resultCardBrowsers<<browser;
            cards->addWidget(card,index/2,index%2);
        }
        for(int axis=0;axis<2;++axis){cards->setRowStretch(axis,1);cards->setColumnStretch(axis,1);}
        cards->setRowStretch(2,0);
        m_detail->setProperty("layoutMode","four-forms");
        return;
    }
    if(scenario.id=="intermediary") {
        if(m_skipDraftSnapshot) {
            m_intermediaryDeductions=DeductionSnapshot();
            m_intermediarySocialRules=SocialContributionRules();
        }
        for(const char* id:{"social","fund"})
            connect(qobject_cast<QLineEdit*>(m_inputs.value(id)),&QLineEdit::textEdited,this,[this](){
                m_intermediarySocialRules=SocialContributionRules();
            });
        m_actionLead->setFixedWidth(20);m_actionGap->setFixedWidth(12);
        m_openReport->setText(QStringLiteral("生成详细算税报告"));
        m_openReport->setFixedSize(170,31);
        m_openReport->setStyleSheet(QStringLiteral("QPushButton#smartTaxOpenReport{background:#EEF5FC;color:#1768B3;border:1px solid #C7D9EE;border-radius:4px;font-size:15px;padding:0 8px;}"));
        auto actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());
        actions->insertWidget(actions->indexOf(m_calculate)+1,m_openReport);
        m_openReport->setEnabled(false);m_openReport->show();
        auto compliance=new QPushButton(QStringLiteral("查看合规要点"),m_actionRowHost);
        compliance->setObjectName("intermediaryCompliance");
        compliance->setStyleSheet(m_clearResult->styleSheet());
        actions->insertWidget(actions->indexOf(m_openReport)+1,compliance);m_footerLinks<<compliance;
        OriginalHelp::Bind(compliance,"jjfhg");
        const QStringList topics={QString(),"jjfhf","jjfbl","dejjf","jjfgsjs"};
        for(int index=1;index<topics.size() && index<m_footerLinks.size();++index) {
            auto link=m_footerLinks[index];link->setEnabled(true);link->setToolTip(QString());
            OriginalHelp::Bind(link,topics[index]);
        }
        // Keep result-affecting conditions beside the comparison instead of hiding them in a modal.
        m_form->setSpacing(0);
        const QMap<QString,QString> shortLabels={
            {"gross",QStringLiteral("居间总金额")},{"region",QStringLiteral("所在地区")},
            {"payment",QStringLiteral("发放方式")},{"months",QStringLiteral("领取月份")},
            {"socialMode",QStringLiteral("原个人社保公积金模式")},{"extraSocial",QStringLiteral("社保额外承担")},
            {"salary",QStringLiteral("原月工资")},{"bonus",QStringLiteral("原年终奖")},
            {"social",QStringLiteral("每月社保")},{"fund",QStringLiteral("每月公积金")},
            {"special",QStringLiteral("每月专项附加扣除")}};
        m_inputTitle->setText(QStringLiteral("六种领取方式的共同条件"));
        QWidget* payment=m_fieldCells.value("payment");
        m_fieldLabels.value("payment")->setText(shortLabels.value("payment"));
        m_fieldLabels.value("payment")->setFixedWidth(62);
        m_inputs.value("payment")->setMinimumWidth(150);
        m_intermediaryPaymentHost->layout()->addWidget(payment);
        m_intermediaryPaymentHost->show();
        QWidget* fields=new QWidget(m_inputForm);
        fields->setObjectName("smartTaxIntermediaryCompactFields");
        // Match the 26px rows, including focus borders, instead of inheriting the 34px global minimum.
        fields->setStyleSheet(QStringLiteral("QLineEdit,QComboBox{min-height:22px;max-height:26px;padding:0 4px;}"));
        fields->setProperty("fieldIds",QStringList{"gross","region","socialMode","salary","bonus","social","fund","special","months","extraSocial"});
        auto* rows=new QVBoxLayout(fields);
        rows->setContentsMargins(0,0,0,0);rows->setSpacing(0);
        const QMap<QString,int> labelWidths={{"gross",80},{"region",62},{"socialMode",155},
            {"salary",58},{"bonus",58},{"social",62},{"fund",62},{"special",130},
            {"months",72},{"extraSocial",104},{"payment",62}};
        const QMap<QString,int> inputWidths={{"gross",130},{"region",112},{"socialMode",195},
            {"salary",82},{"bonus",82},{"social",82},{"fund",82},{"special",92},
            {"months",72},{"extraSocial",166},{"payment",150}};
        const auto addRow=[this,fields,&shortLabels,&labelWidths,&inputWidths,rows](
            const QString& name,const QStringList& ids,const QList<int>& stretch) {
            auto* row=new QWidget(fields);row->setObjectName(name);
            row->setFixedHeight(26);
            auto* layout=new QHBoxLayout(row);layout->setContentsMargins(0,0,0,0);layout->setSpacing(6);
            for(int index=0;index<ids.size();++index) {
                const QString id=ids[index];
                QLabel* label=m_fieldLabels.value(id);label->setText(shortLabels.value(id));
                label->setFixedWidth(labelWidths.value(id));label->setFixedHeight(26);label->setWordWrap(false);
                label->setAlignment(Qt::AlignLeft|Qt::AlignVCenter);
                QWidget* input=m_inputs.value(id);input->setMinimumWidth(inputWidths.value(id));input->setFixedHeight(26);
                QWidget* cell=m_fieldCells.value(id);cell->layout()->setSpacing(0);
                cell->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
                layout->addWidget(cell,stretch.value(index,1));
            }
            rows->addWidget(row);
            return row;
        };
        addRow("smartTaxIntermediaryPrimaryRow",{"gross","region","socialMode"},{3,2,5});
        addRow("smartTaxIntermediarySecondaryRow",{"salary","bonus","social","fund","special","months","extraSocial"},{2,2,2,2,3,2,3});
        m_extraFieldsButton->hide();
        m_extraFields=nullptr;
        m_form->addWidget(fields);
        m_bossElapsed->clear();m_bossElapsed->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
        m_resultActionsLayout->insertWidget(0,m_bossElapsed);m_bossElapsed->show();
        const QStringList modeTitles={QStringLiteral("入职员工发工资"),
            QStringLiteral("个人代开居间费(劳务报酬)发票的模式"),QStringLiteral("注册核定个体户"),
            QStringLiteral("注册查账个体户"),QStringLiteral("注册个人独资/合伙企业"),
            QStringLiteral("注册有限公司")};
        const QList<QStringList> modeFields={{},{},{"assessedRate","exemptAmount"},
            {"cost"},{"partnershipCost"},{"companyCost","bossSalary"}};
        QGridLayout* cards=qobject_cast<QGridLayout*>(m_resultCards->layout());
        for(int index=0;index<modeTitles.size();++index) {
            QFrame* card=new QFrame(m_resultCards);
            card->setObjectName("smartTaxModeCard");
            QVBoxLayout* layout=new QVBoxLayout(card);
            layout->setContentsMargins(0,0,0,3); layout->setSpacing(2);
            auto heading=new QHBoxLayout;
            heading->setContentsMargins(0,0,0,0);heading->setSpacing(5);
            QLabel* modeTitle=Label(modeTitles[index],"smartTaxModeTitle",card);
            modeTitle->setWordWrap(false);
            modeTitle->setFixedWidth(modeTitle->fontMetrics().width(modeTitles[index])+5);
            heading->addWidget(modeTitle);
            if(!modeFields[index].isEmpty()) heading->addStretch();
            for(const QString& id:modeFields[index]) {
                const QMap<QString,QString> labels={
                    {"assessedRate",QStringLiteral("个税税率")},
                    {"exemptAmount",QStringLiteral("个税免税额度")},
                    {"cost",QStringLiteral("一年能取得的有效成本费用")},
                    {"partnershipCost",QStringLiteral("一年能取得的有效成本费用")},
                    {"companyCost",QStringLiteral("年成本费用")},
                    {"bossSalary",QStringLiteral("年老板工资")}};
                m_fieldLabels.value(id)->setText(labels.value(id));
                m_fieldLabels.value(id)->setFixedWidth(id=="bossSalary"?82:
                    id=="exemptAmount"?85:id=="cost" || id=="partnershipCost"?160:
                    id=="companyCost"?70:55);
                m_fieldLabels.value(id)->setWordWrap(false);
                m_inputs.value(id)->setMinimumWidth(id=="assessedRate"?50:index==5?60:75);
                m_inputs.value(id)->setFixedHeight(26);
                m_fieldCells.value(id)->setFixedWidth(index==2?(id=="exemptAmount"?210:145):
                    index==3 || index==4?300:index==5?(id=="bossSalary"?190:165):185);
                heading->addWidget(m_fieldCells.value(id));
            }
            layout->addLayout(heading);
            ResultBrowser* browser=new ResultBrowser(card);
            browser->setObjectName("smartTaxModeResult"+QString::number(index));
            browser->setAccessibleName(modeTitles[index]+QStringLiteral("测算结果"));
            browser->setFont(m_result->font());
            browser->setMinimumHeight(28);
            browser->SetNotice(QStringLiteral("尚未测算"));
            SetResultAppearance(browser,false);
            cardActions(browser);
            layout->addWidget(browser,1);
            m_resultCardBrowsers<<browser;
            cards->addWidget(card,index/2,index%2);
        }
        for(int row=0;row<3;++row) cards->setRowStretch(row,1);
        cards->setHorizontalSpacing(6);
        cards->setColumnStretch(0,485);
        cards->setColumnStretch(1,515);
        m_detail->setProperty("layoutMode","six-modes");
        return;
    }
    if(scenario.id=="boss-income") {ArrangeBossIncomeFields();return;}
    const QString mode=plan.value("layout").toString("compact");
    const bool dense=scenario.fields.size()>=6 || !scenario.recordColumns.isEmpty();
    m_detail->setProperty("layoutMode",mode);
    m_body->setOrientation(Qt::Vertical);
    m_body->setStretchFactor(0,5); m_body->setStretchFactor(1,6);
    m_inputTitle->setText(plan.value("inputTitle").toString(QStringLiteral("计算参数")));
    m_resultTitle->setText(plan.value("resultTitle").toString(QStringLiteral("计算结果")));
    m_result->setMinimumHeight(120);
    if(dense) m_form->setSpacing(scenario.recordColumns.isEmpty()?6:4);
    if((scenario.fields.size()>=10 || !scenario.recordColumns.isEmpty()) && scenario.id!="equity-structure") {
        QWidget* flat=new QWidget(m_inputForm);
        QGridLayout* grid=new QGridLayout(flat);
        grid->setContentsMargins(0,0,0,0); grid->setHorizontalSpacing(7); grid->setVerticalSpacing(4);
        QSet<QString> placed;
        int position=0;
        const auto addField=[&](const QString& id) {
            if(!m_fieldCells.contains(id) || placed.contains(id)) return;
            QLabel* label=m_fieldLabels.value(id);
            label->setFixedWidth(96);
            label->setToolTip(label->text());
            m_inputs.value(id)->setMinimumWidth(100);
            grid->addWidget(m_fieldCells.value(id),position/4,position%4);
            placed.insert(id); ++position;
        };
        for(const auto value:plan.value("sections").toArray()) {
            const auto section=value.toObject();
            const QString title=section.value("title").toString();
            if(!title.isEmpty()) {
                QLabel* heading=Label(title,"smartTaxGroupTitle",flat);
                grid->addWidget(heading,position/4,position%4);
                ++position;
            }
            for(const auto field:section.value("fields").toArray()) addField(field.toString());
        }
        for(const SmartTaxField& field:scenario.fields) addField(field.id);
        m_form->addWidget(flat);
        m_detail->setProperty("layoutMode","dense-grid");
        return;
    }
    QSet<QString> placed;
    auto addSection=[&](QString title,QStringList ids,int columns){
        if(dense) columns=4;
        QWidget* section=new QWidget(m_inputForm); section->setObjectName("smartTaxFieldSection");
        section->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
        QVBoxLayout* layout=new QVBoxLayout(section); layout->setContentsMargins(0,0,0,0); layout->setSpacing(dense?2:6);
        if(!title.isEmpty()) layout->addWidget(Label(title,"smartTaxGroupTitle",section));
        QWidget* fields=new QWidget(section); fields->setProperty("fieldIds",ids); fields->setProperty("columns",columns);
        fields->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
        QGridLayout* grid=new QGridLayout(fields); grid->setContentsMargins(0,0,0,0); grid->setHorizontalSpacing(dense?7:14); grid->setVerticalSpacing(dense?4:9);
        int position=0;
        for(const QString& id:ids) if(m_fieldCells.contains(id) && !placed.contains(id)) {
            if(dense) {
                QLabel* label=m_fieldLabels.value(id);
                label->setFixedWidth(96);
                label->setToolTip(label->text());
                m_inputs.value(id)->setMinimumWidth(100);
            }
            grid->addWidget(m_fieldCells[id],position/columns,position%columns); ++position;
            m_fieldCells[id]->show(); placed.insert(id);
        }
        layout->addWidget(fields); m_form->addWidget(section); m_fieldGrids<<grid;
    };
    for(const auto value:plan.value("sections").toArray()) {
        const auto section=value.toObject(); QStringList ids;
        for(const auto field:section.value("fields").toArray()) ids<<field.toString();
        addSection(section.value("title").toString(),ids,qBound(1,section.value("columns").toInt(2),2));
    }
    // A future engine field stays usable even before a presentation plan is supplied.
    QStringList remaining;
    for(const auto& field:scenario.fields) if(!placed.contains(field.id)) remaining<<field.id;
    if(!remaining.isEmpty()) addSection(QStringLiteral("计算参数"),remaining,2);
}

void SmartTaxWorkspace::ArrangeBossIncomeFields()
{
    m_body->setOrientation(Qt::Vertical);
    m_detail->setProperty("layoutMode","boss-income");
    m_description->setText(QStringLiteral("公司赚钱的情况下，给老板发多少工资合适"));
    m_description->setAlignment(Qt::AlignHCenter);
    m_description->setStyleSheet(QStringLiteral("color:#164B82;font-size:18px;font-weight:700;"));
    m_detail->layout()->setContentsMargins(35,37,35,20);
    m_detail->layout()->setSpacing(4);
    for(int panel=0;panel<2;++panel) {
        m_body->widget(panel)->layout()->setContentsMargins(0,4,0,4);
        m_body->widget(panel)->layout()->setSpacing(4);
    }
    m_formScroll->widget()->layout()->setSpacing(0);
    m_inputTitle->hide();m_resultTitle->hide();m_resultUnitLabel->hide();m_status->hide();
    m_copy->hide();m_export->hide();m_openReport->hide();
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_form->setSpacing(4);
    m_actionLead->setFixedWidth(200);m_actionGap->setFixedWidth(86);
    m_calculate->setFixedWidth(145);m_clearResult->setFixedWidth(145);
    m_bossElapsed->show();m_bossElapsed->clear();
    m_result->document()->setDocumentMargin(6);
    const auto heading=[this](const QString& text,const QString& name) {
        QLabel* label=Label(text,"smartTaxGroupTitle",m_inputForm);
        label->setObjectName(name);label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet(QStringLiteral("color:#1768B3;font-size:15px;font-weight:600;"));
        m_form->addWidget(label);
    };
    const QMap<QString,QString> labels={
        {"profit",QStringLiteral("预估公司一年能赚到")},{"incomeRate",QStringLiteral("企业属性")},
        {"people",QStringLiteral("领工资人数")},{"social",QStringLiteral("每月社保个人承担金额")},
        {"fund",QStringLiteral("每月公积金个人承担金额")},
        {"special",QStringLiteral("每月专项附加扣除个人承担金额")}};
    const auto field=[this,&labels](const QString& id) {
        QWidget* cell=m_fieldCells.value(id);QLabel* label=m_fieldLabels.value(id);
        label->setText(labels.value(id));label->setWordWrap(false);label->setFixedWidth(252);
        QHBoxLayout* row=qobject_cast<QHBoxLayout*>(cell->layout()->itemAt(0)->layout());
        row->setSpacing(6);
        QWidget* input=m_inputs.value(id);input->setMinimumHeight(28);
        if(id=="incomeRate") {
            QComboBox* combo=qobject_cast<QComboBox*>(input);combo->setParent(cell);combo->hide();
            row->removeWidget(combo);
            const QList<int> values={25,15,5};
            const QStringList titles={QStringLiteral("一般企业(所得税25%)"),
                QStringLiteral("高新企业(所得税15%)"),QStringLiteral("小微企业(所得税5%)")};
            for(int index=0;index<values.size();++index) {
                auto radio=new QRadioButton(titles[index],cell);
                radio->setObjectName("bossIncomeType_"+QString::number(values[index]));
                radio->setChecked(combo->currentData().toInt()==values[index]);
                row->addWidget(radio,1);
                if(index==0)label->setBuddy(radio);
                connect(radio,&QRadioButton::clicked,this,[combo,values,index](){combo->setCurrentIndex(combo->findData(values[index]));});
                connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[combo,radio,values,index](){radio->setChecked(combo->currentData().toInt()==values[index]);});
            }
        } else {
            QLabel* unit=Label(id=="people"?QStringLiteral("人"):
                m_currentUnit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"),"smartTaxSampleUnit",cell);
            unit->setFixedWidth(32);row->addWidget(unit);
        }
        m_form->addWidget(cell);cell->show();
    };
    heading(QStringLiteral("公司情况"),"bossIncomeCompanyHeading");field("profit");
    auto note=Label(QStringLiteral("以上填写的能赚到的金额，是公司收入扣除掉相应成本费用之后的金额；注意扣除的成本费用，不包含以下人员的工资+年终奖以及社保公积金等公司承担的部分"),"bossIncomeProfitNote",m_inputForm);
    note->setWordWrap(true);note->setStyleSheet(QStringLiteral("color:#315A80;font-size:12px;"));
    m_form->addWidget(note);field("incomeRate");m_form->addSpacing(4);
    heading(QStringLiteral("领工资人员情况"),"bossIncomePeopleHeading");
    for(const char* id:{"people","social","fund","special"})field(id);
    const QStringList titles={QStringLiteral("公司利润如何分配?"),QStringLiteral("小微企业赚的钱如何分配?"),
        QStringLiteral("一般企业赚的钱如何分配?"),QStringLiteral("老板领工资的6个注意事项")};
    for(int index=0;index<titles.size();++index) {
        auto link=new QPushButton(titles[index],m_body->widget(1));
        link->setObjectName("bossIncomeArticle_"+QString::number(index));FooterReading::styleLink(link);
        link->setFixedHeight(24);
        link->setStyleSheet(QStringLiteral("QPushButton{border:0;background:transparent;font-size:13px;padding:0;}"));
        const QStringList assets={"gslrfp","xwqyzqfp","ybqyzqfp","lblgz"};
        OriginalHelp::Bind(link,assets.at(index));
        m_resultActionsLayout->insertWidget(index,link,1);m_footerLinks<<link;
    }
    m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void SmartTaxWorkspace::UpdateBossIncomeResultGeometry()
{
    if(CurrentScenario().id!="boss-income")return;
    m_form->activate();m_inputForm->updateGeometry();
    const int width=qMax(320,m_result->viewport()->width());
    m_result->document()->setTextWidth(width);
    // Size the complete content, rather than suppressing overflow or cropping the last paragraph.
    const int resultHeight=m_resultHtml.isEmpty()?180:
        qMax(180,int(std::ceil(m_result->document()->size().height()))+4);
    const int inputHeight=m_inputForm->sizeHint().height()+m_actionRowHost->sizeHint().height()+12;
    m_body->widget(0)->setFixedHeight(inputHeight);
    m_result->setFixedHeight(resultHeight);
    m_body->widget(1)->layout()->activate();
    const int resultPanelHeight=m_body->widget(1)->layout()->sizeHint().height();
    m_body->widget(1)->setFixedHeight(resultPanelHeight);
    m_body->setHandleWidth(4);m_body->setFixedHeight(inputHeight+resultPanelHeight+4);
    m_body->setSizes({inputHeight,resultPanelHeight});m_resultSpacer->hide();
    if(m_bodyLineLayout)m_bodyLineLayout->setAlignment(m_body,Qt::AlignTop);
    m_detail->layout()->activate();
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::RefreshFormGeometry()
{
    if(TaxCost::Owns(CurrentScenario().id))return;
    if(CurrentScenario().id=="vehicle-rental" && m_vehicleRentalPanel) {
        m_form->invalidate();m_form->activate();m_inputForm->updateGeometry();return;
    }
    if(CurrentScenario().id=="severance" || CurrentScenario().id=="property-rental") {
        m_form->invalidate();m_form->activate();m_inputForm->updateGeometry();return;
    }
    if(IsSampleScenario(CurrentScenario().id)) {
        m_inputForm->show();
        m_form->invalidate();m_form->activate();m_inputForm->updateGeometry();
        return;
    }
    for(QGridLayout* grid:m_fieldGrids) {
        while(QLayoutItem* item=grid->takeAt(0)) delete item;
        const int columns=grid->parentWidget()->property("columns").toInt();
        for(int i=0;i<4;++i) grid->setColumnStretch(i,i<columns?1:0);
        int shown=0;
        for(const QString& id:grid->parentWidget()->property("fieldIds").toStringList()) {
            QWidget* cell=m_fieldCells.value(id);
            if(cell && !cell->isHidden()) {
                if(grid->parentWidget()->objectName()=="smartTaxIncomeFormCommon") {
                    if(id=="gross")grid->addWidget(cell,0,0,1,2);
                    else if(id=="region")grid->addWidget(cell,0,2);
                    else if(id=="socialMode")grid->addWidget(cell,2,0,1,3);
                    else grid->addWidget(cell,1,id=="social"?0:id=="fund"?1:2);
                } else if(grid->parentWidget()->objectName()=="smartTaxPeopleCommon") {
                    if(id=="gross")grid->addWidget(cell,0,0,1,2);
                    else if(id=="months")grid->addWidget(cell,0,2);
                    else grid->addWidget(cell,1,id=="social"?0:id=="fund"?1:2);
                } else if(grid->parentWidget()->objectName()=="smartTaxPropertySaleCommon") {
                    if(id=="region")grid->addWidget(cell,0,0);
                    else if(id=="propertyType")grid->addWidget(cell,1,0,1,2);
                    else if(id=="purchaseDate")grid->addWidget(cell,2,0);
                    else if(id=="onlyHome")grid->addWidget(cell,2,1);
                    else if(id=="salePrice")grid->addWidget(cell,2,2);
                    else if(id=="priceProof")grid->addWidget(cell,3,0,1,2);
                    else grid->addWidget(cell,4,0,1,2);
                } else grid->addWidget(cell,shown/columns,shown%columns);
                ++shown;
            }
        }
        grid->parentWidget()->parentWidget()->setVisible(shown>0);
    }
    m_form->invalidate(); m_form->activate();
    m_inputForm->updateGeometry();
}

void SmartTaxWorkspace::UpdateConditionalFields()
{
    const QString id=CurrentScenario().id;
    auto selected=[this](const char* key){QComboBox* c=qobject_cast<QComboBox*>(m_inputs.value(key));return c?c->currentData().toInt():0;};
    auto visible=[this](const char* key,bool show){QWidget* w=m_inputs.value(key);if(w){w->setVisible(show);if(QWidget* cell=m_fieldCells.value(key))cell->setVisible(show);}};
    if(id=="intermediary") {
        const int socialMode=selected("socialMode");
        const bool flexible=socialMode==1;
        const bool otherEmployer=socialMode==0;
        const bool quarterly=selected("payment")==1;
        visible("months",quarterly || flexible);
        visible("extraSocial",flexible);
        visible("salary",otherEmployer);visible("bonus",otherEmployer);
        visible("social",socialMode!=2);visible("fund",socialMode!=2);
    }
    if(id=="invoice-uplift" || id=="procurement") {
        QComboBox* invoice=qobject_cast<QComboBox*>(m_inputs.value("invoiceType"));
        if(invoice){
            const int old=invoice->currentData().toInt(); QSignalBlocker block(invoice); invoice->clear();
            QStringList options=selected("general")==1?QStringLiteral("13% 发票|9% 发票|6% 发票").split('|'):QStringLiteral("普票：未超过免税额度|普票：已超过免税额度|3% 专票|1% 专票|免税发票").split('|');
            if(id=="invoice-uplift" && selected("general")==0)
                options[0]=QStringLiteral("普票(季度未超30万，普票免征增值税)");
            if(selected("general")==1 && id=="procurement")options<<QStringLiteral("免税发票");
            for(int i=0;i<options.size();++i)invoice->addItem(options[i],i);invoice->setCurrentIndex(qMin(old,options.size()-1));
        }
        if(id=="procurement"){visible("salePrice",selected("withSale")==1);visible("invoiceType",selected("withSale")==1);}
        else if(m_inputs.value("burden"))if(QLabel* label=m_fieldLabels.value("burden"))label->setText(
            IsSampleScenario(id)?(selected("general")==1?QStringLiteral("企业增值税税负率"):QStringLiteral("企业毛利率")):
            (selected("general")==1?QStringLiteral("本企业或行业增值税税负率（%）"):QStringLiteral("本企业或行业毛利率（%）")));
    }
    if(id=="invoice-uplift") {
        if(auto edit=findChild<QToolButton*>("invoiceUpliftMarginEdit"))edit->setVisible(selected("general")==0);
        if(auto edit=findChild<QToolButton*>("invoiceUpliftVatEdit"))edit->setVisible(selected("general")==1);
    }
    if(id.startsWith("personal-business")){visible("costOrProfitRate",selected("assessed")==0);visible("profitRate",selected("assessed")==1);}
    if(id.startsWith("loan-")){visible("unpaidCapital",selected("capitalPaid")==0);visible("annualRate",selected("chargeInterest")==1);}
    if(id=="vehicle-rental"){
        if(m_vehicleRentalPanel){m_vehicleRentalPanel->RefreshConditions();return;}
        visible("employee",selected("agreement")==0); const bool wages=selected("agreement")==0 && selected("employee")==1;
        for(const char* key:{"salary","social","fund","special"})visible(key,wages);
    }
    if(id=="internet-labor")visible("salaryAnnual",selected("employed")==1);
    if(id=="severance")visible("lastSalary",selected("departure")==5);
    if(id=="bonus-planning")visible("minimumSalary",selected("salaryFloor")!=0);
    if(id=="multi-source-income" && m_multiSourcePanel) {
        m_multiSourcePanel->SetUnit(m_currentUnit);
        QTimer::singleShot(0,this,[this](){UpdateMultiSourceResultGeometry();});
    }
    if(id=="annual-planning"){
        // Parameters are carried by the confirmed versioned rules, never by
        // extra user-visible rows below the five annual inputs.
        for(const char* key:{"socialMin","socialMax","pensionRate","medicalRate","unemploymentRate",
                             "fundMin","fundMax","fundRate","extraFundRate"})visible(key,false);
        UpdateAnnualComputedFields();
    }
    if(id=="capital-reduction"){visible("reductionRate",selected("reductionMode")==0);if(m_records)m_records->setColumnHidden(3,selected("reductionMode")==0);}
    RefreshFormGeometry();
}

void SmartTaxWorkspace::BuildBonusPlanningPanel()
{
    m_description->hide();m_inputTitle->hide();m_status->hide();m_actionRowHost->hide();
    m_sourceHelp->hide();m_materialMenuButton->hide();
    findChild<QPushButton*>("smartTaxParameters")->hide();
    m_resultTitle->hide();m_resultUnitLabel->hide();m_body->widget(1)->hide();
    m_form->setSpacing(0);m_bodyLead->setFixedWidth(0);m_bodyTrail->setFixedWidth(0);
    m_body->widget(0)->layout()->setContentsMargins(0,0,0,0);
    m_body->widget(0)->layout()->removeWidget(m_formScroll);
    m_bonusOriginalForm=m_formScroll->takeWidget();
    m_bonusOriginalForm->setParent(m_body->widget(0));m_bonusOriginalForm->hide();
    // Keep widget lookup names attached to the active bonus form and result.
    m_inputForm->setObjectName("smartTaxInactiveInputForm");m_result->setObjectName("smartTaxInactiveResult");
    m_bonusPanel=new BonusPlanningPanel(m_bonusState,m_currentUnit,m_body->widget(0),m_calculate,m_formScroll);
    m_bonusPanel->allowed=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
    m_bonusPanel->invalidated=[this](){
        ++m_revision;m_resultHtml.clear();m_copy->setEnabled(false);m_export->setEnabled(false);m_openReport->setEnabled(false);
    };
    m_bonusPanel->completed=[this](const SmartTaxResult& result){
        m_resultHtml=RenderResult(result);m_copy->setEnabled(true);m_export->setEnabled(true);m_openReport->setEnabled(true);
    };
    m_body->widget(0)->layout()->addWidget(m_bonusPanel);m_inputs=m_bonusPanel->Inputs();
    if(!m_initialDrafts.contains("bonus-planning"))m_initialDrafts.insert("bonus-planning",m_bonusPanel->Draft());
    RestoreDraft("bonus-planning",false);m_formScenarioId="bonus-planning";
    m_form->invalidate();m_form->activate();m_bonusPanel->Invalidate();UpdateBodyLayout();
}

void SmartTaxWorkspace::BuildVehicleRentalPanel()
{
    // Restore every borrowed presentation property before another scenario uses it.
    auto saved=new SeveranceUi::BorrowedState(m_detail);
    saved->setObjectName("vehicleRentalBorrowedState");
    for(QWidget* widget:{m_detail,static_cast<QWidget*>(m_body),m_body->widget(0),m_body->widget(1),
        static_cast<QWidget*>(m_result),static_cast<QWidget*>(m_formScroll),m_inputForm,
        static_cast<QWidget*>(m_calculate),static_cast<QWidget*>(m_clearResult),m_actionLead,m_actionGap})saved->Save(widget);
    saved->Save(m_form);saved->Save(m_body->widget(0)->layout());saved->Save(m_body->widget(1)->layout());
    for(int i=0;i<m_form->count();++i)if(auto section=m_form->itemAt(i)->widget())section->hide();
    m_vehicleRentalPanel=new VehicleRentalPanel(m_inputs,m_inputForm);
    m_vehicleRentalPanel->allowed=[this](){return CurrentScenario().id=="vehicle-rental" && m_detail->isVisible() &&
        (!m_authorization || m_authorization->Allows("smart-tax"));};
    m_form->addWidget(m_vehicleRentalPanel);m_form->setSpacing(0);
    m_fieldCells.clear();m_fieldGrids.clear();m_fieldErrors.clear();
    m_inputTitle->hide();m_description->hide();m_categoryTitle->hide();m_supportRow->hide();
    m_unit->hide();m_unitLabel->hide();m_resultUnitLabel->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();findChild<QPushButton*>("smartTaxParameters")->hide();
    m_copy->hide();m_export->hide();m_openReport->hide();m_resultSpacer->hide();
    m_resultTitle->setText(QStringLiteral("结果"));
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->document()->setDocumentMargin(6);
    m_body->widget(0)->layout()->setContentsMargins(12,6,12,6);
    m_body->widget(0)->layout()->setSpacing(4);
    m_body->widget(1)->layout()->setContentsMargins(12,6,12,6);
    m_calculate->setFixedSize(145,32);m_clearResult->setFixedSize(145,32);
    // The global 10px vertical padding leaves only 10px for a 19px font here.
    // BorrowedState restores this local override when leaving vehicle rental.
    m_calculate->setStyleSheet(QStringLiteral(
        "QPushButton#primaryButton{padding:0 22px;}"
        "QPushButton#primaryButton:focus{padding:0 21px;}"));
    m_calculate->setText(QStringLiteral("测 算"));m_clearResult->setText(QStringLiteral("清空结果"));
    m_actionLead->setMinimumWidth(0);m_actionLead->setMaximumWidth(QWIDGETSIZE_MAX);
    m_actionLead->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);m_actionGap->setFixedWidth(80);
    auto actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());actions->setStretch(0,1);
    for(int i=0;i<actions->count();++i)if(actions->itemAt(i)->spacerItem())actions->setStretch(i,1);
    const QList<QPair<QString,QString>> links={
        {QStringLiteral("签订租车合同"),"doc-22fa5d5d8e1b6bb6"},
        {QStringLiteral("月租金1000以下写收据入账"),QString()},
        {QStringLiteral("月租金定多少合适？"),"article-3-25-1"},
        {QStringLiteral("4种私车公用方式的对比"),"original:scgyhz"},
        {QStringLiteral("私车公用时哪些费用能在公司报销"),"original:zcbx"}};
    for(const auto& entry:links) {
        auto link=new QPushButton(entry.first,m_body->widget(1));link->setObjectName("vehicleRentalLink");FooterReading::styleLink(link);
        link->setProperty("resourceId",entry.second);
        link->setStyleSheet(QStringLiteral("QPushButton{border:0;background:transparent;color:#1768B3;font-size:12px;padding:0;text-decoration:underline;font-weight:600;}QPushButton:disabled{color:#526D88;text-decoration:none;}"));
        bool available=false;
        if(entry.second.startsWith("original:")) {
            OriginalHelp::Bind(link,entry.second.mid(9));
            m_resultActionsLayout->addWidget(link);m_footerLinks<<link;
            continue;
        }
        if(entry.second.isEmpty() || entry.second.startsWith("doc-")) {
            BindBusinessDocument(link,entry.second.isEmpty()?"vehicle-receipt":"zcht");
            m_resultActionsLayout->addWidget(link);m_footerLinks<<link;continue;
        }
        if(entry.second.startsWith("article-")) {
            available=HasLibraryArticle(entry.second);
            connect(link,&QPushButton::clicked,this,[this,entry](){OpenLibraryArticle(entry.second);});
        } else if(!entry.second.isEmpty()) {
            for(auto original:m_materialLinks->findChildren<QPushButton*>("smartTaxMaterialLink"))
                if(original->property("resourceId").toString()==entry.second) {
                    available=original->isEnabled();connect(link,&QPushButton::clicked,original,&QPushButton::click);break;
                }
        }
        link->setEnabled(available);link->setToolTip(available?QStringLiteral("打开原版资料"):QStringLiteral("当前资料包缺少对应原文，暂不可打开"));
        m_resultActionsLayout->addWidget(link);m_footerLinks<<link;
    }
}

void SmartTaxWorkspace::BuildSalaryRaisePanel()
{
    // Keep the original field containers in the borrowed form until normal
    // scenario cleanup; the private panel only takes their actual inputs.
    for(int i=0;i<m_form->count();++i)if(QWidget* section=m_form->itemAt(i)->widget())section->hide();
    auto panel=new SalaryRaisePanel(m_inputs,&m_salaryRaiseState,m_actionRowHost,m_result,
        [this](){Invalidate();},m_body->widget(0));
    panel->SetUnit(m_currentUnit);
    panel->SetAllowed([this](){return CurrentScenario().id=="salary-raise" &&
        (!m_authorization || m_authorization->Allows("smart-tax"));});
    m_salaryRaisePanel=panel;m_inputs=panel->Fields();m_fieldLabels=panel->Labels();
    m_fieldCells.clear();m_fieldGrids.clear();m_fieldErrors.clear();
    panel->AdoptFieldsScroll(m_formScroll);
    qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout())->insertWidget(1,panel);
    m_inputTitle->hide();m_description->hide();m_status->hide();m_basis->hide();
    m_resultTitle->hide();m_resultUnitLabel->hide();m_body->widget(1)->hide();
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_calculate->setFixedSize(145,32);m_clearResult->setFixedSize(145,32);
    m_calculate->setText(QStringLiteral("测 算"));m_clearResult->setText(QStringLiteral("清空结果"));
    m_actionLead->setMinimumWidth(0);m_actionLead->setMaximumWidth(QWIDGETSIZE_MAX);
    m_actionLead->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);m_actionGap->setFixedWidth(80);
    auto actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());actions->setStretch(0,1);
    for(int i=0;i<actions->count();++i)if(actions->itemAt(i)->spacerItem())actions->setStretch(i,1);
    m_clearResult->setStyleSheet(QStringLiteral(
        "QPushButton{background:#FFFFFF;color:#1768B3;border:1px solid #9ABFE5;border-radius:5px;min-height:0;padding:0;font-size:14px;}"
        "QPushButton:hover{background:#EFF6FF;}QPushButton:focus{border:2px solid #1768B3;}"
        "QPushButton:disabled{background:#F7FBFF;color:#6C879F;border-color:#D4E2EF;}"));
}

void SmartTaxWorkspace::BuildIndividualCompanyPanel()
{
    for(int i=0;i<m_form->count();++i)if(QWidget* section=m_form->itemAt(i)->widget())section->hide();
    auto panel=new IndividualCompanyPanel(m_inputs,m_individualCompanyState,FieldIcons::edit(),m_body->widget(0));
    m_individualCompanyPanel=panel;m_fieldLabels=panel->Labels();
    m_fieldCells.clear();m_fieldGrids.clear();m_fieldErrors.clear();
    panel->changed=[this](){Invalidate();};panel->revision=[this](){return m_revision;};
    panel->canEdit=[this](){return CurrentScenario().id=="individual-company" && m_detail->isVisible() &&
        (!m_authorization || m_authorization->Allows("smart-tax"));};
    panel->errorReported=[this](const QString& error,const QString& field){ShowError(error,field);};
    panel->Adopt(m_actionRowHost,m_result);
    panel->AddMaterials({{QStringLiteral("个体户和公司的区别"),"original:gthvsgs"},
        {QStringLiteral("个体户成本费用"),"original:gthcb"},
        {QStringLiteral("个体户的4大优势"),QStringLiteral("article-2-7")},
        {QStringLiteral("个体户的4大劣势"),QStringLiteral("article-2-8")},
        {QStringLiteral("个体户给老板发工资"),"original:gthlbfgz"}},
        [this](const QString& id){return HasLibraryArticle(id);},[this](const QString& id){OpenLibraryArticle(id);});
    qobject_cast<QVBoxLayout*>(m_body->widget(0)->layout())->insertWidget(1,panel,1);
    m_formScroll->hide();m_inputTitle->hide();m_description->hide();m_status->hide();m_basis->hide();
    m_resultTitle->hide();m_resultUnitLabel->hide();m_body->widget(1)->hide();m_supportRow->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_unitLabel->hide();m_unit->hide();m_unit->setEnabled(false);
    m_categoryTitle->setText(QStringLiteral("查账征收个体户和小规模公司缴税情况对比（单位：元）"));
    m_categoryTitle->setAlignment(Qt::AlignHCenter);
    m_categoryTitle->setStyleSheet(QStringLiteral("font-size:18px;font-weight:600;color:#164B82;"));
    m_openReport->hide();
    m_result->setToolTip(QStringLiteral("右键可复制完整结果或保存测算单"));
    m_calculate->setText(QStringLiteral("计 算"));m_clearResult->setText(QStringLiteral("清空结果"));
    m_calculate->setStyleSheet(QStringLiteral("QPushButton#primaryButton{padding:0 16px;}"
        "QPushButton#primaryButton:focus{padding:0 15px;}"));
    m_calculate->setMinimumSize(145,32);m_calculate->setMaximumSize(QWIDGETSIZE_MAX,32);
    m_calculate->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);m_clearResult->setFixedSize(145,32);
    m_actionLead->setMinimumWidth(0);m_actionLead->setMaximumWidth(QWIDGETSIZE_MAX);
    m_actionLead->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);m_actionGap->setFixedWidth(100);
    auto actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());actions->setStretch(0,1);
    for(int i=0;i<actions->count();++i)if(actions->itemAt(i)->spacerItem())actions->setStretch(i,1);
    m_clearResult->setStyleSheet(QStringLiteral("QPushButton{background:#FFFFFF;color:#1768B3;border:1px solid #9ABFE5;"
        "border-radius:5px;min-height:0;padding:0;font-size:14px;}QPushButton:hover{background:#EFF6FF;}"));
    }
void SmartTaxWorkspace::BuildPropertyRentalPanel()
{
    // Reuse the existing reversible widget-state recorder; no severance behavior changes.
    auto saved=new SeveranceUi::BorrowedState(m_detail);saved->setObjectName("propertyRentalBorrowedState");
    for(QWidget* widget:{m_detail,static_cast<QWidget*>(m_body),m_body->widget(0),m_body->widget(1),
        static_cast<QWidget*>(m_result),static_cast<QWidget*>(m_formScroll),m_inputForm,
        static_cast<QWidget*>(m_description),static_cast<QWidget*>(m_inputTitle),static_cast<QWidget*>(m_status),
        static_cast<QWidget*>(m_resultTitle),static_cast<QWidget*>(m_resultUnitLabel),m_actionLead,m_actionGap,
        static_cast<QWidget*>(m_copy),static_cast<QWidget*>(m_export),static_cast<QWidget*>(m_openReport),
        static_cast<QWidget*>(m_calculate),static_cast<QWidget*>(m_clearResult)})saved->Save(widget);
    for(QLayout* layout:{m_detail->layout(),m_body->widget(0)->layout(),m_body->widget(1)->layout(),
        static_cast<QLayout*>(m_form),m_formScroll->widget()->layout()})saved->Save(layout);
    if(auto outer=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr)) {
        saved->Save(outer);outer->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);outer->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    }
    m_categoryTitle->hide();m_description->hide();m_inputTitle->hide();m_unitLabel->hide();m_unit->hide();
    m_supportRow->hide();m_sourceHelp->hide();m_materialMenuButton->hide();
    findChild<QPushButton*>("smartTaxBack")->hide();m_resultUnitLabel->hide();m_resultSpacer->hide();
    m_detail->layout()->setContentsMargins(16,12,16,12);m_detail->layout()->setSpacing(4);
    m_form->setSpacing(0);m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    for(QWidget* cell:m_fieldCells)cell->hide();
    auto panel=new PropertyRentalPanel(m_inputs,m_inputForm);m_form->addWidget(panel);panel->show();
    connect(panel->LeaseInput(),&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
    for(int i=0;i<2;++i){m_body->widget(i)->layout()->setContentsMargins(10,4,10,4);m_body->widget(i)->layout()->setSpacing(4);}
    m_actionLead->setFixedWidth(0);m_actionGap->setFixedWidth(100);
    m_calculate->setText(QStringLiteral("计算"));m_calculate->setAccessibleName(m_calculate->text());
    m_calculate->setStyleSheet(QStringLiteral("QPushButton#primaryButton{padding-top:0;padding-bottom:0;}QPushButton#primaryButton:focus{padding-top:0;padding-bottom:0;}"));
    for(QPushButton* button:{m_calculate,m_clearResult})button->setFixedSize(130,32);
    m_resultTitle->setText(QStringLiteral("结果"));
    m_copy->hide();m_export->hide();m_openReport->hide();
    m_result->setMinimumHeight(0);m_result->setMaximumHeight(QWIDGETSIZE_MAX);
    m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);m_result->document()->setDocumentMargin(4);
    const QStringList titles={QStringLiteral("签订租房合同"),QStringLiteral("查看完税证明"),QStringLiteral("一键生成收据入账"),
        QStringLiteral("查看租房流程"),QStringLiteral("租房没有发票怎么办"),QStringLiteral("老板能无偿租房给企业吗"),QStringLiteral("查看《住房租赁条例》")};
    for(int index=0;index<titles.size();++index) {
        auto link=new QPushButton(titles[index],m_body->widget(1));link->setObjectName("propertyRentalFooter_"+QString::number(index));FooterReading::styleLink(link);
        link->setFixedHeight(24);link->setStyleSheet(QStringLiteral("QPushButton{background:transparent;border:0;color:#1768B3;text-decoration:underline;font-weight:600;font-size:12px;padding:0;}QPushButton:disabled{color:#65778A;}"));
        m_resultActionsLayout->insertWidget(m_resultActionsLayout->count()-1,link);m_footerLinks<<link;
        if(index<3){
            const QStringList kinds={"zfht","tax-proof","house-receipt"};
            BindBusinessDocument(link,kinds[index]);
        }else if(index>=3 && index<=5) {
            const QStringList assets={"zflc","zfnofp","lbwczf"};
            OriginalHelp::Bind(link,assets.at(index-3));
        }
        else if(index==6)connect(link,&QPushButton::clicked,this,[](){QDesktopServices::openUrl(QUrl(QStringLiteral("https://www.mohurd.gov.cn/gongkai/fdzdgknr/zgzygwywj/art/2025/art_35d5ab24c1c446689b7589e89b9e5641.html")));});

    }
    // Full result remains accessible through the existing copy/save context menu.
}

void SmartTaxWorkspace::BuildSeverancePanel()
{
    auto saved=new SeveranceUi::BorrowedState(m_detail);
    for(QWidget* widget:{m_detail,static_cast<QWidget*>(m_body),m_body->widget(0),m_body->widget(1),
        static_cast<QWidget*>(m_scenario),
        static_cast<QWidget*>(m_result),static_cast<QWidget*>(m_formScroll),m_inputForm,
        static_cast<QWidget*>(m_description),static_cast<QWidget*>(m_inputTitle),static_cast<QWidget*>(m_status),
        static_cast<QWidget*>(m_resultTitle),static_cast<QWidget*>(m_resultUnitLabel),m_actionLead,m_actionGap,
        static_cast<QWidget*>(m_copy),static_cast<QWidget*>(m_export),static_cast<QWidget*>(m_openReport),
        static_cast<QWidget*>(m_calculate),static_cast<QWidget*>(m_clearResult)})saved->Save(widget);
    for(QLayout* layout:{m_detail->layout(),m_body->widget(0)->layout(),m_body->widget(1)->layout(),
        static_cast<QLayout*>(m_form),m_formScroll->widget()->layout()})saved->Save(layout);
    if(auto outer=qobject_cast<QScrollArea*>(parentWidget()?parentWidget()->parentWidget():nullptr)) {
        saved->Save(outer);outer->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        outer->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    }
    m_detail->setProperty("layoutMode","severance");
    m_scenario->setStyleSheet(m_scenario->styleSheet()+QStringLiteral(
        "QTabBar#smartTaxScenario::tab{padding:0 6px;border:1px solid #C7D9EE;}"
        "QTabBar#smartTaxScenario::tab:selected:focus{padding:0 5px;border:2px solid #4C8DD9;}"));
    m_detail->layout()->setContentsMargins(24,37,24,12);m_detail->layout()->setSpacing(6);
    m_description->hide();m_inputTitle->hide();m_status->hide();m_resultTitle->hide();m_resultUnitLabel->hide();
    for(int index=0;index<2;++index) {
        auto layout=qobject_cast<QVBoxLayout*>(m_body->widget(index)->layout());layout->setContentsMargins(0,0,0,0);layout->setSpacing(4);
        m_body->widget(index)->setStyleSheet(QStringLiteral("QFrame#smartTaxPanel{background:transparent;border:0;}"));
    }
    for(QWidget* cell:m_fieldCells)cell->hide();
    m_form->setSpacing(0);m_form->setAlignment(Qt::Alignment());
    m_inputForm->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    m_formScroll->widget()->layout()->setAlignment(Qt::Alignment());
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto panel=new SeveranceUi::Panel(m_fieldCells,m_inputs,m_fieldLabels,int(m_currentUnit),m_inputForm);
    panel->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    panel->onBasisChanged=[this](){if(CurrentScenario().id=="severance")Invalidate();};
    panel->canOpen=[this](){return !m_authorization || m_authorization->Allows("smart-tax");};
    m_form->addWidget(panel,1);
    for(QPushButton* button:{m_calculate,m_clearResult}) {
        button->setFixedSize(145,36);
        button->setStyleSheet(button->styleSheet()+QStringLiteral("QPushButton{min-height:0;padding:0 16px;font-size:14px;}"));
    }
    m_actionGap->setFixedWidth(180);
    m_copy->hide();m_export->hide();m_openReport->hide();
    m_result->setMinimumHeight(0);m_result->setMaximumHeight(QWIDGETSIZE_MAX);
    const QStringList helpTitles={QStringLiteral("补偿金免个税?"),QStringLiteral("N和N+1指什么?"),
        QStringLiteral("合同到期要给补偿吗?"),QStringLiteral("辞退不给补偿金解除流程"),
        QStringLiteral("不胜任工作解除流程"),QStringLiteral("客观情况变化解除流程")};
    for(int index=0;index<helpTitles.size();++index) {
        const QString title=helpTitles[index];auto link=new QPushButton(title,m_body->widget(1));link->setObjectName("severanceHelp_"+QString::number(index));
        link->setFixedHeight(24);
        static const QStringList media = {"bcjmgs","norn1","ldhtdq","nobc","bsrgz","kgbh"};
        OriginalHelp::Bind(link,media.at(index));
        m_resultActionsLayout->insertWidget(m_resultActionsLayout->count()-1,link);m_footerLinks<<link;
    }
    m_result->setContextMenuPolicy(Qt::PreventContextMenu);
    m_result->setToolTip(QString());
}

void SmartTaxWorkspace::UpdateSeveranceResultGeometry()
{
    if(CurrentScenario().id!="severance" || m_resultHtml.isEmpty())return;
    const QString detail=m_result->property("severanceOriginalDetail").toString();
    if(!detail.isEmpty())SeveranceUi::Fit(m_result,detail,15,true);
}

void SmartTaxWorkspace::BuildBatchPlanningPanel()
{
    m_form->setAlignment(Qt::Alignment());m_inputForm->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    m_formScroll->widget()->layout()->setAlignment(Qt::Alignment());
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_result->hide();m_body->widget(1)->hide();
    QWidget* panel=new QWidget(m_inputForm);panel->setObjectName("smartTaxBatchPanel");
    panel->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    auto layout=new QVBoxLayout(panel);layout->setContentsMargins(0,0,0,0);layout->setSpacing(8);
    auto instruction=Label(QStringLiteral("金额单位：元；全年固定 12 个月，社保、公积金按固定月个人缴纳金额测算。"),"smartTaxBatchInstruction",panel);
    instruction->setAlignment(Qt::AlignCenter);instruction->setWordWrap(true);layout->addWidget(instruction);
    auto fileActions=new QHBoxLayout;fileActions->addStretch();fileActions->setSpacing(28);
    auto download=new QPushButton(QStringLiteral("模板下载"),panel);download->setObjectName("smartTaxTemplate");download->setFixedWidth(130);
    m_recordImport=new QPushButton(QStringLiteral("导入 Excel"),panel);m_recordImport->setObjectName("smartTaxImport");m_recordImport->setFixedWidth(130);
    m_recordImport->setEnabled(!m_importWorker);m_recordImport->setToolTip(QStringLiteral("支持原版 XLS、本页 XLSX 模板及 CSV；仅导入前 5 个输入字段。"));
    fileActions->addWidget(download);fileActions->addWidget(m_recordImport);fileActions->addStretch();layout->addLayout(fileActions);
    auto tableHeading=new QHBoxLayout;tableHeading->setSpacing(10);
    auto add=new QPushButton(QStringLiteral("添加人员"),panel);add->setObjectName("smartTaxAddRecord");add->setFixedWidth(100);tableHeading->addWidget(add);
    auto remove=new QPushButton(QStringLiteral("删除选中行"),panel);remove->setObjectName("smartTaxRemoveRecord");remove->setFixedWidth(110);tableHeading->addWidget(remove);
    auto hint=Label(QStringLiteral("前 5 列填写 · 后 5 列结果只读"),"smartTaxBatchHint",panel);tableHeading->addWidget(hint,1);
    m_batchCount=Label(QString(),"smartTaxBatchCount",panel);m_batchCount->setWordWrap(false);
    tableHeading->addWidget(m_batchCount);layout->addLayout(tableHeading);
    m_records=new BatchPlanningTable(panel);layout->addWidget(m_records,1);
    m_records->setContextMenuPolicy(Qt::CustomContextMenu);
    m_batchSummary=Label(QStringLiteral("尚未测算；请导入模板或添加人员。"),"smartTaxBatchSummary",panel);
    m_batchSummary->setWordWrap(true);layout->addWidget(m_batchSummary);
    connect(m_records,&QTableWidget::cellChanged,this,[this](int row,int col){
        if(col==4){const QSignalBlocker blocker(m_records);m_records->item(row,col)->setToolTip(m_records->item(row,col)->text());}
        Invalidate();static_cast<BatchPlanningTable*>(m_records)->FitColumns();
    });
    connect(add,&QPushButton::clicked,this,&SmartTaxWorkspace::AddRecord);
    const auto removeRow=[this](int row){
        if(row<0 || !m_records)return;
        {const QSignalBlocker blocker(m_records);m_records->removeRow(row);}
        RefreshRecordPage();Invalidate();
    };
    connect(remove,&QPushButton::clicked,this,[this,removeRow](){removeRow(m_records->currentRow());});
    connect(m_records,&QTableWidget::customContextMenuRequested,this,[this,removeRow](const QPoint& position){
        const int row=m_records->rowAt(position.y());if(row<0)return;
        QMenu menu(m_records);QAction* remove=menu.addAction(QStringLiteral("删除此人"));
        if(menu.exec(m_records->viewport()->mapToGlobal(position))==remove)removeRow(row);
    });
    connect(download,&QPushButton::clicked,this,[this](){
        QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存批量工资模板"),
            QStringLiteral("工资个税批量导入模板_元.xlsx"),QStringLiteral("Excel 工作簿 (*.xlsx)"));
        if(path.isEmpty())return;if(!path.endsWith(".xlsx",Qt::CaseInsensitive))path+=".xlsx";
        QString error;const QByteArray bytes=BatchPlanningWorkbook::Template(&error);
        QSaveFile file(path);
        if(bytes.isEmpty() || !file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit())
            ShowError(QStringLiteral("模板保存失败：")+(error.isEmpty()?file.errorString():error));
        else m_status->setText(QStringLiteral("模板已保存；填写前 5 列后导入。"));
    });
    connect(m_recordImport,&QPushButton::clicked,this,[this](){
        const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("导入批量工资输入表（元）"),QString(),
            QStringLiteral("Excel / CSV (*.xlsx *.xls *.csv)"));
        if(!path.isEmpty())StartRecordImport(path);
    });
    m_form->addWidget(panel,1);
    auto actions=qobject_cast<QHBoxLayout*>(m_actionRowHost->layout());
    actions->insertWidget(actions->indexOf(m_clearResult),m_export);
    actions->setSpacing(28);actions->setStretch(0,1);
    for(int i=0;i<actions->count();++i)if(actions->itemAt(i)->spacerItem())actions->setStretch(i,1);
    m_actionLead->setMinimumWidth(0);m_actionLead->setMaximumWidth(QWIDGETSIZE_MAX);
    m_actionLead->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);m_actionGap->hide();
    m_calculate->setText(QStringLiteral("批量测算"));m_calculate->setAccessibleName(m_calculate->text());
    m_export->setText(QStringLiteral("导出 Excel"));m_clearResult->setText(QStringLiteral("清空以上内容"));
    m_clearResult->setStyleSheet(QStringLiteral("QPushButton#smartTaxClearResult:disabled{background:#E1E5EA;color:#7B8590;border:1px solid #D6DCE3;}"));
    for(QPushButton* button:{m_calculate,m_export,m_clearResult})button->setFixedWidth(150);
    RefreshRecordPage();
}

void SmartTaxWorkspace::AddRecord()
{
    if(!m_records || m_records->rowCount()>=SmartTaxEngine::RecordLimit(CurrentScenario().id))return;
    if(CurrentScenario().id=="batch-planning") {
        const bool muted=m_records->signalsBlocked();
        {const QSignalBlocker blocker(m_records);const int row=m_records->rowCount();m_records->insertRow(row);
            for(int col=0;col<10;++col) {
                auto item=new QTableWidgetItem(col>0 && col<4?QStringLiteral("0.00"):QString());
                item->setBackground(QColor("#EDF5FE"));item->setForeground(QColor("#164B82"));
                item->setTextAlignment(col==4?Qt::AlignLeft|Qt::AlignVCenter:Qt::AlignRight|Qt::AlignVCenter);
                if(col>=5)item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                m_records->setItem(row,col,item);
            }
        }
        if(!muted){RefreshRecordPage();Invalidate();}return;
    }
    const int row=m_records->rowCount();m_records->insertRow(row);
    const auto columns=CurrentScenario().recordColumns;
    for(int col=0;col<columns.size();++col){const auto& f=columns[col];
        if(f.kind==SmartTaxField::Choice){QComboBox* combo=new QComboBox(m_records);for(int i=0;i<f.options.size();++i)combo->addItem(f.options[i],f.optionValues[i]);combo->setCurrentIndex(f.optionValues.indexOf(f.defaultValue));m_records->setCellWidget(row,col,combo);connect(combo,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate()));}
        else {
            double value=f.defaultValue;
            if(CurrentScenario().id=="monthly-payroll" && f.id=="month")value=row+1;
            const double scale=f.kind==SmartTaxField::Money && m_currentUnit==SmartTaxRequest::TenThousandYuan?10000:1;
            m_records->setItem(row,col,new QTableWidgetItem(QString::number(value/scale,'f',f.integer?0:m_currentUnit==SmartTaxRequest::Yuan?2:6)));
        }
    }
    m_records->setItem(row,columns.size(),new QTableWidgetItem);
    if(CurrentScenario().id=="people-planning") {
        for(int col=0;col<3;++col)m_records->item(row,col)->setTextAlignment(Qt::AlignRight|Qt::AlignVCenter);
        for(int col=4;col<10;++col) {
            QTableWidgetItem* output=new QTableWidgetItem;
            output->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            output->setBackground(QColor("#EDF5FE"));
            output->setForeground(QColor("#164B82"));
            m_records->setItem(row,col,output);
        }
        QTableWidgetItem* number=new QTableWidgetItem(QString::number(row+1));
        number->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        number->setTextAlignment(Qt::AlignCenter);
        m_records->setItem(row,10,number);
    }
    if(row>=2 && CurrentScenario().id!="people-planning") m_recordPage=row/2;
    RefreshRecordPage();
    Invalidate();
}

void SmartTaxWorkspace::SyncPeopleDeductions()
{
    if(m_peopleSyncSuspended || !m_peopleSync || !m_peopleSync->isChecked() ||
       !m_records || m_records->rowCount()==0 || CurrentScenario().id!="people-planning")return;
    const QSignalBlocker blocker(m_records);
    const char* ids[]={"social","fund","special"};
    for(int col=0;col<3;++col) {
        QLineEdit* input=qobject_cast<QLineEdit*>(m_inputs.value(ids[col]));
        QTableWidgetItem* output=m_records->item(0,col);
        if(!input || !output)continue;
        const QString value=input->text().trimmed();
        output->setText(value.isEmpty()?QStringLiteral("0"):value);
        output->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    }
    m_records->viewport()->update();
}

void SmartTaxWorkspace::RefreshRecordPage()
{
    if(m_records && CurrentScenario().id=="batch-planning") {
        if(m_batchCount)m_batchCount->setText(QStringLiteral("共 %1 人 / 最多 200 人").arg(m_records->rowCount()));
        if(auto add=findChild<QPushButton*>("smartTaxAddRecord"))add->setEnabled(m_records->rowCount()<200);
        if(auto remove=findChild<QPushButton*>("smartTaxRemoveRecord"))remove->setEnabled(m_records->rowCount()>0);
        static_cast<BatchPlanningTable*>(m_records)->FitColumns();return;
    }
    if(!m_records || !m_recordPageLabel) return;
    if(CurrentScenario().id=="people-planning") {
        const QSignalBlocker blocker(m_records);
        for(int row=0;row<m_records->rowCount();++row)
            if(QTableWidgetItem* number=m_records->item(row,10))number->setText(QString::number(row+1));
        if(QLabel* count=m_records->parentWidget()->findChild<QLabel*>("smartTaxPeopleCount"))
            count->setText(QStringLiteral("当前人数：%1 人").arg(m_records->rowCount()));
    }
    const int pageSize=CurrentScenario().id=="people-planning"?5:2;
    const int pages=qMax(1,(m_records->rowCount()+pageSize-1)/pageSize);
    m_recordPage=qBound(0,m_recordPage,pages-1);
    for(int row=0;row<m_records->rowCount();++row)
        m_records->setRowHidden(row,row/pageSize!=m_recordPage);
    m_recordPageLabel->setText(QStringLiteral("%1 / %2 页").arg(m_recordPage+1).arg(pages));
    m_recordPrevious->setEnabled(m_recordPage>0);
    m_recordNext->setEnabled(m_recordPage+1<pages);
    m_recordPrevious->setVisible(pages>1);
    m_recordNext->setVisible(pages>1);
    m_recordPageLabel->setVisible(pages>1);
    m_records->verticalScrollBar()->setValue(0);
}

bool SmartTaxWorkspace::StartRecordImport(const QString& path)
{
    if (m_authorization && !m_authorization->Allows("smart-tax")) return false;
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel)return m_monthlyPanel->StartImport(path);
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel)return m_capitalReductionPanel->StartImport(path);
    if(m_importWorker || !m_records)return false;
    const auto scenario=CurrentScenario();const bool batch=scenario.id=="batch-planning";
    if(!batch)Invalidate();const quint64 revision=m_revision;
    m_importWorker=new SmartTaxRecordImportThread(path,scenario,this);if(m_recordImport)m_recordImport->setEnabled(false);
    m_status->setText(QStringLiteral("正在读取表格…"));
    if(batch)m_calculate->setEnabled(false);
    connect(m_importWorker,&QThread::finished,this,[this,revision,scenario](){
        SmartTaxRecordImportThread* worker=m_importWorker;m_importWorker=nullptr;if(m_recordImport)m_recordImport->setEnabled(true);
        if(CurrentScenario().id=="batch-planning")m_calculate->setEnabled(!m_worker && m_records && m_records->rowCount()>0);
        if(revision!=m_revision || scenario.id!=CurrentScenario().id){worker->deleteLater();return;}
        if(!worker->ok){ShowError(worker->error);worker->deleteLater();return;}
        if(scenario.id=="batch-planning") {
            {const QSignalBlocker blocker(m_records);m_records->setUpdatesEnabled(false);m_records->setRowCount(0);
                for(int row=0;row<worker->records.size();++row) {
                    AddRecord();
                    for(int col=0;col<scenario.recordColumns.size();++col)
                        m_records->item(row,col)->setText(QString::number(worker->records[row].value(scenario.recordColumns[col].id),'f',2));
                    m_records->item(row,4)->setText(worker->names.value(row));
                    m_records->item(row,4)->setToolTip(worker->names.value(row));
                }
                m_records->setUpdatesEnabled(true);
            }
            RefreshRecordPage();Invalidate();m_records->verticalScrollBar()->setValue(0);
            m_status->setText(QStringLiteral("已导入 %1 人；请核对前 5 列后点击“批量测算”。").arg(worker->records.size()));
            worker->deleteLater();return;
        }
        m_records->setRowCount(0);
        for(int row=0;row<worker->records.size();++row){AddRecord();for(int c=0;c<scenario.recordColumns.size();++c){const auto& f=scenario.recordColumns[c];const double value=worker->records[row][f.id];if(QComboBox* combo=qobject_cast<QComboBox*>(m_records->cellWidget(row,c)))combo->setCurrentIndex(combo->findData(value));else m_records->item(row,c)->setText(QString::number(value/(f.kind==SmartTaxField::Money && m_currentUnit==SmartTaxRequest::TenThousandYuan?10000:1),'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));}m_records->item(row,scenario.recordColumns.size())->setText(worker->names.value(row));}
        m_status->setText(QStringLiteral("已导入 %1 行，请核对后开始计算。").arg(worker->records.size()));worker->deleteLater();
    });m_importWorker->start();return true;
}

int SmartTaxWorkspace::EquityRowForSlot(int slot) const
{
    if(!m_shareholders || slot<0 || slot>=10)return -1;
    for(int row=0;row<m_shareholders->rowCount();++row) {
        const QWidget* type=m_shareholders->cellWidget(row,0);
        if(type && type->property("slotIndex").toInt()==slot)return row;
    }
    return -1;
}

void SmartTaxWorkspace::AddShareholder()
{
    if(!m_shareholders) return;
    if(m_shareholders->rowCount()>=10) { m_status->setText(QStringLiteral("原版最多支持 10 位股东。")); return; }
    int slot=0;
    while(slot<10 && EquityRowForSlot(slot)>=0)++slot;
    if(slot>=10)return;
    const int row=m_shareholders->rowCount(); m_shareholders->insertRow(row);
    QComboBox* type=new QComboBox(m_shareholders);
    type->setProperty("slotIndex",slot);
    type->addItems({QStringLiteral("自然人"),QStringLiteral("有限公司"),QStringLiteral("个人独资"),QStringLiteral("合伙企业")});
    type->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon); type->setMinimumContentsLength(3); type->setMinimumWidth(0);
    type->setAccessibleName(QStringLiteral("股东身份"));
    QLineEdit* share=new HintLineEdit(QStringLiteral("必填"),m_shareholders); share->setMaxLength(8);
    share->setMinimumWidth(0); share->setAccessibleName(QStringLiteral("持股比例（%）"));
    QComboBox* role=new QComboBox(m_shareholders); role->addItems({QStringLiteral("LP"),QStringLiteral("GP")});
    role->setToolTip(QStringLiteral("GP：普通合伙人；LP：有限合伙人")); role->setAccessibleName(QStringLiteral("合伙人角色")); role->setMinimumWidth(0);
    m_shareholders->setCellWidget(row,0,type); m_shareholders->setCellWidget(row,1,share); m_shareholders->setCellWidget(row,2,role);
    type->installEventFilter(this);share->installEventFilter(this);role->installEventFilter(this);
    connect(type,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate()));
    connect(role,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate()));
    connect(share,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
    UpdateShareholderRoles(); Invalidate();RefreshEquityBoard();
}

void SmartTaxWorkspace::UpdateShareholderRoles()
{
    if(!m_shareholders) return;
    const bool partnership=qobject_cast<QComboBox*>(m_inputs.value("targetType"))->currentData().toInt()==1;
    m_shareholders->setColumnHidden(2,!partnership);
    if(m_equityRole) m_equityRole->setVisible(partnership);
    RefreshEquityBoard();
}

void SmartTaxWorkspace::RefreshEquityBoard()
{
    if(!m_shareholders || m_equitySlots.isEmpty()) return;
    const int count=m_shareholders->rowCount();
    const int selected=m_shareholders->currentRow();
    for(int index=0;index<m_equitySlots.size();++index) {
        QPushButton* slot=m_equitySlots[index];
        const int row=EquityRowForSlot(index);
        const bool occupied=row>=0 && m_shareholders->cellWidget(row,0) &&
            m_shareholders->cellWidget(row,1);
        QString label=QString::number(index+1);
        if(occupied) {
            const QString type=qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->currentText();
            const QString share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1))->text();
            label+=QStringLiteral("\n\n")+type+QStringLiteral("\n")+
                (share.isEmpty()?QStringLiteral("待填比例"):share+QStringLiteral("%"));
        } else label+=QStringLiteral("\n\n＋\n添加股东");
        slot->setText(label);
        static_cast<EquitySlotButton*>(slot)->SetOwner(occupied?
            qobject_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->currentIndex():0,
            occupied?qobject_cast<QLineEdit*>(m_shareholders->cellWidget(row,1))->text():QString(),
            occupied,occupied && row==selected);
        slot->setProperty("occupied",occupied);
        slot->setProperty("selected",occupied && row==selected);
        slot->setEnabled(true);
        slot->style()->unpolish(slot);slot->style()->polish(slot);
    }
    if(!m_equitySlots.isEmpty())m_equitySlots.first()->parentWidget()->update();
    if(!m_equityType || !m_equityShare || !m_equityRole) return;
    const bool available=selected>=0 && selected<count && m_shareholders->cellWidget(selected,0) &&
        m_shareholders->cellWidget(selected,1) && m_shareholders->cellWidget(selected,2);
    m_equityType->setEnabled(available);m_equityShare->setEnabled(available);m_equityRole->setEnabled(available);
    if(!available) return;
    const QSignalBlocker typeBlock(m_equityType);
    const QSignalBlocker shareBlock(m_equityShare);
    const QSignalBlocker roleBlock(m_equityRole);
    m_equityType->setCurrentIndex(qobject_cast<QComboBox*>(m_shareholders->cellWidget(selected,0))->currentIndex());
    m_equityShare->setText(qobject_cast<QLineEdit*>(m_shareholders->cellWidget(selected,1))->text());
    m_equityRole->setCurrentIndex(qobject_cast<QComboBox*>(m_shareholders->cellWidget(selected,2))->currentIndex());
}

void SmartTaxWorkspace::ChangeUnit(int index)
{
    if(CurrentScenario().id=="company-closure") {
        m_currentUnit=SmartTaxRequest::Yuan;
        const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(SmartTaxRequest::Yuan));
        for(const SmartTaxField& field:CurrentScenario().fields)
            if(field.kind==SmartTaxField::Money)
                if(QLabel* label=m_fieldLabels.value(field.id))label->setText(field.label);
        return;
    }
    if(TaxCost::Owns(CurrentScenario().id)){const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(0);m_currentUnit=SmartTaxRequest::Yuan;return;}
    if(CurrentScenario().id=="affiliation") {
        const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(1);m_currentUnit=SmartTaxRequest::TenThousandYuan;return;
    }
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {
        m_currentUnit=index==1?SmartTaxRequest::TenThousandYuan:SmartTaxRequest::Yuan;
        {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));}
        m_retirementPanel->SetUnit(int(m_currentUnit));return;
    }
    if(CurrentScenario().id=="capital-assessment") {
        const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);return;
    }
    if(CurrentScenario().id=="monthly-payroll" || CurrentScenario().id=="individual-company" || CurrentScenario().id=="vat-sales" || CurrentScenario().id=="vat-credit" || CurrentScenario().id=="invoice-uplift" || CurrentScenario().id=="vehicle-rental" || CurrentScenario().id=="internet-labor") {
        const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);return;
    }
    SmartTaxRequest::Unit unit=index==0 ? SmartTaxRequest::Yuan : SmartTaxRequest::TenThousandYuan;
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel) {
        m_invoiceTaxPanel->SetUnit(SmartTaxRequest::Yuan);m_currentUnit=SmartTaxRequest::Yuan;
        const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(SmartTaxRequest::Yuan));
        return;
    }
    if(unit==m_currentUnit) return;
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel) {
        if(m_individualPanel->UsesWan())m_individualPanel->ChangeUnit(false);
        const QSignalBlocker blocker(m_unit);m_currentUnit=SmartTaxRequest::Yuan;m_unit->setCurrentIndex(0);return;
    }
    if(CurrentScenario().id=="salary" && m_salaryPanel) {
        QString error;
        if(!m_salaryPanel->ChangeUnit(unit==SmartTaxRequest::TenThousandYuan,&error)) {
            const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));
            m_status->setText(error);return;
        }
        m_currentUnit=unit;return;
    }
    if(CurrentScenario().id=="bonus-planning" && m_bonusPanel) {
        if(m_bonusPanel->SetUnit(unit))m_currentUnit=unit;
        else {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));}
        return;
    }
    if(m_records)for(int row=0;row<m_records->rowCount();++row)for(int col=0;col<CurrentScenario().recordColumns.size();++col)if(CurrentScenario().recordColumns[col].kind==SmartTaxField::Money){
        bool valid=false;const double value=m_records->item(row,col)->text().toDouble(&valid);const double cents=value*(m_currentUnit==SmartTaxRequest::Yuan?100:1000000);
        if(!valid || !std::isfinite(cents) || std::abs(cents-std::round(cents))>0.0001){m_unit->blockSignals(true);m_unit->setCurrentIndex(int(m_currentUnit));m_unit->blockSignals(false);ShowError(QStringLiteral("请先修正股东表中的无效金额，再切换单位。"));return;}
    }
    for(const SmartTaxField& f : CurrentScenario().fields) if(f.kind==SmartTaxField::Money) {
        QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(f.id));
        if(edit->text().trimmed().isEmpty()) continue;
        bool ok=false; const double value=edit->text().trimmed().toDouble(&ok);
        const double cents=value*(m_currentUnit==SmartTaxRequest::Yuan ? 100 : 1000000);
        if(!ok || !std::isfinite(cents) || std::abs(cents-std::round(cents))>0.0001) {
            m_unit->blockSignals(true); m_unit->setCurrentIndex(int(m_currentUnit)); m_unit->blockSignals(false);
            ShowError(QStringLiteral("请先为“%1”填写精确到分的有效金额，再切换单位。").arg(f.label),f.id); return;
        }
    }
    const QString alternateMoney=CurrentScenario().id=="vat-sales"?QStringLiteral("sales"):
        CurrentScenario().id=="vat-credit"?QStringLiteral("credit"):QString();
    if(!alternateMoney.isEmpty())if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(alternateMoney))) {
        bool ok=false;const double value=edit->text().trimmed().toDouble(&ok);
        const double cents=value*(m_currentUnit==SmartTaxRequest::Yuan?100:1000000);
        if(!ok || !std::isfinite(cents) || std::abs(cents-std::round(cents))>0.0001) {
            const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(int(m_currentUnit));
            ShowError(QStringLiteral("请先修正另一场景的金额，再切换单位。"),alternateMoney);return;
        }
    }
    if(CurrentScenario().id=="salary-raise" && m_salaryRaisePanel) {
        for(const SmartTaxField& field:CurrentScenario().fields)if(field.kind==SmartTaxField::Money) {
            auto edit=qobject_cast<QLineEdit*>(m_inputs.value(field.id));const QSignalBlocker blocker(edit);
            if(!edit->text().trimmed().isEmpty())edit->setText(QString::number(edit->text().toDouble()*
                (unit==SmartTaxRequest::Yuan?10000:0.0001),'f',unit==SmartTaxRequest::Yuan?2:6));
        }
        m_currentUnit=unit;m_salaryRaisePanel->SetUnit(unit);Invalidate();return;
    }
    m_peopleSyncSuspended=true;
    for(const SmartTaxField& f : CurrentScenario().fields) if(f.kind==SmartTaxField::Money) {
        QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(f.id));
        bool ok=false; double value=edit->text().trimmed().toDouble(&ok);
        if(ok && std::isfinite(value)) edit->setText(QString::number(value*(unit==SmartTaxRequest::Yuan ? 10000 : 0.0001),'f',unit==SmartTaxRequest::Yuan ? 2 : 6));
        QLabel* label=m_fieldLabels.value(f.id);
        if(label && !IsSampleScenario(CurrentScenario().id)) label->setText(f.label+(unit==SmartTaxRequest::Yuan ? QStringLiteral("（元）") : QStringLiteral("（万元）")));
        if(IsSampleScenario(CurrentScenario().id))
            if(QLabel* suffix=m_fieldCells.value(f.id)->findChild<QLabel*>("smartTaxSampleUnit"))
                suffix->setText(unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"));
    }
    if(!alternateMoney.isEmpty())if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(alternateMoney))) {
        const double value=edit->text().trimmed().toDouble();
        edit->setText(QString::number(value*(unit==SmartTaxRequest::Yuan?10000:0.0001),'f',
            unit==SmartTaxRequest::Yuan?2:6));
    }
    if(m_records)for(int row=0;row<m_records->rowCount();++row)for(int col=0;col<CurrentScenario().recordColumns.size();++col)if(CurrentScenario().recordColumns[col].kind==SmartTaxField::Money){QTableWidgetItem* item=m_records->item(row,col);item->setText(QString::number(item->text().toDouble()*(unit==SmartTaxRequest::Yuan?10000:0.0001),'f',unit==SmartTaxRequest::Yuan?2:6));}
    m_currentUnit=unit;
    if(CurrentScenario().id=="multi-source-income" && m_multiSourcePanel)
        m_multiSourcePanel->SetUnit(unit);
    m_peopleSyncSuspended=false; SyncPeopleDeductions();Invalidate();
    if(CurrentScenario().id=="severance")if(auto panel=findChild<QWidget*>("severancePanel"))
        static_cast<SeveranceUi::Panel*>(panel)->SetUnit(int(m_currentUnit));
}

void SmartTaxWorkspace::Invalidate()
{
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel){m_individualPanel->ClearResults();return;}
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel){m_monthlyPanel->ClearResult();return;}
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel){m_capitalReductionPanel->ClearResult();return;}
    if(m_shareholders && m_shareTotal) {
        qint64 total=0;QString error;int generalPartners=0;
        const int count=m_shareholders->rowCount();
        const bool partnership=qobject_cast<QComboBox*>(m_inputs.value("targetType"))->currentData().toInt()==1;
        if(count<1 || count>10)error=QStringLiteral("请填写 1 至 10 位股东。");
        else if(partnership && count<2)error=QStringLiteral("合伙企业请填写至少两位合伙人。");
        for(int i=0;i<m_shareholders->rowCount();++i) {
            bool ok=false; const double share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1))->text().toDouble(&ok);
            if(!ok || !std::isfinite(share) || share<=0 || share>100 || std::abs(share*100-std::round(share*100))>0.000001) {
                if(error.isEmpty())error=QStringLiteral("第 %1 位股东比例须大于 0、不超过 100%，最多两位小数。").arg(i+1);
            } else total+=qRound64(share*100);
            if(qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,2))->currentIndex()==1)++generalPartners;
        }
        const bool valid=error.isEmpty() && total==10000;
        QString summary=error;
        if(error.isEmpty()) {
            summary=QStringLiteral("%1 位股东，持股合计 %2%。").arg(count).arg(total/100.0,0,'f',2);
            if(total<10000)summary+=QStringLiteral("还差 %1%，请核对后调整。").arg((10000-total)/100.0,0,'f',2);
            else if(total>10000)summary+=QStringLiteral("超出 %1%，请核对后调整。").arg((total-10000)/100.0,0,'f',2);
            else summary+=QStringLiteral("仅分析一层直接持股关系。");
            if(partnership) {
                summary+=QStringLiteral(" GP 普通合伙人 %1 位，LP 有限合伙人 %2 位。").arg(generalPartners).arg(count-generalPartners);
                if(generalPartners==0)summary+=QStringLiteral("全部为 LP 时沿用原版公司分析分支，不代表该合伙结构有效。");
            }
        }
        m_shareTotal->setText(summary);
        if(m_ownershipPreview) {
            QStringList labels;
            QList<double> shares;
            for(int slot=0;slot<10;++slot) {
                const int i=EquityRowForSlot(slot);
                if(i<0)continue;
                const QString type=qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,0))->currentText();
                const QString role=partnership ? QStringLiteral(" / ")+
                    qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,2))->currentText() : QString();
                labels<<QStringLiteral("%1号 %2%3 %4%")
                    .arg(slot+1).arg(type,role).arg(qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1))->text());
                shares<<qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1))->text().toDouble();
            }
            static_cast<ShareholderPreview*>(m_ownershipPreview)->SetOwners(labels,shares,valid);
        }
        if(m_ownershipConfirmed) {
            QSignalBlocker block(m_ownershipConfirmed);
            m_ownershipConfirmed->setChecked(false);m_ownershipConfirmed->setEnabled(valid);
        }
        RefreshEquityBoard();
    }
    InvalidateResult();
    QueueAnnualPreview();
}

void SmartTaxWorkspace::InvalidateResult()
{
    if(!m_documentScenario.isEmpty()){
        m_documentResult.clear();m_documentScenario.clear();RefreshBusinessDocuments();
    }
    CancelAnnualPreview();
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel){m_individualPanel->ClearResults();return;}
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel) {
        m_invoiceTaxPanel->ClearResult();return;
    }
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {
        ++m_revision;m_resultHtml.clear();m_export->setEnabled(false);m_copy->setEnabled(false);m_openReport->setEnabled(false);
        m_retirementPanel->ClearResult();return;
    }
    if(CurrentScenario().id=="capital-assessment" && m_capitalPanel) {
        ++m_revision;m_resultHtml.clear();m_result->clear();ClearFieldErrors();
        m_export->setEnabled(false);m_copy->setEnabled(false);m_openReport->setEnabled(false);
        m_clearResult->setEnabled(false);m_capitalPanel->ClearResult();return;
    }
    if(CurrentScenario().id=="individual-company" && m_individualCompanyPanel) {
        static_cast<ResultBrowser*>(m_result)->FinishReveal();ClearFieldErrors();
        ++m_revision;m_resultHtml.clear();m_export->setEnabled(false);m_copy->setEnabled(false);
        m_openReport->setEnabled(false);m_clearResult->setEnabled(false);
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());m_individualCompanyPanel->ClearResult();return;
    }
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel){m_taxCostPanel->Invalidate(0);m_taxCostPanel->Invalidate(1);return;}
    if(CurrentScenario().id=="salary" && m_salaryPanel) {m_salaryPanel->ClearResults();++m_revision;return;}
    if(CurrentScenario().id=="bonus-planning" && m_bonusPanel) {m_bonusPanel->Invalidate();return;}
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel) {m_capitalReductionPanel->ClearResult();return;}
    const bool hadResult=!m_resultHtml.isEmpty();
    if(CurrentScenario().id=="boss-income" || CurrentScenario().id=="intermediary") {
        m_bossElapsed->clear();m_bossTimer.invalidate();
    }
    if(CurrentScenario().id=="salary-raise" && m_salaryRaisePanel) {
        static_cast<ResultBrowser*>(m_result)->FinishReveal();ClearFieldErrors();
        ++m_revision;m_resultHtml.clear();m_export->setEnabled(false);m_copy->setEnabled(false);
        m_openReport->setEnabled(false);m_annualMonthly->hide();m_clearResult->setEnabled(false);
        SetResultAppearance(m_result,false);m_result->clear();
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        m_result->setAccessibleDescription(hadResult?QStringLiteral("参数已变更，请重新测算。"):
            QStringLiteral("尚未测算。"));
        m_salaryRaisePanel->FitResult();return;
    }
    if(CurrentScenario().id=="batch-planning") {
        if(m_records)static_cast<BatchPlanningTable*>(m_records)->ClearResults();
        m_batchResult=SmartTaxResult();++m_revision;m_resultHtml.clear();
        m_export->setEnabled(false);m_copy->setEnabled(false);m_openReport->setEnabled(false);
        m_clearResult->setEnabled(m_records && m_records->rowCount()>0);
        m_calculate->setEnabled(!m_worker && !m_importWorker && m_records && m_records->rowCount()>0);
        if(m_batchSummary)m_batchSummary->setText(hadResult?QStringLiteral("数据已变更，请重新测算。"):
            QStringLiteral("尚未测算；年收入必填，三项月扣除空值按 0。"));
        m_status->setText(m_worker?QStringLiteral("数据已变更，正在完成的旧计算将被忽略。"):
            m_records && m_records->rowCount()>0?QStringLiteral("请核对前 5 列后点击“批量测算”。"):
            QStringLiteral("请下载模板填写并导入，或添加人员。"));
        return;
    }
    if(CurrentScenario().id=="annual-planning") {
        ClearAnnualComputedAmounts();
    }
    if(CurrentScenario().id=="multi-source-income")
        m_result->setProperty("multiSourceOriginalHtml",QVariant());
    if(CurrentScenario().id=="internet-labor") {
        InternetLaborPanel::ClearResults(m_inputForm);
        m_result->setProperty("internetLaborOriginalHtml",QString());
    }
    m_dualResultHtml.clear();
    if(m_dualReport)m_dualReport->setEnabled(false);
    if(CurrentScenario().id=="people-planning" && m_records) {
        const QSignalBlocker blocker(m_records);
        static_cast<PeopleRecordTable*>(m_records)->SetSummary(QStringList());
        for(int row=0;row<m_records->rowCount();++row)
            for(int col=4;col<10;++col) if(QTableWidgetItem* item=m_records->item(row,col))item->setText(QString());
    }
    static_cast<ResultBrowser*>(m_result)->FinishReveal();
    for(QTextBrowser* card:m_resultCardBrowsers) {
        ResultBrowser* browser=static_cast<ResultBrowser*>(card);
        browser->FinishReveal();
        SetResultAppearance(browser,false);
        browser->clear();
        browser->SetNotice(hadResult ? QStringLiteral("参数已变更，请重新计算") :
            QStringLiteral("尚未测算"));
        if(CurrentScenario().id=="intermediary")browser->setProperty("intermediaryOriginalHtml",QVariant());
    }
    ClearFieldErrors();
    m_openReport->setEnabled(false);
    if(CurrentScenario().id=="intermediary")m_intermediaryReportReady=false;
    if(CurrentScenario().id=="intermediary")
        for(QDialog* dialog:findChildren<QDialog*>("intermediaryReportDialog"))dialog->close();
    if(CurrentScenario().id=="equity-structure" ||
        CurrentScenario().id=="income-forms")m_openReport->hide();
    ++m_revision; m_resultHtml.clear(); m_export->setEnabled(false); m_copy->setEnabled(false);
    m_annualMonthly->hide();
    if(CurrentScenario().id=="annual-planning")UpdateAnnualComputedFields();
    if(CurrentScenario().id=="annual-planning" && m_introSpacer) {
        if(m_annualShiftAnimation) {
            m_annualShiftAnimation->stop();m_annualShiftAnimation->deleteLater();m_annualShiftAnimation.clear();
        }
        m_introSpacer->setFixedHeight(79);
    }
    m_clearResult->setEnabled(CurrentScenario().id=="equity-structure" || CurrentScenario().id=="company-closure");
    if(IsSampleScenario(CurrentScenario().id)) {
        if(CurrentScenario().id=="annual-planning") {
            m_annualResultWidth=0;
            m_result->setMinimumHeight(130);
            m_result->setMaximumHeight(130);
            m_body->widget(1)->setMinimumHeight(155);
            m_detail->setMinimumHeight(0);
            setMinimumHeight(0);
        }
        SetResultAppearance(m_result,false);
        m_result->setHtml(QString());
        const QString notice=hadResult ?
            QStringLiteral("参数已变更，之前的计算结果已失效。请重新计算。") :
            QStringLiteral("尚未测算。填写参数后，点击“%1”查看结果。").arg(m_calculate->text());
        static_cast<ResultBrowser*>(m_result)->SetNotice(
            CurrentScenario().id=="annual-planning"?QString():notice);
        if(CurrentScenario().id=="annual-planning")m_result->setAccessibleDescription(notice);
    } else {
        SetResultAppearance(m_result,false);
        m_result->setHtml(QString());
        static_cast<ResultBrowser*>(m_result)->SetNotice(hadResult ?
            QStringLiteral("参数已变更，之前的计算结果已失效。请重新计算。") :
            QStringLiteral("尚未测算。填写参数后，点击“%1”查看结果。").arg(m_calculate->text()));
        if(CurrentScenario().recordColumns.isEmpty() && CurrentScenario().id!="equity-structure" &&
            CurrentScenario().id!="multi-source-income" && CurrentScenario().id!="vat-sales" &&
            CurrentScenario().id!="vat-credit")
            m_result->setMaximumHeight(QWIDGETSIZE_MAX);
    }
    m_status->setText(m_worker ? QStringLiteral("参数已更改，正在完成的旧计算将被忽略。") : QStringLiteral("参数已更新，请开始计算。"));
    if(CurrentScenario().id=="boss-income") {
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        m_result->setAccessibleDescription(hadResult?QStringLiteral("参数已变更，请重新测算"):QStringLiteral("尚未测算"));
        UpdateBossIncomeResultGeometry();
    }
    if(CurrentScenario().id=="internet-labor") {
        m_result->setProperty("internetLaborOriginalHtml",QString());
        m_result->setMinimumHeight(120);m_result->setMaximumHeight(QWIDGETSIZE_MAX);
        UpdateInternetLaborResultGeometry();
    }
    if(IsSampleScenario(CurrentScenario().id) || CurrentScenario().id=="company-closure") UpdateBodyLayout();
}

void SmartTaxWorkspace::ShowError(const QString& message, const QString& field)
{
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {m_retirementPanel->ShowError(message,field);return;}
    if(CurrentScenario().id=="capital-assessment" && m_capitalPanel) {
        m_capitalPanel->SetError(message,field=="capitalValue");return;
    }
    ClearFieldErrors();
    m_status->setText(message);
    if(CurrentScenario().id=="batch-planning" && m_records) {
        const auto match=QRegularExpression(QStringLiteral("第 (\\d+) 行")).match(message);
        if(match.hasMatch()) {
            const int row=match.captured(1).toInt()-1;int col=0;
            const auto fields=CurrentScenario().recordColumns;
            for(int c=0;c<fields.size();++c)if(message.contains(fields[c].label))col=c;
            if(row>=0 && row<m_records->rowCount()) {
                m_records->setCurrentCell(row,col);m_records->scrollToItem(m_records->item(row,col));m_records->setFocus();
            }
        }
        return;
    }
    for(QTextBrowser* card:m_resultCardBrowsers) {
        ResultBrowser* browser=static_cast<ResultBrowser*>(card);
        browser->FinishReveal();
        SetResultAppearance(browser,false);
        browser->clear();
        browser->SetNotice(message,QColor("#B4233F"));
    }
    if(IsSampleScenario(CurrentScenario().id)) {
        SetResultAppearance(m_result,false);
        m_result->setHtml(QString());
        static_cast<ResultBrowser*>(m_result)->SetNotice(message,QColor("#B4233F"));
    } else {
        SetResultAppearance(m_result,false);
        m_result->setHtml(QString());
        static_cast<ResultBrowser*>(m_result)->SetNotice(message,QColor("#B4233F"));
    }
    QWidget* input=m_inputs.value(field,0);
    if(input) {
        if(m_extraFields && m_extraFields->isAncestorOf(input))
            m_extraFields->show();
        if(QLabel* error=m_fieldErrors.value(field)) {
            error->setText(message);
            error->setVisible(CurrentScenario().id!="intermediary" && CurrentScenario().id!="income-forms" && CurrentScenario().id!="severance");
        }
        input->setProperty("inputError",true);
        input->style()->unpolish(input); input->style()->polish(input);
    }
    if(CurrentScenario().id=="severance" && field=="localAverage")
        input=findChild<QComboBox*>("severanceRegion");
    if(input) input->setFocus();
    if(CurrentScenario().id=="boss-income") {m_bossElapsed->clear();UpdateBossIncomeResultGeometry();}
    if(CurrentScenario().id=="internet-labor")UpdateInternetLaborResultGeometry();
    if(IsSampleScenario(CurrentScenario().id) || CurrentScenario().id=="company-closure") UpdateBodyLayout();
}

void SmartTaxWorkspace::OpenHelp(const SmartTaxScenario& scenario,const QString& anchor)
{
    if(m_authorization && !m_authorization->Allows("smart-tax"))return;
    auto& dialog=m_helpDialogs[scenario.id];
    if(!dialog)dialog=new ScenarioHelpDialog(scenario,this);
    dialog->Open(anchor);
}

void SmartTaxWorkspace::CancelAnnualPreview()
{
    ++m_annualPreviewRevision;
    m_annualPreviewPending=false;
    if(m_annualPreviewTimer)m_annualPreviewTimer->stop();
}

void SmartTaxWorkspace::QueueAnnualPreview()
{
    if(CurrentScenario().id=="annual-planning")m_annualPreviewTimer->start(300);
}

void SmartTaxWorkspace::ClearAnnualComputedAmounts()
{
    const auto mode=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    for(const char* id:{"social","fund"}) {
        if(QString::fromLatin1(id)=="fund" && mode && mode->currentData().toInt()==1)continue;
        if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(id))) {
            const QSignalBlocker blocker(edit);edit->clear();
        }
    }
}

bool SmartTaxWorkspace::BuildAnnualPlanningRequest(SmartTaxRequest* request,QString* error,QString* field) const
{
    *request=SmartTaxRequest();request->scenarioId="annual-planning";request->unit=m_currentUnit;
    const auto linked=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    const int mode=linked?linked->currentData().toInt():0;
    *field="linked";
    if(mode==0 || m_socialRules.regionId.isEmpty()) {
        *error=QStringLiteral("请选择一种社保缴费模式，并在社保配置窗口点“确定”。");return false;
    }
    *field="social";
    if(!SocialContribution::IsCurrent(m_socialRules,error))return false;
    request->requireSocialConfirmation=true;
    request->hasSocialRules=true;request->socialRules=m_socialRules;
    if(m_deductions.confirmed) {
        *field="special";
        if(!DeductionItems::IsCurrent(m_deductions,error))return false;
        request->deductions=m_deductions;
    }
    for(const SmartTaxField& f:CurrentScenario().fields) {
        *field=f.id;
        // Computed deductions are outputs, never inputs to a subsequent preview.
        if(f.id=="social" || (f.id=="fund" && mode==2)) {request->values.insert(f.id,0);continue;}
        QWidget* widget=m_inputs.value(f.id);
        if(auto combo=qobject_cast<QComboBox*>(widget))request->values.insert(f.id,combo->currentData().toDouble());
        else if(auto edit=qobject_cast<QLineEdit*>(widget)) {
            const QString text=edit->text().trimmed();
            if(text.isEmpty() && (f.id=="special" || f.id=="fund")) {request->values.insert(f.id,0);continue;}
            bool ok=false;const double value=text.toDouble(&ok);
            if(text.isEmpty() || !ok || !std::isfinite(value)) {
                *error=QStringLiteral("请为“%1”填写有效数字。").arg(f.label);return false;
            }
            request->values.insert(f.id,value);
        } else { *error=QStringLiteral("年薪输入不完整，请重新打开本页。");return false; }
    }
    error->clear();field->clear();return true;
}

void SmartTaxWorkspace::ApplyAnnualComputedAmounts(const SmartTaxResult& result)
{
    const auto mode=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    for(const SmartTaxRow& row:result.rows) {
        const QString field=row.id=="adjustedSocial"?QStringLiteral("social"):
            row.id=="adjustedFund" && mode && mode->currentData().toInt()==2?QStringLiteral("fund"):QString();
        if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(field))) {
            const QSignalBlocker blocker(edit);
            edit->setText(QString::number(row.value/(m_currentUnit==SmartTaxRequest::Yuan?1:10000),
                'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
        }
    }
    UpdateAnnualComputedFields();
}

void SmartTaxWorkspace::StartAnnualPreview()
{
    m_annualPreviewTimer->stop();
    if(CurrentScenario().id!="annual-planning" || !m_detail->isVisible() || !m_resultHtml.isEmpty())return;
    if(m_authorization && !m_authorization->Allows("smart-tax")) {
        ClearAnnualComputedAmounts();return;
    }
    if(m_annualPreviewWorker || m_worker) {m_annualPreviewPending=true;return;}
    SmartTaxRequest request;QString error,field;
    if(!BuildAnnualPlanningRequest(&request,&error,&field)) {
        ClearAnnualComputedAmounts();m_status->setText(error);return;
    }
    const quint64 revision=m_annualPreviewRevision;
    WorkAuthorization* const authorization=m_authorization;
    const quint64 authorizationRevision=authorization?authorization->Revision():0;
    auto worker=new SmartTaxCalculationThread(request,this);
    m_annualPreviewWorker=worker;
    m_annualPreviewPending=false;
    connect(worker,&QThread::finished,this,[this,worker,revision,authorization,authorizationRevision,request](){
        const SmartTaxResult result=worker->result;
        m_annualPreviewWorker=nullptr;worker->deleteLater();
        const bool current=revision==m_annualPreviewRevision && CurrentScenario().id=="annual-planning" &&
            m_detail->isVisible() && !m_worker && m_resultHtml.isEmpty() && m_currentUnit==request.unit &&
            m_authorization==authorization && (!m_authorization ||
                (m_authorization->Revision()==authorizationRevision && m_authorization->Allows("smart-tax")));
        if(current) {
            SmartTaxRequest checked;QString error,field;
            if(!BuildAnnualPlanningRequest(&checked,&error,&field) || !result.ok) {
                ClearAnnualComputedAmounts();m_status->setText(error.isEmpty()?result.error:error);
            } else {
                ApplyAnnualComputedAmounts(result);
                m_status->setText(QStringLiteral("已按规划月工资更新个人缴费，点击“测算”查看完整方案。"));
            }
        }
        // A newer valid input can arrive while the bounded old job is finishing.
        // Coalesce it; never terminate a calculation thread or touch formal state.
        if(m_annualPreviewPending && !m_annualPreviewTimer->isActive()) {
            m_annualPreviewPending=false;m_annualPreviewTimer->start(0);
        }
    });
    worker->start();
}

void SmartTaxWorkspace::UpdateAnnualComputedFields()
{
    if(CurrentScenario().id!="annual-planning")return;
    const auto mode=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    const int linked=mode?mode->currentData().toInt():0;
    QLineEdit* social=qobject_cast<QLineEdit*>(m_inputs.value("social"));
    QLineEdit* fund=qobject_cast<QLineEdit*>(m_inputs.value("fund"));
    QLineEdit* special=qobject_cast<QLineEdit*>(m_inputs.value("special"));
    if(social) {
        const bool configured=linked>0 && !m_socialRules.regionId.isEmpty();
        ComputedFieldStyle::Apply(social,!configured?ComputedFieldStyle::Missing:
            m_resultHtml.isEmpty()?ComputedFieldStyle::Ready:ComputedFieldStyle::Calculated);
        social->setPlaceholderText(QString());
        social->setAccessibleDescription(configured?QStringLiteral("根据年收入和地区规则测算，只读"):
            QStringLiteral("必选：请选择模式并确认社保配置"));
    }
    if(fund) {
        if(linked==1) {
            ComputedFieldStyle::Manual(fund);
            fund->setPlaceholderText(QString());
            fund->setAccessibleDescription(QStringLiteral("仅社保联动模式：选填，留空按 0"));
        } else {
            const bool configured=linked==2 && !m_socialRules.regionId.isEmpty();
            ComputedFieldStyle::Apply(fund,!configured?ComputedFieldStyle::Missing:
                m_resultHtml.isEmpty()?ComputedFieldStyle::Ready:ComputedFieldStyle::Calculated);
            fund->setPlaceholderText(QString());
            fund->setAccessibleDescription(configured?QStringLiteral("根据方案月工资和地区规则测算，只读"):
                QStringLiteral("选择双联动模式后由程序计算"));
        }
    }
    if(special) {
        if(m_deductions.confirmed)ComputedFieldStyle::Apply(special,ComputedFieldStyle::Ready,false);
        else ComputedFieldStyle::Manual(special);
    }
}

void SmartTaxWorkspace::SelectAnnualSocialMode(int requestedMode)
{
    if(CurrentScenario().id!="annual-planning")return;
    auto combo=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    if(!combo)return;
    if(requestedMode>0) {ConfigureSocialContribution(requestedMode);return;}
    combo->setCurrentIndex(combo->findData(0));
    UpdateAnnualComputedFields();
}

bool SmartTaxWorkspace::ConfigureSocialContribution(int requestedMode)
{
    if(CurrentScenario().id!="annual-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return false;
    auto mode=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    const int previousMode=mode?mode->currentData().toInt():0;
    const auto revision=m_authorization?m_authorization->Revision():0;
    SocialContributionDialog dialog(m_socialRules,this);
    if(dialog.exec()!=QDialog::Accepted || (m_authorization &&
       (!m_authorization->Allows("smart-tax") || m_authorization->Revision()!=revision))) {
        if(QWidget* cell=m_fieldCells.value("linked")) {
            auto social=cell->findChild<QCheckBox*>("sampleLinkedSocial");
            auto both=cell->findChild<QCheckBox*>("sampleLinkedBoth");
            if(social && both) {
                const QSignalBlocker blockSocial(social),blockBoth(both);
                social->setChecked(previousMode==1);both->setChecked(previousMode==2);
            }
        }
        return false;
    }
    m_socialRules=dialog.Selection();
    if(mode && requestedMode!=previousMode) {
        if(requestedMode==1)if(QLineEdit* fund=qobject_cast<QLineEdit*>(m_inputs.value("fund"))) {
            const QSignalBlocker blocker(fund);fund->clear();
        }
        mode->setCurrentIndex(mode->findData(requestedMode));
    }
    auto setValue=[this](const QString& id,double yuan,bool money){
        if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(id))) {
            const QSignalBlocker blocker(edit);
            edit->setText(QString::number(money && m_currentUnit==SmartTaxRequest::TenThousandYuan?
                yuan/10000.0:yuan,'f',money?(m_currentUnit==SmartTaxRequest::Yuan?2:6):2));
        }
    };
    setValue("socialMin",(m_socialRules.useActualBases?m_socialRules.actualSocialBase:m_socialRules.socialMin),true);setValue("socialMax",(m_socialRules.useActualBases?m_socialRules.actualSocialBase:m_socialRules.socialMax),true);
    setValue("pensionRate",m_socialRules.rates[0].employee,false);
    setValue("medicalRate",m_socialRules.rates[1].employee,false);
    setValue("unemploymentRate",m_socialRules.rates[2].employee,false);
    setValue("fundMin",(m_socialRules.useActualBases?m_socialRules.actualHousingBase:m_socialRules.housingMin),true);setValue("fundMax",(m_socialRules.useActualBases?m_socialRules.actualHousingBase:m_socialRules.housingMax),true);
    setValue("fundRate",m_socialRules.rates[5].employee,false);
    setValue("extraFundRate",m_socialRules.rates[6].employee,false);
    Invalidate();
    UpdateAnnualComputedFields();
    m_status->setText(QStringLiteral("已确认 %1 参数 v%2；输入年收入后自动更新个人缴费，点击“测算”查看完整方案。")
        .arg(m_socialRules.regionName).arg(m_socialRules.version));
    return true;
}

void SmartTaxWorkspace::OpenSocialContribution()
{
    if(CurrentScenario().id=="people-planning") {OpenPeopleSocialContribution();return;}
    const auto mode=qobject_cast<QComboBox*>(m_inputs.value("linked"));
    ConfigureSocialContribution(mode?mode->currentData().toInt():0);
}

void SmartTaxWorkspace::OpenDeductionItems()
{
    if(CurrentScenario().id=="people-planning") {OpenPeopleDeductionItems();return;}
    if(CurrentScenario().id!="annual-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    DeductionItemsDialog dialog(m_deductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    m_deductions=dialog.Selection();
    if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value("special"))) {
        const QSignalBlocker blocker(edit);
        const double yuan=m_deductions.result.monthlySpecialCents/100.0;
        edit->setText(QString::number(m_currentUnit==SmartTaxRequest::Yuan?yuan:yuan/10000.0,
            'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
    }
    Invalidate();
    m_status->setText(QStringLiteral("已确认扣除项 v%1：专项附加 %2 元/月；面板月均 %3 元。逐月项目暂按发薪月数适用，年度项目仅计一次，资格须复核。")
        .arg(m_deductions.rules.version)
        .arg(m_deductions.result.monthlySpecialCents/100.0,0,'f',2)
        .arg(m_deductions.result.previewMonthlyCents/100.0,0,'f',2));
}

void SmartTaxWorkspace::OpenPeopleSocialContribution()
{
    if(CurrentScenario().id!="people-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const quint64 revision=m_revision;
    SocialContributionDialog dialog(m_peopleSocialRules,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(revision!=m_revision || CurrentScenario().id!="people-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const SocialContributionRules selection=dialog.Selection();
    QString error;
    if(!SocialContribution::IsCurrent(selection,&error)) {ShowError(error,"social");return;}
    const SocialContributionResult fixed=SocialContribution::Calculate(selection,0);
    m_peopleSocialRules=selection;
    const QPair<const char*,qint64> amounts[]={{"social",fixed.employeeSocial},{"fund",fixed.employeeHousing}};
    for(const auto& amount:amounts)if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(amount.first))) {
        const QSignalBlocker blocker(edit);
        edit->setText(QString::number(amount.second/100.0/(m_currentUnit==SmartTaxRequest::Yuan?1:10000),
            'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
        edit->setAccessibleDescription(QStringLiteral("按弹窗最低基数回填的个人月缴费；本页按固定金额测算，可手工修改"));
    }
    SyncPeopleDeductions();Invalidate();
    m_status->setText(QStringLiteral("已按 %1 最低基数回填个人月社保、公积金；多人规划沿用每月固定金额。")
        .arg(selection.regionName));
}

void SmartTaxWorkspace::OpenPeopleDeductionItems()
{
    if(CurrentScenario().id!="people-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const quint64 revision=m_revision;
    DeductionItemsDialog dialog(m_peopleDeductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(revision!=m_revision || CurrentScenario().id!="people-planning" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const DeductionSnapshot selection=dialog.Selection();
    QString error;
    if(!DeductionItems::IsCurrent(selection,&error)) {ShowError(error,"special");return;}
    m_peopleDeductions=selection;
    if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value("special"))) {
        const QSignalBlocker blocker(edit);
        edit->setText(QString::number(selection.result.monthlySpecialCents/100.0/
            (m_currentUnit==SmartTaxRequest::Yuan?1:10000),'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
        edit->setAccessibleDescription(QStringLiteral("本页只使用每月专项附加扣除；其他扣除和年度扣除未纳入多人规划"));
    }
    SyncPeopleDeductions();Invalidate();
    m_status->setText(QStringLiteral("已回填每月专项附加扣除 %1 元；其他扣除和年度扣除不纳入本页计算。")
        .arg(selection.result.monthlySpecialCents/100.0,0,'f',2));
}

void SmartTaxWorkspace::OpenIncomeFormsSocialContribution()
{
    if(CurrentScenario().id!="income-forms" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    SocialContributionDialog dialog(m_incomeFormsSocialRules,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    m_incomeFormsSocialRules=dialog.Selection();
    const auto amounts=SocialContribution::Calculate(m_incomeFormsSocialRules,0);
    for(const auto& value:QList<QPair<QString,qint64>>{{"social",amounts.employeeSocial},{"fund",amounts.employeeHousing}})
        if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(value.first))) {
            const QSignalBlocker blocker(edit);
            edit->setText(QString::number(value.second/100.0/(m_currentUnit==SmartTaxRequest::Yuan?1:10000),
                'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
        }
    Invalidate();
    m_status->setText(QStringLiteral("已确认 %1 社保公积金；本页按回填的固定月金额比较四种收入方式。")
        .arg(m_incomeFormsSocialRules.regionName));
}

void SmartTaxWorkspace::OpenIncomeFormsDeductionItems()
{
    if(CurrentScenario().id!="income-forms" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    DeductionItemsDialog dialog(m_incomeFormsDeductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    m_incomeFormsDeductions=dialog.Selection();
    if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value("special"))) {
        const QSignalBlocker blocker(edit);
        edit->setText(QString::number(m_incomeFormsDeductions.result.monthlySpecialCents/100.0/
            (m_currentUnit==SmartTaxRequest::Yuan?1:10000),'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
    }
    Invalidate();
    m_status->setText(QStringLiteral("已回填月度专项附加扣除 %1 元；按本页原模型计算。")
        .arg(m_incomeFormsDeductions.result.monthlySpecialCents/100.0,0,'f',2));
}

void SmartTaxWorkspace::OpenIntermediarySocialContribution()
{
    if(CurrentScenario().id!="intermediary" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const quint64 revision=m_revision;
    SocialContributionDialog dialog(m_intermediarySocialRules,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(revision!=m_revision || CurrentScenario().id!="intermediary" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const SocialContributionRules selection=dialog.Selection();
    QString error;
    if(!SocialContribution::IsCurrent(selection,&error)) {ShowError(error,"social");return;}
    const auto amounts=SocialContribution::Calculate(selection,0);
    m_intermediarySocialRules=selection;
    for(const auto& value:QList<QPair<QString,qint64>>{{"social",amounts.employeeSocial},{"fund",amounts.employeeHousing}})
        if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(value.first))) {
            const QSignalBlocker blocker(edit);
            edit->setText(QString::number(value.second/100.0/(m_currentUnit==SmartTaxRequest::Yuan?1:10000),
                'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
        }
    Invalidate();
    m_status->setText(QStringLiteral("已按 %1 最低基数回填个人月社保、公积金，可手工修改。")
        .arg(selection.regionName));
}

void SmartTaxWorkspace::OpenIntermediaryDeductionItems()
{
    if(CurrentScenario().id!="intermediary" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    DeductionItemsDialog dialog(m_intermediaryDeductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(CurrentScenario().id!="intermediary" || (m_authorization && !m_authorization->Allows("smart-tax")))return;
    m_intermediaryDeductions=dialog.Selection();
    if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value("special"))) {
        const QSignalBlocker blocker(edit);
        edit->setText(QString::number(m_intermediaryDeductions.result.monthlySpecialCents/100.0/
            (m_currentUnit==SmartTaxRequest::Yuan?1:10000),'f',m_currentUnit==SmartTaxRequest::Yuan?2:6));
    }
    Invalidate();
}

void SmartTaxWorkspace::UpdateIntermediaryResultGeometry()
{
    if(CurrentScenario().id!="intermediary" || m_resultHtml.isEmpty())return;
    for(QTextBrowser* browser:m_resultCardBrowsers) {
        const QString source=browser->property("intermediaryOriginalHtml").toString();
        if(source.isEmpty())continue;
        IntermediaryUi::FitResult(browser,BlueSamplePreview(source));
        static_cast<ResultBrowser*>(browser)->FinishReveal();
    }
    }
void SmartTaxWorkspace::OpenInternetLaborSocialContribution()
{
    if(CurrentScenario().id!="internet-labor" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const quint64 revision=m_revision;
    SocialContributionDialog dialog(m_internetLaborSocialRules,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(revision!=m_revision || CurrentScenario().id!="internet-labor" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const SocialContributionRules selection=dialog.Selection();
    QString error;
    if(!SocialContribution::IsCurrent(selection,&error)){ShowError(error,"social");return;}
    m_internetLaborSocialRules=selection;
    const SocialContributionResult amounts=SocialContribution::Calculate(selection,0);
    for(const auto& value:QList<QPair<QString,qint64>>{{QStringLiteral("social"),amounts.employeeSocial},
            {QStringLiteral("fund"),amounts.employeeHousing}}) {
        if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(value.first))) {
            const QSignalBlocker blocker(edit);edit->setText(QString::number(value.second/100.0,'f',2));
        }
    }
    Invalidate();
    m_status->setText(QStringLiteral("已确认 %1 社保与公积金；本页使用每月个人承担金额。")
        .arg(selection.regionName));
}

void SmartTaxWorkspace::OpenInternetLaborDeductionItems()
{
    if(CurrentScenario().id!="internet-labor" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const quint64 revision=m_revision;
    DeductionItemsDialog dialog(m_internetLaborDeductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    if(revision!=m_revision || CurrentScenario().id!="internet-labor" ||
       (m_authorization && !m_authorization->Allows("smart-tax")))return;
    const DeductionSnapshot selection=dialog.Selection();
    QString error;
    if(!DeductionItems::IsCurrent(selection,&error)){ShowError(error,"special");return;}
    m_internetLaborDeductions=selection;
    if(QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value("special"))) {
        const QSignalBlocker blocker(edit);
        edit->setText(QString::number(selection.result.monthlySpecialCents/100.0,'f',2));
    }
    Invalidate();
    m_status->setText(QStringLiteral("已确认每月专项附加扣除 %1 元。")
        .arg(selection.result.monthlySpecialCents/100.0,0,'f',2));
}

void SmartTaxWorkspace::UpdateIncomeFormsResultGeometry()
{
    if(CurrentScenario().id!="income-forms" || m_resultHtml.isEmpty())return;
    for(QTextBrowser* browser:m_resultCardBrowsers) {
        const QString source=browser->property("incomeFormsOriginalHtml").toString();
        if(source.isEmpty())continue;
        browser->document()->setDocumentMargin(6);
        browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        for(int size=15;size>=11;--size) {
            browser->setHtml(IncomeFormsPreview(source,size));
            browser->document()->setTextWidth(browser->viewport()->width());
            browser->setProperty("incomeFormsFontSize",size);
            if(browser->document()->size().height()<=browser->viewport()->height())break;
        }
        browser->verticalScrollBar()->setValue(0);browser->horizontalScrollBar()->setValue(0);
        static_cast<ResultBrowser*>(browser)->FinishReveal();
    }
}

void SmartTaxWorkspace::UpdateInternetLaborResultGeometry()
{
    if(CurrentScenario().id!="internet-labor" || !m_body || !m_inputForm || !m_result)return;
    m_body->setOrientation(Qt::Vertical);m_body->setHandleWidth(0);
    m_body->widget(1)->hide();m_inputTitle->hide();m_actionRowHost->hide();
    m_body->widget(0)->layout()->setContentsMargins(8,4,8,4);
    m_form->invalidate();m_form->activate();
    // Let the visible input viewport own both scrollbars. A hidden form's
    // initial size hint can be -1, so freezing that height clipped even a
    // maximized window until its next resize.
    m_formScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_formScroll->setMinimumHeight(72);
    m_formScroll->setMaximumHeight(QWIDGETSIZE_MAX);
    m_body->setMinimumHeight(m_body->widget(0)->minimumSizeHint().height());
    m_body->setMaximumHeight(QWIDGETSIZE_MAX);
    for(const char* name:{"internetLaborMonthlyResult","internetLaborAnnualResult"})
        if(auto browser=m_inputForm->findChild<QTextBrowser*>(QLatin1String(name))) {
            const QString html=browser->property("internetLaborOriginalHtml").toString();
            if(!html.isEmpty())InternetLaborPanel::SetCompleteResultSize(browser,html,browser->viewport()->width(),14);
        }
    m_detail->setMinimumHeight(0);setMinimumHeight(0);
}

void SmartTaxWorkspace::Calculate()
{
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel) {
        int mode=0;while(mode<3 && IndividualTaxPanel::Id(mode)!=CurrentScenario().id)++mode;
        m_individualPanel->Calculate(mode);return;
    }
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel) {
        m_invoiceTaxPanel->Calculate();return;
    }
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel){m_taxCostPanel->Calculate(CurrentScenario().id=="income-cost"?1:0);return;}
    if(CurrentScenario().id=="salary" && m_salaryPanel){m_salaryPanel->CalculateWage();return;}
    if(CurrentScenario().id=="bonus-planning" && m_bonusPanel) {m_bonusPanel->Calculate();return;}
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel){m_monthlyPanel->Calculate();return;}
    if(CurrentScenario().id=="procurement" && m_procurementPanel){m_procurementPanel->Calculate();return;}
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel){m_capitalReductionPanel->Calculate();return;}
    if(CurrentScenario().id=="batch-planning" && m_importWorker)return;
    if (m_authorization && !m_authorization->Allows("smart-tax")) {
        if(CurrentScenario().id=="capital-assessment")InvalidateResult();
        if(CurrentScenario().id=="multi-source-income")InvalidateResult();
        if(RetirementUi::IsScenario(CurrentScenario().id))InvalidateResult();
        if(CurrentScenario().id=="income-forms")InvalidateResult();
        if(CurrentScenario().id=="intermediary")InvalidateResult();
        ShowError(QStringLiteral("智能算税当前无有效权限，请在“我的”中重新连接。")); return;
    }
    if(m_worker) return;
    InvalidateResult();
    SmartTaxRequest request; request.scenarioId=CurrentScenario().id; request.unit=m_currentUnit;
    if(request.scenarioId=="intermediary") {
        QString error;
        if(!m_intermediarySocialRules.regionId.isEmpty() && !SocialContribution::IsCurrent(m_intermediarySocialRules,&error)) {
            ShowError(error,"social");return;
        }
        if(m_intermediaryDeductions.confirmed && !DeductionItems::IsCurrent(m_intermediaryDeductions,&error)) {
            ShowError(error,"special");return;
        }
    }
    const bool retirement=RetirementUi::IsScenario(request.scenarioId) && m_retirementPanel;
    if(retirement) {
        QString error,field;
        if(!m_retirementPanel->Request(&request,&error,&field)){ShowError(error,field);return;}
    }
    if(request.scenarioId=="individual-company" && m_individualCompanyPanel) {
        QString error,field;
        if(!m_individualCompanyPanel->VerifySelections(&error,&field)){ShowError(error,field);return;}
    }
    if(request.scenarioId=="salary-raise" && m_salaryRaisePanel) {
        QString error,field;
        if(!m_salaryRaisePanel->VerifySelections(&error,&field)){ShowError(error,field);return;}
    }
    if(request.scenarioId=="multi-source-income" && m_multiSourcePanel) {
        QString field,error;if(!m_multiSourcePanel->Validate(&field,&error)) {ShowError(error,field);return;}
    }
    if(request.scenarioId=="income-forms") {
        QString error;
        if(!m_incomeFormsSocialRules.regionId.isEmpty() && !SocialContribution::IsCurrent(m_incomeFormsSocialRules,&error)) {
            ShowError(error,"social");return;
        }
        if(m_incomeFormsDeductions.confirmed && !DeductionItems::IsCurrent(m_incomeFormsDeductions,&error)) {
            ShowError(error,"special");return;
        }
    }
    if(request.scenarioId=="internet-labor" && !property("internetLaborMonthlyOnly").toBool()) {
        QString error;
        if(m_internetLaborSocialRules.regionId.isEmpty() ||
           !SocialContribution::IsCurrent(m_internetLaborSocialRules,&error)) {
            ShowError(error.isEmpty()?QStringLiteral("请先通过社保公积金弹窗确认本页扣除条件。"):error,"social");return;
        }
        if(!m_internetLaborDeductions.confirmed ||
           !DeductionItems::IsCurrent(m_internetLaborDeductions,&error)) {
            ShowError(error.isEmpty()?QStringLiteral("请先通过专项附加扣除弹窗确认本页扣除条件。"):error,"special");return;
        }
    }
    if(request.scenarioId=="annual-planning") {
        QString error,field;
        if(!BuildAnnualPlanningRequest(&request,&error,&field)){ShowError(error,field);return;}
    }
    for(const SmartTaxField& f : CurrentScenario().fields) {
        if(retirement || request.scenarioId=="annual-planning")break; // Already supplied by the scenario-specific input boundary.
        QWidget* input=m_inputs.value(f.id);
        if(request.scenarioId=="internet-labor" && f.id=="salaryAnnual") {
            const QComboBox* employed=qobject_cast<QComboBox*>(m_inputs.value("employed"));
            if(employed && employed->currentData().toInt()==0) {
                request.values.insert(f.id,0);continue;
            }
        }
        if(request.scenarioId=="severance" && f.id=="lastSalary" &&
           qobject_cast<QComboBox*>(m_inputs.value("departure"))->currentData().toInt()!=5) {
            request.values.insert(f.id,0);continue;
        }
        if(QComboBox* combo=qobject_cast<QComboBox*>(input)) request.values.insert(f.id,combo->currentData().toDouble());
        else if(QDateEdit* date=qobject_cast<QDateEdit*>(input)) {
            const QDate value=date->date();
            request.values.insert(f.id,value.year()*10000+value.month()*100+value.day());
        }
        else {
            QLineEdit* edit=qobject_cast<QLineEdit*>(input); bool ok=false;
            const QString text=edit->text().trimmed(); const double value=text.toDouble(&ok);
            if(request.scenarioId=="property-rental" && f.id=="rent" &&
               (text.isEmpty() || (ok && value==0))) {
                ShowError(QStringLiteral("请输入月租金"),f.id);return;
            }
            if(text.isEmpty() || !ok || !std::isfinite(value)) { ShowError(QStringLiteral("请为“%1”填写有效数字。").arg(f.label),f.id); return; }
            request.values.insert(f.id,value);
        }
    }
    if(m_shareholders) for(int slot=0;slot<10;++slot) {
        const int i=EquityRowForSlot(slot);
        if(i<0)continue;
        SmartTaxRequest::Shareholder owner; bool ok=false;
        owner.type=qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,0))->currentIndex();
        QLineEdit* share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1)); owner.share=share->text().toDouble(&ok);
        if(!ok || !std::isfinite(owner.share)) { ShowError(QStringLiteral("请为第 %1 号股东填写有效持股比例。").arg(slot+1)); share->setFocus(); return; }
        owner.generalPartner=request.values.value("targetType")==1 && qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,2))->currentIndex()==1;
        owner.slotIndex=slot;
        request.shareholders<<owner;
    }
    if(CurrentScenario().id=="equity-structure" && m_ownershipConfirmed && m_ownershipConfirmed->isEnabled()) {
        const QSignalBlocker blocker(m_ownershipConfirmed);
        m_ownershipConfirmed->setChecked(true); // The visible "开始评估" action confirms the current slots.
    }
    if(m_ownershipConfirmed && (!m_ownershipConfirmed->isEnabled() || !m_ownershipConfirmed->isChecked())) {
        ShowError(QStringLiteral("请先修正并核对股东信息，勾选本次确认后生成报告。"));
        m_ownershipConfirmed->setFocus();return;
    }
    if(m_records) {
        const auto columns=CurrentScenario().recordColumns;
        for(int row=0;row<m_records->rowCount();++row){QMap<QString,double> record;
            for(int col=0;col<columns.size();++col){
                if(QComboBox* combo=qobject_cast<QComboBox*>(m_records->cellWidget(row,col)))record[columns[col].id]=combo->currentData().toDouble();
                else {bool valid=false;const QString text=m_records->item(row,col)->text().trimmed();
                    double value=text.toDouble(&valid);
                    if(request.scenarioId=="batch-planning" && col>0 && text.isEmpty()){value=0;valid=true;}
                    if(!valid || !std::isfinite(value)){ShowError(QStringLiteral("第 %1 行“%2”请填写有效金额。").arg(row+1).arg(columns[col].label));return;}record[columns[col].id]=value;}
            }
            request.records<<record;
            request.recordNames<<m_records->item(row,columns.size())->text();
        }
    }
    m_runningRevision=m_revision;
    if(request.scenarioId=="company-closure") {
        m_status->show();
        m_closureAuthorization=m_authorization;
        m_closureAuthorizationRevision=m_authorization?m_authorization->Revision():0;
    }
    m_runningScenarioId=request.scenarioId;
    m_worker=new SmartTaxCalculationThread(request,this);
    connect(m_worker,&QThread::finished,this,&SmartTaxWorkspace::CalculationFinished);
    m_calculate->setEnabled(false); m_status->setText(QStringLiteral("正在计算…"));
    if(request.scenarioId=="boss-income" || request.scenarioId=="intermediary") {
        m_bossTimer.start();m_bossElapsed->setText(QStringLiteral("正在测算…"));
    }
    m_worker->start();
    if(retirement)m_retirementPanel->SetBusy(true);
}

void SmartTaxWorkspace::CalculationFinished()
{
    SmartTaxResult result=m_worker->result;
    m_worker->deleteLater(); m_worker=0; m_calculate->setEnabled(true);
    if(m_annualPreviewPending && CurrentScenario().id=="annual-planning") {
        m_annualPreviewPending=false;m_annualPreviewTimer->start(0);
    }
    if(m_retirementPanel)m_retirementPanel->SetBusy(false);
    if(CurrentScenario().id=="capital-assessment" && m_capitalPanel)m_capitalPanel->SetBusy(false);
    if(CurrentScenario().id=="batch-planning")m_calculate->setEnabled(!m_importWorker && m_records && m_records->rowCount()>0);
    const bool retirement=RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel;
    const QString currentRequest=retirement?m_retirementPanel->ScenarioId():CurrentScenario().id;
    if(m_runningRevision!=m_revision || m_runningScenarioId!=currentRequest) {
        m_status->setText(QStringLiteral("参数或场景已更改，请重新计算。")); return;
    }
    if(currentRequest=="company-closure" && (m_authorization!=m_closureAuthorization ||
        (m_authorization && (m_authorization->Revision()!=m_closureAuthorizationRevision || !m_authorization->Allows("smart-tax"))))) {
        InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
    }
    if(m_runningScenarioId=="intermediary")
        m_bossElapsed->setText(QStringLiteral("计算耗时：%1秒").arg(m_bossTimer.elapsed()/1000.0,0,'f',2));
    if(result.ok && CurrentScenario().id=="intermediary") {
        QString error;
        if(!m_intermediarySocialRules.regionId.isEmpty() && !SocialContribution::IsCurrent(m_intermediarySocialRules,&error)) {
            ShowError(error,"social");return;
        }
        if(m_authorization && !m_authorization->Allows("smart-tax")) {
            InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
        }
        if(m_intermediaryDeductions.confirmed && !DeductionItems::IsCurrent(m_intermediaryDeductions,&error)) {
            ShowError(error,"special");return;
        }
    }
    if(CurrentScenario().id=="property-sale" && m_authorization && !m_authorization->Allows("smart-tax")) {
        InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
    }
    if(retirement) {
        if(m_authorization && !m_authorization->Allows("smart-tax")) {
            InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
        }
        if(!result.ok){ShowError(result.error,result.errorField);return;}
        SmartTaxResult presentation=result;presentation.detailHtml=m_retirementPanel->WithRegion(result.detailHtml);
        if(m_runningScenarioId=="pension")presentation.notes<<m_retirementPanel->DataReference();
        for(const SmartTaxScenario& scenario:m_scenarios)if(scenario.id==m_runningScenarioId) {
            m_resultHtml=result.reportHtml.isEmpty()?RenderResult(presentation,&scenario):result.reportHtml;break;
        }
        m_retirementPanel->ShowResult(result);m_export->setEnabled(true);m_copy->setEnabled(true);
        return;
    }
    if(CurrentScenario().id=="individual-company" && !m_detail->isVisible()) {InvalidateResult();return;}
    if(CurrentScenario().id=="multi-source-income") {
        if(m_authorization && !m_authorization->Allows("smart-tax")) {
            InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
        }
        QString field,error;
        if(m_multiSourcePanel && !m_multiSourcePanel->Validate(&field,&error)) {ShowError(error,field);return;}
    }
    if(result.ok && CurrentScenario().id=="income-forms") {
        QString error;
        if(!m_incomeFormsSocialRules.regionId.isEmpty() && !SocialContribution::IsCurrent(m_incomeFormsSocialRules,&error)) {
            ShowError(error,"social");return;
        }
        if(m_incomeFormsDeductions.confirmed && !DeductionItems::IsCurrent(m_incomeFormsDeductions,&error)) {
            ShowError(error,"special");return;
        }
    }
    if(result.ok && CurrentScenario().id=="internet-labor" && !property("internetLaborMonthlyOnly").toBool()) {
        QString error;
        if(!SocialContribution::IsCurrent(m_internetLaborSocialRules,&error)) {ShowError(error,"social");return;}
        if(!DeductionItems::IsCurrent(m_internetLaborDeductions,&error)) {ShowError(error,"special");return;}
    }
    if(result.ok && result.contributionVersion>0) {
        QString error;
        if(!SocialContribution::IsCurrent(m_socialRules,&error)) {ShowError(error,"social");return;}
    }
    if(result.ok && result.deductionVersion>0) {
        QString error;
        if(!DeductionItems::IsCurrent(m_deductions,&error)){ShowError(error,"special");return;}
    }
    if(!result.ok) { ShowError(result.error,result.errorField); return; }
    SetBusinessResult(result);
    if(CurrentScenario().id=="annual-planning") {
        ApplyAnnualComputedAmounts(result);
    }
    if(CurrentScenario().id=="property-rental") {
        if(m_authorization && !m_authorization->Allows("smart-tax")) {
            InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
        }
        m_resultHtml=PropertyRentalPanel::Preview(PropertyRentalReport::Original(result));
        static_cast<ResultBrowser*>(m_result)->FinishReveal();static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        SetResultAppearance(m_result,false);m_result->setHtml(m_resultHtml);
        m_copy->setEnabled(true);m_export->setEnabled(true);m_clearResult->setEnabled(true);
        m_status->setText(QStringLiteral("计算完成；更改参数后需重新计算。"));UpdateBodyLayout();return;
    }
    const QString summary=RenderResult(result);
    m_resultHtml=result.reportHtml.isEmpty()?summary:result.reportHtml;
    if(CurrentScenario().id=="capital-assessment" && m_capitalPanel) {
        if(m_authorization && !m_authorization->Allows("smart-tax")) {
            InvalidateResult();ShowError(QStringLiteral("智能算税权限已变化，请重新连接后测算。"));return;
        }
        m_capitalPanel->SetResult(BlueSamplePreview(result.detailHtml),result.detailHtml);
        m_export->setEnabled(true);m_copy->setEnabled(true);m_openReport->setEnabled(true);m_clearResult->setEnabled(true);
        return;
    }
    if(CurrentScenario().id=="individual-company" && m_individualCompanyPanel) {
        QString error,field;
        if(!m_individualCompanyPanel->VerifySelections(&error,&field)){InvalidateResult();ShowError(error,field);return;}
        static_cast<ResultBrowser*>(m_result)->FinishReveal();static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        m_individualCompanyPanel->ShowResult(result.detailHtml);
        m_export->setEnabled(true);m_copy->setEnabled(true);m_clearResult->setEnabled(true);return;
    }
    if(CurrentScenario().id=="vehicle-rental" && m_vehicleRentalPanel) {
        static_cast<ResultBrowser*>(m_result)->FinishReveal();
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        SetResultAppearance(m_result,false);
        m_result->setHtml(VehicleRentalPanel::Preview(result.detailHtml));
        m_copy->setEnabled(true);m_export->setEnabled(true);m_clearResult->setEnabled(true);
        m_openReport->setEnabled(false);
        m_status->setText(QStringLiteral("计算完成；更改参数后需重新测算。"));return;
    }
    if(CurrentScenario().id=="internet-labor") {
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        static_cast<ResultBrowser*>(m_result)->FinishReveal();
        SetResultAppearance(m_result,false);
        m_result->setHtml(m_resultHtml);
        const bool monthlyOnly=property("internetLaborMonthlyOnly").toBool();
        InternetLaborPanel::ShowResult(m_inputForm,result.detailHtml,monthlyOnly);
        if(monthlyOnly) {
            const int end=result.detailHtml.indexOf(QStringLiteral("</table>"))+8;
            m_resultHtml=result.detailHtml.left(end);m_result->setHtml(m_resultHtml);
        }
        m_copy->setEnabled(true);m_export->setEnabled(true);m_openReport->setEnabled(false);
        m_clearResult->setEnabled(true);
        m_status->setText(QStringLiteral("计算完成；更改参数后结果会失效，请重新测算。"));
        UpdateInternetLaborResultGeometry();
        return;
    }
    if(CurrentScenario().id=="salary-raise" && m_salaryRaisePanel) {
        QString error,field;
        if(!m_salaryRaisePanel->VerifySelections(&error,&field)){InvalidateResult();ShowError(error,field);return;}
        static_cast<ResultBrowser*>(m_result)->FinishReveal();
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        m_salaryRaisePanel->ShowResult(result);
        m_export->setEnabled(true);m_copy->setEnabled(true);m_openReport->setEnabled(true);
        m_clearResult->setEnabled(true);return;
    }
    if(CurrentScenario().id=="severance") {
        auto panel=static_cast<SeveranceUi::Panel*>(findChild<QWidget*>("severancePanel"));
        QString detail=result.detailHtml;
        detail.replace(QStringLiteral("所填地区"),panel->Region().toHtmlEscaped());
        m_resultHtml.replace(QStringLiteral("所填地区"),panel->Region().toHtmlEscaped());
        m_result->setProperty("severanceOriginalDetail",detail);
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        static_cast<ResultBrowser*>(m_result)->FinishReveal();SetResultAppearance(m_result,true);
        UpdateSeveranceResultGeometry();
        m_copy->setEnabled(true);m_export->setEnabled(true);m_openReport->setEnabled(true);m_clearResult->setEnabled(true);
        m_status->setText(QStringLiteral("计算完成；更改参数后需重新测算。"));return;
    }
    if(CurrentScenario().id=="batch-planning") {
        if(!m_records || result.batchRows.size()!=m_records->rowCount()) {
            InvalidateResult();ShowError(QStringLiteral("批量结果与人员数量不一致，请重新测算。"));return;
        }
        m_batchResult=result;static_cast<BatchPlanningTable*>(m_records)->SetResults(result.batchRows);
        double gross=0,tax=0,net=0;
        for(int row=0;row<result.batchRows.size();++row) {
            gross+=result.recordsInYuan[row].value("gross");tax+=result.batchRows[row].tax;net+=result.batchRows[row].net;
        }
        m_batchSummary->setText(QStringLiteral("年收入合计：%1 元　个税合计：%2 元　税后到手合计：%3 元　综合税率：%4%")
            .arg(gross,0,'f',2).arg(tax,0,'f',2).arg(net,0,'f',2).arg(gross>0?tax/gross*100:0,0,'f',2));
        m_export->setEnabled(true);m_clearResult->setEnabled(true);
        m_status->setText(QStringLiteral("已完成 %1 人测算；结果在后 5 列，可导出 Excel。").arg(result.batchRows.size()));return;
    }
    if(CurrentScenario().id=="annual-planning")UpdateAnnualComputedFields();
    if(CurrentScenario().id=="people-planning" && m_records) {
        // Read the original engine's ten-column HTML table. No per-person tax is recomputed in Qt.
        const QRegularExpression tablePattern(QStringLiteral("<table[^>]*>(.*?)</table>"),
            QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch tableMatch;
        auto tables=tablePattern.globalMatch(result.detailHtml);
        while(tables.hasNext())tableMatch=tables.next();
        const QRegularExpression rowPattern(QStringLiteral("<tr[^>]*>(.*?)</tr>"),
            QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption);
        const QRegularExpression cellPattern(QStringLiteral("<td[^>]*>(.*?)</td>"),
            QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption);
        int row=0;
        auto rows=rowPattern.globalMatch(tableMatch.captured(1));
        while(rows.hasNext()) {
            const auto record=rows.next();
            QStringList cells;
            auto values=cellPattern.globalMatch(record.captured(1));
            while(values.hasNext())cells<<QTextDocumentFragment::fromHtml(values.next().captured(1)).toPlainText();
            if(cells.size()!=10)continue; // Skip the header and preserve an empty output on format mismatch.
            if(cells.first()==QStringLiteral("合计")) {
                const quint64 revision=m_revision;
                const auto revealSummary=[this,cells,revision](){
                    if(revision==m_revision && CurrentScenario().id=="people-planning" && m_records)
                        static_cast<PeopleRecordTable*>(m_records)->SetSummary(cells);
                };
                if(qgetenv("SYY_REDUCE_MOTION")=="1")revealSummary();
                else QTimer::singleShot(360,this,revealSummary);
                continue;
            }
            if(row>=m_records->rowCount())continue;
            for(int col=4;col<10;++col) {
                const QString value=cells[col];
                const quint64 revision=m_revision;
                const auto reveal=[this,row,col,value,revision](){
                    if(revision!=m_revision || CurrentScenario().id!="people-planning" || !m_records || row>=m_records->rowCount())return;
                    const QSignalBlocker blocker(m_records);
                    if(QTableWidgetItem* item=m_records->item(row,col))item->setText(value);
                };
                if(qgetenv("SYY_REDUCE_MOTION")=="1")reveal();
                else QTimer::singleShot(40+(row*6+col-4)*25,this,reveal);
            }
            ++row;
        }
    }
    if(IsSampleScenario(CurrentScenario().id)) {
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        // Invoice-uplift uses its own white/blue preview; other sample pages
        // keep the shared dark result surface.
        SetResultAppearance(m_result,CurrentScenario().id!="invoice-uplift");
        if(CurrentScenario().id=="annual-planning") {
            m_annualMonthly->show();
            m_annualResultWidth=0;
            QString detail=result.detailHtml;
            detail.remove(QRegularExpression(QStringLiteral("^\\s*<h3[^>]*>.*?</h3>"),
                QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption));
            detail.replace(QStringLiteral("<table width='1000'"),QStringLiteral("<table width='100%'"),Qt::CaseInsensitive);
            const QPair<const char*,const char*> headings[]={
                {"提取的税前利润","提取利润金额"},{"企业属性","企业类型"},
                {"企业所得税","交所得税"},{"分红个税","交分红个税20%"},
                {"税费合计","合计交税"}};
            for(const auto& heading:headings)
                detail.replace(QStringLiteral("<th>")+QString::fromUtf8(heading.first)+QStringLiteral("</th>"),
                    QStringLiteral("<th>")+QString::fromUtf8(heading.second)+QStringLiteral("</th>"));
            m_result->setHtml(AnnualSamePagePreview(detail));
        } else m_result->setHtml(InvoiceUpliftUi::FullPreview(BlueSamplePreview(result.detailHtml)));
        m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->verticalScrollBar()->setValue(0);
        m_result->horizontalScrollBar()->setValue(0);
    } else {
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        SetResultAppearance(m_result,true);
        if(CurrentScenario().id=="equity-structure") {
            m_result->setPlainText(QStringLiteral("分析报告已生成。"));
        } else if(CurrentScenario().id=="boss-income") {
            // Preserve every worker paragraph; compact only this scenario's on-screen typography.
            QString preview=BlueSamplePreview(result.detailHtml);
            preview.replace(QLatin1String("font-size:15px"),QLatin1String("font-size:14px"),Qt::CaseInsensitive);
            preview.remove(QStringLiteral("<h3>原版计算过程与说明</h3>"));
            preview.replace(QLatin1String("<p>"),QLatin1String("<p style='margin-top:3px;margin-bottom:3px;line-height:125%'>"));
            m_result->setHtml(preview);
            m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
            m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            m_result->verticalScrollBar()->setValue(0);
            m_bossElapsed->setText(QStringLiteral("计算耗时：%1秒").arg(m_bossTimer.elapsed()/1000.0,0,'f',2));
            UpdateBossIncomeResultGeometry();
        } else if(CurrentScenario().id=="property-sale") {
            m_result->setHtml(PropertySaleUi::Preview(BlueSamplePreview(result.detailHtml)));
            m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
            m_result->verticalScrollBar()->setValue(0);
        } else if(CurrentScenario().id=="people-planning") {
            m_result->setHtml(PeopleSamePagePreview(result.detailHtml));
            UpdatePeopleResultGeometry();
        } else if(CurrentScenario().id=="vat-sales" || CurrentScenario().id=="vat-credit") {
            m_result->setHtml(TaxBurdenUi::ResultHtml(result,CurrentScenario().id=="vat-sales"));
        } else if(!CurrentScenario().recordColumns.isEmpty()) {
            const SmartTaxRow* highlight=nullptr;
            for(const SmartTaxRow& row:result.rows) if(row.id=="tax") { highlight=&row;break; }
            if(!highlight && !result.rows.isEmpty()) highlight=&result.rows.first();
            const QString primary=highlight ? QStringLiteral("%1：%2%3")
                .arg(highlight->label.toHtmlEscaped(),Amount(highlight->value),
                    highlight->percent?QStringLiteral("%") : QStringLiteral(" 元")) :
                result.title.toHtmlEscaped();
            const QString preview=QStringLiteral("<div style='font-size:15px;font-weight:700;color:#F7FBFF'>%1</div>"
                "<div style='font-size:13px;color:#D6EAFF'>%2</div>")
                .arg(m_result->fontMetrics().elidedText(QTextDocumentFragment::fromHtml(primary).toPlainText(),
                    Qt::ElideRight,qMax(80,m_result->width()-28)).toHtmlEscaped(),
                    m_result->fontMetrics().elidedText(result.conclusion.simplified(),
                    Qt::ElideRight,qMax(80,m_result->width()-28)).toHtmlEscaped());
            m_result->setHtml(preview);
        } else m_result->setHtml(CompactResultPreview(result,m_result->fontMetrics(),m_result->width(),
            CurrentScenario().id=="vat-credit"?1:3));
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    }
    if(CurrentScenario().id=="multi-source-income") {
        static_cast<ResultBrowser*>(m_result)->SetNotice(QString());
        SetResultAppearance(m_result,true);
        m_result->setProperty("multiSourceOriginalHtml",result.detailHtml);
        UpdateMultiSourceResultGeometry();
    }
    const bool sixModes=CurrentScenario().id=="intermediary" && m_resultCardBrowsers.size()==6;
    const bool fourForms=CurrentScenario().id=="income-forms" && m_resultCardBrowsers.size()==4;
    if(sixModes || fourForms) {
        const QStringList titles=sixModes ? QStringList{QStringLiteral("工资奖金"),QStringLiteral("劳务报酬"),
            QStringLiteral("核定个体户"),QStringLiteral("查账个体户"),
            QStringLiteral("个独及合伙企业"),QStringLiteral("有限公司")} :
            QStringList{QStringLiteral("工资与年终奖"),QStringLiteral("劳务报酬"),
            QStringLiteral("核定征收个体户"),QStringLiteral("查账征收个体户")};
        QRegularExpression heading(QStringLiteral("<h3[^>]*>([^<]*)</h3>"),QRegularExpression::CaseInsensitiveOption);
        const QString detail=result.detailHtml;
        QList<QRegularExpressionMatch> matches;
        auto iterator=heading.globalMatch(detail);
        while(iterator.hasNext()) matches<<iterator.next();
        for(int index=0;index<m_resultCardBrowsers.size();++index) {
            ResultBrowser* browser=static_cast<ResultBrowser*>(m_resultCardBrowsers[index]);
            QString content;
            for(int part=0;part<matches.size();++part) if(matches[part].captured(1).trimmed()==titles[index]) {
                const int end=part+1<matches.size()?matches[part+1].capturedStart():detail.size();
                content=detail.mid(matches[part].capturedEnd(),end-matches[part].capturedEnd());
                break;
            }
            browser->SetNotice(QString());
            SetResultAppearance(browser,true);
            if(fourForms)browser->setProperty("incomeFormsOriginalHtml",content);
            else browser->setProperty("intermediaryOriginalHtml",content);
            browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            browser->verticalScrollBar()->setValue(0);
            if(fourForms)browser->FinishReveal();else browser->StartReveal();
        }
        if(fourForms) {
            UpdateIncomeFormsResultGeometry();
            QTimer::singleShot(0,this,&SmartTaxWorkspace::UpdateIncomeFormsResultGeometry);
        } else {
            UpdateIntermediaryResultGeometry();
            QTimer::singleShot(0,this,&SmartTaxWorkspace::UpdateIntermediaryResultGeometry);
        }
    }
    if(CurrentScenario().id=="boss-income" || CurrentScenario().id=="multi-source-income" || CurrentScenario().id=="people-planning")static_cast<ResultBrowser*>(m_result)->FinishReveal();
    else static_cast<ResultBrowser*>(m_result)->StartReveal();
    m_openReport->setEnabled(true);
    if(CurrentScenario().id=="intermediary") {
        m_intermediaryReportReady=!result.reportHtml.isEmpty();
        m_openReport->setEnabled(m_intermediaryReportReady);
        m_openReport->setToolTip(m_intermediaryReportReady?QString():result.notes.join("\n"));
    }
    if(CurrentScenario().id=="intermediary")
        m_openReport->show();
    m_export->setEnabled(true); m_copy->setEnabled(true); m_clearResult->setEnabled(true);
    m_status->setText(QStringLiteral("计算完成；更改任一参数后需重新计算。"));
    if(CurrentScenario().id=="equity-structure") {m_openReport->hide();OpenReport();}
    if(CurrentScenario().id=="company-closure") {UpdateBodyLayout();OpenReport();}
    if(IsSampleScenario(CurrentScenario().id)) {
        UpdateBodyLayout();
        if(CurrentScenario().id=="annual-planning") {
            if(qgetenv("SYY_REDUCE_MOTION")=="1")m_introSpacer->setFixedHeight(0);
            else {
                if(m_annualShiftAnimation) {
                    m_annualShiftAnimation->stop();m_annualShiftAnimation->deleteLater();m_annualShiftAnimation.clear();
                }
                m_annualShiftAnimation=new QVariantAnimation(this);
                m_annualShiftAnimation->setStartValue(m_introSpacer->height());
                m_annualShiftAnimation->setEndValue(0);
                m_annualShiftAnimation->setDuration(240);
                m_annualShiftAnimation->setEasingCurve(QEasingCurve::OutCubic);
                connect(m_annualShiftAnimation,&QVariantAnimation::valueChanged,this,[this](const QVariant& value){
                    if(CurrentScenario().id=="annual-planning" && !m_resultHtml.isEmpty())
                        m_introSpacer->setFixedHeight(value.toInt());
                });
                connect(m_annualShiftAnimation,&QVariantAnimation::finished,m_annualShiftAnimation,&QObject::deleteLater);
                m_annualShiftAnimation->start();
            }
            QTimer::singleShot(0,this,[this](){UpdateAnnualResultGeometry();});
        }
    }
}

void SmartTaxWorkspace::UpdateAnnualResultGeometry()
{
    if(CurrentScenario().id!="annual-planning" || m_resultHtml.isEmpty()) return;
    const int width=qMax(320,m_result->viewport()->width());
    if(width==m_annualResultWidth) return;
    m_annualResultWidth=width;
    m_result->document()->setTextWidth(width);
    const int resultHeight=qMax(150,int(std::ceil(m_result->document()->size().height()))+8);
    m_result->setMinimumHeight(resultHeight);
    m_result->setMaximumHeight(resultHeight);
    m_body->widget(1)->setMinimumHeight(resultHeight+72);
    m_body->setMinimumHeight(m_body->widget(0)->maximumHeight()+resultHeight+76);
    m_body->widget(1)->setMaximumHeight(resultHeight+72);
    m_body->setMaximumHeight(m_body->minimumHeight());
    m_detail->setMinimumHeight(0);
    setMinimumHeight(0);
}

void SmartTaxWorkspace::UpdateMultiSourceResultGeometry()
{
    if(CurrentScenario().id!="multi-source-income" || !m_multiSourcePanel)return;
    m_form->activate();
    QLayout* contents=m_formScroll->widget()->layout();
    contents->activate();
    const int reserved=contents->minimumSize().height()-m_result->minimumHeight();
    const int available=m_formScroll->viewport()->height();
    const int resultHeight=qMax(120,qMin(282,available-reserved-4));
    m_result->setFixedHeight(resultHeight);
    m_formScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    const QString original=m_result->property("multiSourceOriginalHtml").toString();
    if(!original.isEmpty())MultiSourceIncomePanel::FitResult(m_result,original);
}

void SmartTaxWorkspace::UpdatePeopleResultGeometry()
{
    if(CurrentScenario().id!="people-planning")return;
    m_result->document()->setTextWidth(qMax(1,m_result->viewport()->width()));
    m_result->setFixedHeight(qMax(110,int(std::ceil(m_result->document()->size().height()))+8));
    m_result->verticalScrollBar()->setValue(0);
    m_result->horizontalScrollBar()->setValue(0);
    m_formScroll->verticalScrollBar()->setValue(0);
}

void SmartTaxWorkspace::RestorePeoplePage()
{
    m_result->removeEventFilter(this);
    m_inputForm->setStyleSheet(m_peopleFormStyle);
    m_result->setVerticalScrollBarPolicy(m_peopleResultVerticalPolicy);
    m_formScroll->setVerticalScrollBarPolicy(m_peopleFormVerticalPolicy);
    m_formScroll->widget()->layout()->setSpacing(m_peopleFormContentsSpacing);
    m_result->setMinimumHeight(m_peopleResultMinimumHeight);
    m_result->setMaximumHeight(m_peopleResultMaximumHeight);
    m_result->document()->setTextWidth(m_peopleResultTextWidth);
    m_result->document()->setDocumentMargin(m_peopleResultDocumentMargin);
}

void SmartTaxWorkspace::Reset()
{
    if(RetirementUi::IsScenario(CurrentScenario().id) && m_retirementPanel) {InvalidateResult();return;}
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel){m_taxCostPanel->Invalidate(CurrentScenario().id=="income-cost"?1:0);return;}
    if(CurrentScenario().id=="salary" && m_salaryPanel) {
        if(!m_salaryPanel->ResultHtml().isEmpty() && QMessageBox::question(this,QStringLiteral("重置本页输入"),
            QStringLiteral("清除本页输入和计算结果？"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
        m_salaryPanel->ResetInputs();m_drafts.remove("salary");m_currentUnit=SmartTaxRequest::Yuan;
        const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(0);return;
    }
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel){m_monthlyPanel->ClearInputs();return;}
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel){m_capitalReductionPanel->ResetInputs();return;}
    const SmartTaxScenario scenario=CurrentScenario();
    if(!scenario.id.isEmpty()) {
        if(CaptureDraft(scenario.id)!=m_initialDrafts.value(scenario.id) &&
            QMessageBox::question(this,QStringLiteral("重置本页输入"),
                QStringLiteral("恢复本场景的原始默认值？当前未保存的输入将清除。"),
                QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
        m_drafts.remove(scenario.id);
        if(scenario.id=="bonus-planning")m_bonusState=BonusPlanningState();
        if(scenario.id=="salary-raise")m_salaryRaiseState=SalaryRaiseState();
        if(scenario.id=="people-planning") {
            m_peopleSocialRules=SocialContributionRules();m_peopleDeductions=DeductionSnapshot();
        }
        if(scenario.id=="internet-labor") {
            m_internetLaborSocialRules=SocialContributionRules();
            m_internetLaborDeductions=DeductionSnapshot();
        }
        if(scenario.id=="annual-planning") {m_socialRules=SocialContributionRules();m_deductions=DeductionSnapshot();}
        m_skipDraftSnapshot=true;
        m_currentUnit=SmartTaxRequest::Yuan;
        {const QSignalBlocker blocker(m_unit);m_unit->setCurrentIndex(0);}
    }
    ChangeScenario();
    m_skipDraftSnapshot=false;
    if(!m_inputs.isEmpty()) m_inputs.first()->setFocus();
}

QString SmartTaxWorkspace::RenderResult(const SmartTaxResult& result,const SmartTaxScenario* reportScenario) const
{
    const SmartTaxScenario scenario=reportScenario?*reportScenario:CurrentScenario();
    const bool affiliationWan=scenario.id=="affiliation";
    QString html=QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width, initial-scale=1'><title>智能算税测算单</title></head><body style='font-family:Microsoft YaHei, sans-serif;color:#24313E;font-size:14px;max-width:960px;margin:0;padding:0'>");
    html+=QStringLiteral("<h2 style='font-size:21px;color:#17212B'>%1</h2><p style='color:#185FAF'>%2</p><p style='color:#596572;font-size:12px'>测算时间：%3 · 金额单位：%4</p>")
        .arg(result.title.toHtmlEscaped(),result.conclusion.toHtmlEscaped(),QLocale::c().toString(QDateTime::currentDateTime(),"yyyy-MM-dd HH:mm:ss"),affiliationWan?QStringLiteral("万元"):QStringLiteral("元"));
    for(const SmartTaxRow& row : result.rows) if(row.id=="tax") {
        html+=QStringLiteral("<p style='color:#596572;margin-bottom:4px'>%1</p><p style='font-size:28px;font-weight:700;color:#185FAF;margin-top:0'>%2 <span style='font-size:13px'>元</span></p>")
            .arg(row.label.toHtmlEscaped(),Amount(row.value));
        break;
    }
    if(!result.rows.isEmpty()) html+=QStringLiteral("<table width='100%' cellspacing='0' cellpadding='9' style='border-collapse:collapse'><tr bgcolor='#F3F6FA'><th align='left'>项目</th><th align='right'>金额 / 比例</th></tr>");
    for(const SmartTaxRow& row : result.rows) {
        html+=QStringLiteral("<tr><td style='border-bottom:1px solid #E2E6EB'>%1</td><td align='right' style='border-bottom:1px solid #E2E6EB;font-weight:600'>%2%3</td></tr>")
            .arg(row.label.toHtmlEscaped(),Amount(row.value/(affiliationWan&&!row.percent?10000.0:1.0)),row.percent ? "%" : QString());
        if(!row.explanation.isEmpty()) html+=QStringLiteral("<tr><td colspan='2' style='font-size:12px;color:#596572'>%1</td></tr>").arg(row.explanation.toHtmlEscaped());
    }
    if(!result.rows.isEmpty()) html+=QStringLiteral("</table>");
    html+=result.detailHtml;
    for(const QString& note : result.notes) html+=QStringLiteral("<p style='color:#805500;background:#FFF8E8;padding:10px'>%1</p>").arg(note.toHtmlEscaped());
    html+=QStringLiteral("<h3>计税口径</h3><p>%1</p><h3>本次参数</h3><table width='100%' cellspacing='0' cellpadding='6'>").arg(result.basis.toHtmlEscaped());
    for(const SmartTaxField& f : scenario.fields) {
        const double value=result.inputsInYuan.value(f.id);
        QString displayed=f.kind==SmartTaxField::Choice ? f.options.value(f.optionValues.indexOf(value)) :
            (f.kind==SmartTaxField::Money ? Amount(value/(affiliationWan?10000.0:1.0))+(affiliationWan?QStringLiteral(" 万元"):QStringLiteral(" 元")) : QString::number(value));
        if(f.kind==SmartTaxField::Choice)if(QComboBox* combo=qobject_cast<QComboBox*>(m_inputs.value(f.id)))displayed=combo->itemText(combo->findData(value));
        if(f.kind==SmartTaxField::Date) { const int date=int(value); displayed=QDate(date/10000,date/100%100,date%100).toString(Qt::ISODate); }
        html+=QStringLiteral("<tr><td>%1</td><td align='right'>%2</td></tr>").arg(f.label.toHtmlEscaped(),displayed.toHtmlEscaped());
    }
    html+=QStringLiteral("</table>");
    if(!result.recordsInYuan.isEmpty()){
        html+=scenario.id=="monthly-payroll"?QStringLiteral("<h3>本次月度参数（金额：元）</h3>"):QStringLiteral("<h3>本次人员／股东参数（元）</h3>");
        html+=QStringLiteral("<table width='1000' border='1' cellspacing='0' cellpadding='6'><tr><th>序号</th><th>名称</th>");
        for(const auto& f:scenario.recordColumns)html+="<th>"+f.label.toHtmlEscaped()+"</th>";html+="</tr>";
        for(int i=0;i<result.recordsInYuan.size();++i){html+="<tr><td>"+QString::number(i+1)+"</td><td>"+result.recordNames.value(i).toHtmlEscaped()+"</td>";for(const auto& f:scenario.recordColumns){const double v=result.recordsInYuan[i][f.id];html+="<td>"+(f.kind==SmartTaxField::Choice?f.options.value(f.optionValues.indexOf(v)):Amount(v)).toHtmlEscaped()+"</td>";}html+="</tr>";}html+="</table>";
    }
    html+=QStringLiteral("<p style='font-size:12px;color:#596572'>智能算税 · 原版算法接入版。测算结果需结合实际业务、优惠资格及申报口径复核。</p></body></html>");
    return html;
}

QString SmartTaxWorkspace::ResultHtml() const {
    if(CurrentScenario().id=="business-entity" && m_businessEntityPanel)return m_businessEntityPanel->ResultHtml();
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel)return m_individualPanel->ResultHtml();
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel)return m_invoiceTaxPanel->ResultHtml();
    if(PersonalInvoicePanel::Handles(CurrentScenario().id) && m_personalInvoicePanel)return m_personalInvoicePanel->ResultHtml();
    if((CurrentScenario().id=="loan-personal" || CurrentScenario().id=="loan-corporate") && m_loanPanel)return m_loanPanel->ResultHtml();
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel)return m_taxCostPanel->ResultHtml();
    if((CurrentScenario().id=="vehicle-purchase" || CurrentScenario().id=="vehicle-sale") && m_vehiclePanel)return m_vehiclePanel->ResultHtml();
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel)return m_monthlyPanel->ResultHtml();
    if(CurrentScenario().id=="procurement" && m_procurementPanel)return m_procurementPanel->ResultHtml();
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel)return m_capitalReductionPanel->ResultHtml();
    return m_resultHtml;
}

bool SmartTaxWorkspace::SaveResult(const QString& path, QString* error) const
{
    if(CurrentScenario().id=="business-entity" && m_businessEntityPanel)return m_businessEntityPanel->SaveResult(path,error);
    if(IndividualTaxPanel::Handles(CurrentScenario().id) && m_individualPanel)return m_individualPanel->SaveResult(path,error);
    if((CurrentScenario().id=="invoice-general" || CurrentScenario().id=="invoice-small") && m_invoiceTaxPanel)return m_invoiceTaxPanel->SaveResult(path,error);
    if(PersonalInvoicePanel::Handles(CurrentScenario().id) && m_personalInvoicePanel)return m_personalInvoicePanel->SaveResult(path,error);
    if((CurrentScenario().id=="loan-personal" || CurrentScenario().id=="loan-corporate") && m_loanPanel)return m_loanPanel->SaveResult(path,error);
    if(TaxCost::Owns(CurrentScenario().id) && m_taxCostPanel)return m_taxCostPanel->SaveResult(path,error);
    if((CurrentScenario().id=="vehicle-purchase" || CurrentScenario().id=="vehicle-sale") && m_vehiclePanel)return m_vehiclePanel->SaveResult(path,error);
    if(CurrentScenario().id=="monthly-payroll" && m_monthlyPanel)return m_monthlyPanel->SaveResult(path,error);
    if(CurrentScenario().id=="capital-reduction" && m_capitalReductionPanel)return m_capitalReductionPanel->SaveResult(path,error);
    if(m_resultHtml.isEmpty()) {
        if(error) *error=QStringLiteral("当前参数尚无有效计算结果。");
        return false;
    }
    QSaveFile file(path);
    QByteArray bytes;
    if(QFileInfo(path).suffix().compare("xlsx",Qt::CaseInsensitive)==0 && CurrentScenario().id=="batch-planning") {
        bytes=BatchPlanningWorkbook::Result(m_batchResult,error);if(bytes.isEmpty())return false;
    } else bytes=QFileInfo(path).suffix().compare("csv",Qt::CaseInsensitive)==0?SmartTaxTabularIo::ResultCsv(m_resultHtml):m_resultHtml.toUtf8();
    if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) {
        if(error) *error=file.errorString();
        return false;
    }
    return true;
}

void SmartTaxWorkspace::Export()
{
    if(m_resultHtml.isEmpty()) return;
    const QString html=m_resultHtml;
    const bool batch=CurrentScenario().id=="batch-planning";
    const QString name=QStringLiteral("智能算税_%1_%2.%3").arg(CurrentScenario().title,QLocale::c().toString(QDateTime::currentDateTime(),"yyyyMMdd_HHmmss"),batch?QStringLiteral("xlsx"):QStringLiteral("html"));
    QString path=QFileDialog::getSaveFileName(this,batch?QStringLiteral("导出批量工资测算结果"):QStringLiteral("保存测算单"),
        QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(name),batch?QStringLiteral("Excel 工作簿 (*.xlsx)"):QStringLiteral("HTML 完整测算单 (*.html);;CSV 表格数据 (*.csv)"));
    if(path.isEmpty()) return;
    if(batch && !path.endsWith(".xlsx",Qt::CaseInsensitive))path+=".xlsx";
    if(m_resultHtml!=html) {
        m_status->setText(QStringLiteral("参数已更改，请重新计算后保存。")); return;
    }
    QString error;
    if(!SaveResult(path,&error)) {
        m_status->setText(QStringLiteral("测算单保存失败：")+error); return;
    }
    m_status->setText(QStringLiteral("测算单已保存：")+QDir::toNativeSeparators(path));
}

void SmartTaxWorkspace::OpenReport()
{
    if(CurrentScenario().id=="individual-company")return;
    if(m_resultHtml.isEmpty() || !m_openReport->isEnabled()) return;
    if(CurrentScenario().id=="intermediary") {
        if(!m_intermediaryReportReady)return;
        for(QDialog* dialog:findChildren<QDialog*>("intermediaryReportDialog"))dialog->close();
        (new IntermediaryUi::ReportDialog(m_resultHtml,this))->show();
        return;
    }
    if(!m_previewDirectory) m_previewDirectory=new QTemporaryDir(QDir::tempPath()+"/caishui-smart-tax-XXXXXX");
    const bool closure=CurrentScenario().id=="company-closure";
    if(!m_previewDirectory->isValid()) { m_status->setText(closure?
        QStringLiteral("无法创建临时报告目录，请检查系统临时目录权限和磁盘空间，重启程序后重试。"):
        QStringLiteral("无法创建本地预览目录，请使用保存报告。")); return; }
    const QString path=m_previewDirectory->filePath(QUuid::createUuid().toString()+".html");
    QString error;
    if(!SaveResult(path,&error)) { m_status->setText(QStringLiteral("报告预览失败：")+error+
        (closure?QStringLiteral("；请检查磁盘空间和目录权限后重新出具报告。"):QString())); return; }
    if(!QDesktopServices::openUrl(QUrl::fromLocalFile(path))) {
        m_status->setText(closure?QStringLiteral("无法打开默认浏览器。请在关闭程序前复制此临时文件路径到浏览器打开：%1").arg(QDir::toNativeSeparators(path)):
            QStringLiteral("无法打开默认浏览器，请保存 HTML 报告后双击查看。")); return;
    }
    m_status->setText(closure?QStringLiteral("已在浏览器打开注销算税报告；需要留存时请在浏览器中另存为，关闭程序后临时文件将移除。"):
        QStringLiteral("已在浏览器打开本次完整报告；需要留存时请保存 HTML 报告。"));
}

void SmartTaxWorkspace::SetAuthorization(WorkAuthorization* authorization)
{
    QObject::disconnect(m_authorizationChanged);
    m_authorization=authorization;
    if(authorization)m_authorizationChanged=authorization->Watch(this,[this]{
        if(m_individualPanel)m_individualPanel->AuthorizationChanged();
    });
    if(m_individualPanel)m_individualPanel->AuthorizationChanged();
}

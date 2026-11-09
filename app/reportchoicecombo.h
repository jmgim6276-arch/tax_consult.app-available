#ifndef REPORTCHOICECOMBO_H
#define REPORTCHOICECOMBO_H

#include <QComboBox>
#include <QListView>
#include <QStyledItemDelegate>
#include <QPainter>
#include <QPainterPath>
#include <QStylePainter>
#include <QApplication>
#include <QDesktopWidget>

// Report review only: render popup text and its background together. Qt's
// menu-style combo delegate can otherwise combine a white stylesheet panel
// with the system palette's white HighlightedText.
class ReportChoiceCombo:public QComboBox {
    enum { FileRole=Qt::UserRole+20, SheetRole };
    bool sourceChoices=false;
    class Delegate:public QStyledItemDelegate {
        ReportChoiceCombo* combo;
    public:
        explicit Delegate(ReportChoiceCombo* owner):QStyledItemDelegate(owner),combo(owner){}
        QSize sizeHint(const QStyleOptionViewItem& option,const QModelIndex& index)const override {
            return QSize(240,index.data(FileRole).isValid()?qMax(54,option.fontMetrics.height()*2+14):qMax(34,option.fontMetrics.height()+14));
        }
        void paint(QPainter* painter,const QStyleOptionViewItem& option,const QModelIndex& index)const override {
            const bool enabled=option.state&QStyle::State_Enabled;
            const bool active=option.state&QStyle::State_Selected;
            const bool hover=option.state&QStyle::State_MouseOver;
            const bool chosen=index.row()==combo->currentIndex();
            painter->save();painter->setClipRect(option.rect);
            painter->fillRect(option.rect,!enabled?QColor("#f3f5f7"):active||chosen?QColor("#dceaff"):hover?QColor("#eff6ff"):QColor("#ffffff"));
            const QColor text=enabled?QColor("#1f2933"):QColor("#596572");
            painter->setPen(text);painter->setFont(option.font);
            const QRect content=option.rect.adjusted(30,6,-12,-6);
            const QString file=index.data(FileRole).toString();
            const QString title=file.isEmpty()?index.data(Qt::DisplayRole).toString():file;
            const int height=option.fontMetrics.height();
            painter->drawText(QRect(content.left(),content.top(),content.width(),file.isEmpty()?content.height():height),Qt::AlignVCenter|Qt::AlignLeft,option.fontMetrics.elidedText(title,Qt::ElideMiddle,content.width()));
            if(!file.isEmpty()){
                QFont detailFont=option.font;if(detailFont.pointSize()>9)detailFont.setPointSize(detailFont.pointSize()-1);
                painter->setFont(detailFont);painter->setPen(enabled?QColor("#405b76"):QColor("#596572"));
                const QString sheet=index.data(SheetRole).toString();
                const QString detail=sheet.isEmpty()?QStringLiteral("PDF 文档"):QStringLiteral("工作表：")+sheet;
                painter->drawText(QRect(content.left(),content.top()+height+3,content.width(),height),Qt::AlignVCenter|Qt::AlignLeft,QFontMetrics(detailFont).elidedText(detail,Qt::ElideMiddle,content.width()));
            }
            if(chosen){
                painter->setRenderHint(QPainter::Antialiasing);painter->setPen(QPen(QColor("#185faf"),2));
                QPainterPath tick;const QPoint mid(option.rect.left()+15,option.rect.center().y());tick.moveTo(mid+QPoint(-5,0));tick.lineTo(mid+QPoint(-1,4));tick.lineTo(mid+QPoint(6,-4));painter->drawPath(tick);
            }
            if(option.state&QStyle::State_HasFocus){painter->setPen(QPen(QColor("#4c8dd9"),1,Qt::DashLine));painter->setBrush(Qt::NoBrush);painter->drawRect(option.rect.adjusted(1,1,-2,-2));}
            painter->restore();
        }
    };
public:
    explicit ReportChoiceCombo(QWidget* parent=nullptr):QComboBox(parent){
        auto* list=new QListView(this);list->setMouseTracking(true);list->setWordWrap(false);list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);list->setVerticalScrollMode(QAbstractItemView::ScrollPerItem);
        setView(list);setItemDelegate(new Delegate(this));setMaxVisibleItems(8);
        setMinimumContentsLength(8);setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        list->setStyleSheet("QListView{background:#ffffff;color:#1f2933;border:1px solid #a5bad2;outline:0;selection-background-color:#dceaff;selection-color:#1f2933}");
        connect(this,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int row){if(sourceChoices)setToolTip(itemData(row,Qt::ToolTipRole).toString());});
    }
    void SetSource(int row,const QString& file,const QString& sheet,const QString& source){
        sourceChoices=true;setItemData(row,file,FileRole);setItemData(row,sheet,SheetRole);
        setItemData(row,source+(sheet.isEmpty()?QString():QStringLiteral("\n工作表：")+sheet),Qt::ToolTipRole);
        if(currentIndex()==row)setToolTip(itemData(row,Qt::ToolTipRole).toString());
    }
    void showPopup() override {
        const QRect screen=QApplication::desktop()->availableGeometry(this).adjusted(8,8,-8,-8);
        bool sources=false;for(int i=0;i<count();++i)sources=sources||itemData(i,FileRole).isValid();
        const int width=qMin(qMax(this->width(),sources?760:280),qMin(900,screen.width()));
        view()->setMinimumWidth(width-2);view()->setMaximumWidth(width-2);
        QComboBox::showPopup();QWidget* popup=view()->window();
        popup->setMinimumWidth(width);popup->setMaximumWidth(width);popup->resize(width,qMin(popup->height(),qMin(440,screen.height())));
        const int x=qBound(screen.left(),popup->x(),screen.right()-popup->width()+1);
        const int y=qBound(screen.top(),popup->y(),screen.bottom()-popup->height()+1);popup->move(x,y);
        view()->scrollTo(model()->index(currentIndex(),modelColumn()));
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QStylePainter painter(this);QStyleOptionComboBox option;initStyleOption(&option);
        option.currentText=fontMetrics().elidedText(option.currentText,Qt::ElideMiddle,qMax(0,width()-40));
        painter.drawComplexControl(QStyle::CC_ComboBox,option);painter.drawControl(QStyle::CE_ComboBoxLabel,option);
    }
};
#endif

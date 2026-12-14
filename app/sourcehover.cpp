#include "externalhelpassets.h"
#include "sourcehover.h"
#include "remarkicon.h"
#include <QCheckBox>
#include <QRadioButton>
#include "contentcatalog.h"

#include <QAbstractButton>
#include <QApplication>
#include <QBoxLayout>
#include <QComboBox>
#include <QEvent>
#include <QFile>
#include <QStyle>
#include <QTextDocument>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QSet>
#include <QSpinBox>
#include <QTimer>


namespace {
struct Tip {
    QString source, target, caption, when, text;
    bool existingIcon;
};
const QHash<QString, QList<Tip>> &catalog()
{
    static const auto records = [] {
        QHash<QString, QList<Tip>> result;
        QFile file(ExternalHelpAssets::path(":/smart-tax/source-hover.json"));
        if (!file.open(QIODevice::ReadOnly)) return result;
        const auto groups = QJsonDocument::fromJson(file.readAll()).object();
        for (auto it = groups.begin(); it != groups.end(); ++it) {
            const auto group = it.value().toObject();
            for (const auto &entry : group.value("bindings").toArray()) {
                const auto row = entry.toObject();
                if (row.contains("hold") || row["dialog"].toBool() ||
                    group["omittedFields"].toArray().contains(row["field"])) continue;
                Tip tip{it.key(), row["object"].toString(), row["caption"].toString(), row["when"].toString(), row["text"].toString(),
                        group["existingHelpIcons"].toArray().contains(row["field"])};
                const auto ids = row.contains("scenarios") ? row["scenarios"].toArray() : group["scenarios"].toArray();
                for (const auto &id : ids) result[id.toString()].append(tip);
            }
        }
        return result;
    }();
    return records;
}

QString textOf(QWidget *widget)
{
    if (auto label = qobject_cast<QLabel *>(widget)) return label->text();
    if (auto button = qobject_cast<QAbstractButton *>(widget)) return button->text();
    return widget->accessibleName();
}

QBoxLayout *horizontalContainer(QLayout *layout, QWidget *field)
{
    if (!layout) return nullptr;
    if (auto box = qobject_cast<QBoxLayout *>(layout)) {
        if ((box->direction() == QBoxLayout::LeftToRight || box->direction() == QBoxLayout::RightToLeft)
                && box->indexOf(field) >= 0) return box;
    }
    for (int i = 0; i < layout->count(); ++i)
        if (auto child = layout->itemAt(i)->layout())
            if (auto box = horizontalContainer(child, field)) return box;
    return nullptr;
}

class Mark : public RemarkIcon
{
public:
    explicit Mark(QWidget *field) : RemarkIcon(field), m_field(field)
    {
        setObjectName("sourceHoverMark");
        m_min=field->minimumWidth();
        m_max=field->maximumWidth();
        setAccessibleName(QStringLiteral("原文说明"));
        auto box = qobject_cast<QLabel *>(field) ? nullptr : horizontalContainer(field->parentWidget() ? field->parentWidget()->layout() : nullptr, field);
        if (box) {
            setParent(field->parentWidget());
            box->insertWidget(box->indexOf(field) + 1, this, 0, Qt::AlignVCenter);
            // A sibling decoration has the same lifetime as its field.
            connect(field, &QObject::destroyed, this, &QObject::deleteLater);
        } else {
            m_inset = true;
            if (auto *edit=qobject_cast<QLineEdit *>(field)) {
                m_original=edit->textMargins();
                auto margins=m_original;
                margins.setRight(margins.right()+width()+3);
                edit->setTextMargins(margins);
            } else {
                m_original=field->contentsMargins();
                auto margins=m_original;
                margins.setRight(margins.right()+width()+2);
                field->setContentsMargins(margins);
            }
        }
        field->installEventFilter(this);
        reserve();
        position();
        show();
    }
    void detach() {
        if (m_field) {
            m_field->removeEventFilter(this);
            if (m_inset) {
                if(auto edit=qobject_cast<QLineEdit *>(m_field.data())) edit->setTextMargins(m_original);
                else m_field->setContentsMargins(m_original);
            }
            if (m_reserved) {
                m_field->setMinimumWidth(m_min);
                m_field->setMaximumWidth(m_max);
            }
        }
        delete this;
    }
protected:
    bool eventFilter(QObject *object, QEvent *event) override {
        if (object == m_field) {
            const auto type=event->type();
            if(type==QEvent::FontChange || type==QEvent::StyleChange || type==QEvent::Show)
                reserve();
            if(type==QEvent::Resize || type==QEvent::FontChange || type==QEvent::LayoutRequest ||
               type==QEvent::StyleChange || type==QEvent::Show || type==QEvent::UpdateRequest) position();
        }
        return false;
    }
private:
    void reserve() {
        auto label=qobject_cast<QLabel *>(m_field.data());
        auto button=qobject_cast<QAbstractButton *>(m_field.data());
        if((!button && !label) || (label && label->wordWrap())) return;
        // QLabel accounts for the inset; native check/radio size hints do not.
        int need=m_field->sizeHint().width();
        if (button && m_inset) need+=width()+2;
        if(need<=0)return;
        int desired=qMax(m_min,need);
        if (desired>m_max || (m_reserved && m_field->maximumWidth()!=m_max))
            m_field->setMaximumWidth(qMax(m_max,desired));
        if(m_field->minimumWidth()!=desired)m_field->setMinimumWidth(desired);
        m_reserved=true;
    }
    void position() {
        if (!m_inset) return;
        const int right=qMax(0,m_field->width()-width()-m_original.right());
        int x=right;
        if (auto *label=qobject_cast<QLabel *>(m_field.data())) {
            QString text=label->text();
            if (Qt::mightBeRichText(text)) { QTextDocument doc; doc.setHtml(text); text=doc.toPlainText(); }
            const int padding=label->margin()+qMax(0,label->indent());
            const QRect area=label->contentsRect().adjusted(padding,0,-padding,0);
            const int flags=QStyle::visualAlignment(label->layoutDirection(),label->alignment()) | (label->wordWrap()?Qt::TextWordWrap:0);
            const QRect bounds=label->fontMetrics().boundingRect(area,flags,text);
            x=qBound(0,bounds.right()+3,right);
        }
        if(qobject_cast<QCheckBox *>(m_field.data()) || qobject_cast<QRadioButton *>(m_field.data()))
            x=qMin(right,m_field->sizeHint().width()+2);
        move(x,qMax(0,(m_field->height()-height())/2));
    }
    QPointer<QWidget> m_field;
    QMargins m_original;
    int m_min=0, m_max=0;
    bool m_reserved=false;
    bool m_inset = false;
};

using Index = QHash<QString,QList<QWidget *>>;
bool eligible(const QString &expression, const Index &names)
{
    if (expression.isEmpty()) return true;
    for (const QString &condition : expression.split('&')) {
        const QString name = condition.section(':',0,0);
        const QString test = condition.section(':',1);
        const auto controls = names.value(name);
        if (controls.isEmpty()) return false;
        QWidget *control = controls.first();
        if (test=="visible") {
            if (!control->isVisible()) return false;
        } else if (test=="checked" || test=="unchecked") {
            auto button = qobject_cast<QAbstractButton *>(control);
            if (!button || button->isChecked() != (test=="checked")) return false;
        } else if (test.startsWith("data=")) {
            auto combo = qobject_cast<QComboBox *>(control);
            if (!combo || combo->currentData().toInt() != test.mid(5).toInt()) return false;
        } else if (test=="number=1" || test=="number>1") {
            const int count = qobject_cast<QSpinBox *>(control) ? control->property("value").toInt() : control->property("text").toInt();
            if (test=="number=1" ? count!=1 : count<=1) return false;
        } else return false;
    }
    return true;
}
}

SourceHover::SourceHover(QWidget *page) : QObject(page), m_page(page)
{
    qApp->installEventFilter(this);
}
void SourceHover::setScenario(const QString &id)
{
    m_scenario=id;
    m_published.clear();
    m_filterPublication = ContentCatalog::Managed("source-help");
    if (m_filterPublication) {
        QFile published(ContentCatalog::Path("source-help"));
        if (published.open(QIODevice::ReadOnly)) {
            const auto bytes = published.readAll();
            QFile bundled(":/smart-tax/source-help.json");
            if (bundled.open(QIODevice::ReadOnly) && bytes == bundled.readAll()) {
                m_filterPublication = false;
            } else {
                const auto groups = QJsonDocument::fromJson(bytes).object();
                for (auto it=groups.begin(); it!=groups.end(); ++it)
                    for (const auto &entry : it.value().toArray()) m_published[it.key()].insert(entry.toString());
            }
        }
    }
    schedule();
}
void SourceHover::schedule()
{
    if (m_pending) return;
    m_pending=true;
    QTimer::singleShot(0,this,[this]{ m_pending=false; refresh(); });
}
bool SourceHover::eventFilter(QObject *object,QEvent *event)
{
    const auto type = event->type();
    if (type!=QEvent::Show && type!=QEvent::Hide && type!=QEvent::LayoutRequest &&
        type!=QEvent::ToolTip && type!=QEvent::MouseButtonRelease && type!=QEvent::KeyRelease) return false;
    auto widget=qobject_cast<QWidget *>(object);
    if (!widget || widget->window()!=m_page->window() || (widget!=m_page && !m_page->isAncestorOf(widget)) || widget->objectName()=="sourceHoverMark") return false;
    if (type==QEvent::ToolTip && m_pending) refresh();
    else if (type!=QEvent::ToolTip) schedule();
    return false;
}
void SourceHover::observe(QWidget *control)
{
    if (!control || m_observed.contains(control)) return;
    m_observed.insert(control);
    connect(control, &QObject::destroyed, this, [this,control]{ m_observed.remove(control); });
    if (auto button = qobject_cast<QAbstractButton *>(control))
        connect(button, &QAbstractButton::toggled, this, &SourceHover::schedule);
    else if (auto combo = qobject_cast<QComboBox *>(control))
        connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SourceHover::schedule);
    else if (auto edit = qobject_cast<QLineEdit *>(control))
        connect(edit, &QLineEdit::textChanged, this, &SourceHover::schedule);
    else if (auto spin = qobject_cast<QSpinBox *>(control))
        connect(spin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SourceHover::schedule);
}
void SourceHover::refresh()
{
    Index names, captions;
    names[m_page->objectName()].append(m_page);
    QHash<QWidget *,QLabel *> labels;
    const auto widgets=m_page->findChildren<QWidget *>();
    for (auto *w:widgets) {
        if (w->window()!=m_page->window() || w->objectName()=="sourceHoverMark") continue;
        if (!w->objectName().isEmpty()) {
            if (w->isVisibleTo(m_page)) names[w->objectName()].prepend(w);
            else names[w->objectName()].append(w);
        }
        if (!w->isVisibleTo(m_page)) continue;
        const QString caption=textOf(w);
        if (!caption.isEmpty()) captions[caption].append(w);
        if (auto label=qobject_cast<QLabel *>(w)) if (label->buddy()) labels[label->buddy()]=label;
    }
    QHash<QWidget *,QStringList> wanted;
    QSet<QWidget *> marks;
    auto add=[&](QWidget *w,const QString &text) {
        if (!wanted[w].contains(text)) wanted[w].append(text);
    };
    for (const Tip &tip:catalog().value(m_scenario)) {
        if (m_filterPublication && !m_published.value(tip.source).contains(tip.text)) continue;
        for (const auto &condition : tip.when.split('&',QString::SkipEmptyParts))
            observe(names.value(condition.section(':',0,0)).value(0));
        if (!eligible(tip.when,names)) continue;
        QString text=tip.text;
        if (text.contains("%d")) {
            auto people=names.value("smartTaxInput_people").value(0);
            if (!people) continue;
            const int n=qobject_cast<QSpinBox *>(people) ? people->property("value").toInt() : people->property("text").toInt();
            text.replace("%d",QString::number(n));
        }
        const auto targets=tip.target.isEmpty()?captions.value(tip.caption):names.value(tip.target);
        for (auto *w:targets) {
            if (!w->isVisibleTo(m_page) || (!tip.caption.isEmpty() && textOf(w)!=tip.caption)) continue;
            auto *label=labels.value(w);
            if (!label) label=qobject_cast<QLabel *>(w);
            if (qobject_cast<QComboBox *>(w) || (label && qobject_cast<QComboBox *>(label->buddy()))) continue;
            if (tip.existingIcon) {
                if(w->property("fullRemarkText").toString().isEmpty()) add(w,text);
                continue;
            }
            QWidget *anchor=label?static_cast<QWidget *>(label):w;
            add(w,text); add(anchor,text);
            if (label && label->buddy()) add(label->buddy(),text);
            marks.insert(anchor);
        }
    }
    for (auto i=m_bindings.begin();i!=m_bindings.end();) {
        if (!i->field || !wanted.contains(i.key())) {
            if (i->field && i->field->toolTip()==i->applied) i->field->setToolTip(i->previous);
            if (i->mark) static_cast<Mark *>(i->mark.data())->detach();
            i=m_bindings.erase(i);
        } else ++i;
    }
    for (auto i=wanted.begin();i!=wanted.end();++i) {
        QWidget *field=i.key();
        auto &binding=m_bindings[field];
        if (!binding.field) {binding.field=field;binding.previous=field->toolTip();}
        const QString text=i.value().join("\n\n");
        if (field->toolTip()!=text) {
            if (field->toolTip()!=binding.applied) binding.previous=field->toolTip();
            field->setToolTip(text);
        }
        binding.applied=text;
        if (!marks.contains(field)) {
            if (binding.mark) static_cast<Mark *>(binding.mark.data())->detach();
            continue;
        }
        if (!binding.mark) binding.mark=new Mark(field);
        if (binding.mark->toolTip()!=text) binding.mark->setToolTip(text);
    }
}

#pragma once

#include <QApplication>
#include <QDialogButtonBox>
#include <QEvent>
#include <QInputDialog>
#include <QLabel>
#include <QGridLayout>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QProgressDialog>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QStyle>
#include <QScreen>
#include <QWindow>

// Keep the original dialogs, ownership, button roles, shortcuts and return codes.
// In particular, a blue action is not necessarily the keyboard default.
namespace CustomerPromptStyle {
inline QPixmap symbol(QMessageBox::Icon type, qreal dpr)
{
    const int pixels = qRound(32 * dpr);
    QPixmap icon(pixels, pixels);
    icon.fill(Qt::transparent);
    icon.setDevicePixelRatio(dpr);
    QPainter p(&icon);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#216AF0"));
    p.drawEllipse(QRectF(0, 0, 32, 32));
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::white, 2.6, Qt::SolidLine, Qt::RoundCap));
    const bool info = type == QMessageBox::Information;
    if (type == QMessageBox::Question) {
        QPainterPath curve;
        curve.moveTo(11.5, 12);
        curve.cubicTo(12, 6.2, 21.4, 6.7, 20.5, 12.5);
        curve.cubicTo(20.1, 15.8, 16, 15.3, 16, 18.6);
        p.drawPath(curve);
    } else if (info) {
        p.drawLine(QPointF(16, 14), QPointF(16, 23));
    } else {
        p.drawLine(QPointF(16, 8.6), QPointF(16, 18.7));
    }
    p.setBrush(Qt::white);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPointF(16, info ? 9.2 : 23.5), 1.65, 1.65);
    return icon;
}

inline void prepare(QDialog* dialog)
{
    if (dialog->property("customerPrompt").toBool()) return;
    dialog->setProperty("customerPrompt", true);
    dialog->setWindowFlags(dialog->windowFlags() & ~Qt::WindowContextHelpButtonHint);
    // Scope styles to the dialog so a parent panel's button / label rules
    // cannot change the appearance of a warning opened from that panel.
    dialog->setStyleSheet(QStringLiteral(
        "QDialog[customerPrompt=\"true\"] { background:#FFFFFF; color:#1A324C; }"
        "QLabel { background:transparent; border:0; padding:0; margin:0;"
        " color:#1A324C; font:normal 14px 'Microsoft YaHei UI'; }"
        "QLabel#qt_msgbox_informativelabel { color:#49617A; }"
        "QMessageBox QTextEdit { font:normal 14px 'Microsoft YaHei UI'; color:#1A324C;"
        " background:white; border:1px solid #D1DCE8; border-radius:4px; }"
        "QPushButton { font:600 14px 'Microsoft YaHei UI'; min-height:32px;"
        " padding:0 12px; border-radius:6px; background:#FFFFFF; color:#174B93; border:1px solid #AAC1DD; }"
        "QPushButton:hover { background:#F0F6FF; border-color:#4987DD; }"
        "QPushButton:pressed { background:#E0EDFF; }"
        "QPushButton:focus { border:2px solid #174B93; padding:0 11px; min-height:30px; }"
        "QPushButton[primaryPromptAction=\"true\"] { background:#216AF0; border-color:#216AF0; color:white; }"
        "QPushButton[primaryPromptAction=\"true\"]:hover { background:#175BD4; border-color:#175BD4; }"
        "QPushButton[primaryPromptAction=\"true\"]:pressed { background:#124BAE; border-color:#124BAE; }"
        "QPushButton[primaryPromptAction=\"true\"]:focus { border-color:#103F95; }"
        "QPushButton:disabled { background:#EFF3F8; border-color:#D1DCE8; color:#778CA2; }"));
}

// Only the body may scroll. Qt's message box owns its grid, its button
// signal wiring and the original strings returned by text()/informativeText().
// Leave those objects in place when a large plain-text message needs a viewport.
inline void fitText(QDialog* dialog, QMessageBox* box, const QSize& screen)
{
    auto* grid = qobject_cast<QGridLayout*>(dialog->layout());
    if (!grid) return;
    const int width = qBound(160, screen.width() - 125, 316);
    const bool details = box && !box->detailedText().isEmpty();
    const int height = qBound(70, screen.height() - (details ? 310 : 190), 360);
    auto* title = dialog->findChild<QLabel*>(box ? "qt_msgbox_label" : "inputFeedbackText");
    auto* info = box ? box->findChild<QLabel*>("qt_msgbox_informativelabel") : nullptr;
    for (auto* label : {title, info}) {
        if (!label || label->text().isEmpty() || label->textFormat() == Qt::RichText
                || (label->textFormat() == Qt::AutoText && Qt::mightBeRichText(label->text()))) continue;
        const int index = grid->indexOf(label);
        if (index < 0) continue;
        label->ensurePolished();
        const auto text = label->text();
        const auto metrics = label->fontMetrics();
        const int limit = info && !info->text().isEmpty() ? height / 2 : height;
        const int needed = metrics.boundingRect(QRect(0,0,width-28,1000000),
            Qt::TextWordWrap | Qt::TextWrapAnywhere | Qt::TextExpandTabs, text).height()+10;
        const QString id = label == title ? "promptTextViewport" : "promptInfoViewport";
        auto* view = dialog->findChild<QPlainTextEdit*>(id);
        if (!view && needed <= limit && metrics.size(Qt::TextExpandTabs,text).width() <= width) continue;
        if (!view) {
            int row, col, rows, cols;
            grid->getItemPosition(index, &row, &col, &rows, &cols);
            view = new QPlainTextEdit(dialog);
            view->setObjectName(id);
            view->setReadOnly(true);
            view->setTabChangesFocus(true);
            view->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
            view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            view->setStyleSheet(QStringLiteral("QPlainTextEdit { color:#1A324C; background:white;"
                " font:normal 14px 'Microsoft YaHei UI'; padding:0; margin:0; border:none; }"));
            view->document()->setDocumentMargin(4);
            label->hide();
            grid->addWidget(view, row, col, rows, cols);
        }
        if (view->toPlainText() != text) view->setPlainText(text);
        view->setMinimumWidth(width);
        view->setFixedHeight(qMin(limit, needed));
        view->show();
    }
}

inline void finish(QDialog* dialog)
{
    auto* box = qobject_cast<QMessageBox*>(dialog);
    if (box) {
        // Paint at the target screen's scale without replacing the QMessageBox
        // icon enum (used by accessibility and result handling).
        auto* icon = box->findChild<QLabel*>("qt_msgboxex_icon_label");
        if (icon && box->icon() != QMessageBox::NoIcon)
            icon->setPixmap(symbol(box->icon(), box->devicePixelRatioF()));
        if (box->buttons().size() == 1) {
            auto* ok = box->button(QMessageBox::Ok);
            if (ok && (ok->text() == QStringLiteral("确定") || ok->text().remove('&') == "OK"))
                ok->setText(QStringLiteral("知道了"));
        }
    }
    if (auto* actions = dialog->findChild<QDialogButtonBox*>()) {
        // Keep short prompts comfortable without forcing QLabel's minimum
        // width. On Qt 5.9 a stylesheet minimum on the text label can turn
        // off automatic wrapping and truncate the first line.
        auto* screen = dialog->windowHandle() ? dialog->windowHandle()->screen() : QGuiApplication::primaryScreen();
        const int available = screen ? screen->availableGeometry().width() : 1024;
        actions->setMinimumWidth(qBound(0, available - 80, 360));
        if (box || dialog->objectName()=="inputFeedback")
            fitText(dialog, box, screen ? screen->availableGeometry().size() : QSize(1024,720));
        for (auto* button : actions->buttons()) {
            const auto role = actions->buttonRole(button);
            const bool primary = role == QDialogButtonBox::AcceptRole || role == QDialogButtonBox::YesRole
                || role == QDialogButtonBox::ApplyRole;
            if (button->property("primaryPromptAction").toBool() != primary) {
                button->setProperty("primaryPromptAction", primary);
                button->style()->unpolish(button);
                button->style()->polish(button);
            }
            button->ensurePolished();
            button->setMinimumWidth(qMax(88, button->fontMetrics().size(Qt::TextShowMnemonic, button->text()).width() + 30));
        }
    }
    if (auto* layout = dialog->layout()) {
        layout->setContentsMargins(20,20,20,18);
        layout->setSpacing(14);
        // QMessageBox already puts a spacer and two gaps between icon and text.
        if (box) {
            if (auto* grid = qobject_cast<QGridLayout*>(layout)) grid->setHorizontalSpacing(4);
        }
    }
}

class Policy final : public QObject {
public:
    explicit Policy(QApplication* app) : QObject(app) { app->installEventFilter(this); }
protected:
    bool eventFilter(QObject* target, QEvent* event) override
    {
        const auto type = event->type();
        if (type != QEvent::Polish && type != QEvent::Show && type != QEvent::ScreenChangeInternal)
            return false;
        auto* dialog = qobject_cast<QDialog*>(target);
        if (dialog && dialog->objectName() == "inputFeedback" && type != QEvent::Polish) {
            if (auto* icon = dialog->findChild<QLabel*>("inputFeedbackIcon"))
                icon->setPixmap(symbol(QMessageBox::Warning, dialog->devicePixelRatioF()));
            finish(dialog);
            return false;
        }
        if (!dialog || !(qobject_cast<QMessageBox*>(dialog) || qobject_cast<QInputDialog*>(dialog)
                        || qobject_cast<QProgressDialog*>(dialog))) return false;
        if (type == QEvent::Polish) prepare(dialog);
        else finish(dialog);
        return false;
    }
};
}

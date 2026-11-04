#include "../contentcatalog.h"
#include "sourceinfodialog.h"

#include <QDialogButtonBox>
#include <QFile>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QShortcut>
#include <QTextBrowser>
#include <QTextCursor>
#include <QVBoxLayout>

namespace {
QString Title(const QString& id)
{
    if (id == "qgthcbdlg") return QStringLiteral("个体户成本包含哪些？");
    if (id == "qgzvslwbcdlg") return QStringLiteral("工资与劳务报酬的差异");
    if (id == "qgzzcdlg") return QStringLiteral("工资收入组成");
    if (id == "djzlcdlg") return QStringLiteral("减资流程");
    if (id == "qgqfhzrjsdlg") return QStringLiteral("混合持股分红汇总");
    return QString();
}
QString MissingResource(const QString& id)
{
    if (id == "qgthcbdlg") return QStringLiteral("seps/gthcb（原版使用 TlsQMovie）");
    if (id == "qgqfhzrjsdlg") return QStringLiteral("seps/gqfhjs（原版使用 TlsQMovie）");
    if (id == "qgzvslwbcdlg") return QStringLiteral(":/new/prefix1/img/gzvslwbc.gif");
    if (id == "qgzzcdlg") return QStringLiteral(":/new/prefix1/img/gzzc.gif");
    if (id == "djzlcdlg") return QStringLiteral("seps/jzlc");
    return QString();
}
}

QString SourceInfoDialog::Html(const QString& sourceId)
{
    QFile file(ContentCatalog::Path("source-info",":/smart-tax/source-info.json"));
    if (!file.open(QIODevice::ReadOnly)) return QStringLiteral("<p>原始说明资源未接入，无法显示正文。</p>");
    const QJsonObject source = QJsonDocument::fromJson(file.readAll()).object().value(sourceId).toObject();
    if (source.isEmpty() || Title(sourceId).isEmpty()) return QStringLiteral("<p>未找到可核验的原始说明。</p>");
    QString html = QStringLiteral("<h2>%1</h2><p>来源：原版 %2。</p>"
        "<p>以下为原版历史说明，尚未逐条核对现行政策；不参与本页计算。</p>")
        .arg(Title(sourceId).toHtmlEscaped(), source.value("source").toString().toHtmlEscaped());
    const QJsonArray entries = source.value("entries").toArray();
    if (entries.isEmpty()) html += QStringLiteral("<p>该原始源码只有动画入口，没有可提取的文字正文。动画资源未随当前工程提供，不据标题编写内容。</p>");
    else for (int i = 0; i < entries.size(); ++i) {
        const QJsonValue value = entries.at(i);
        const QJsonObject entry = value.toObject();
        html += QStringLiteral("<h3>原版提示 %1</h3><p>%2</p>")
            .arg(i + 1).arg(entry.value("text").toString().toHtmlEscaped().replace('\n', "<br>"));
    }
    html += QStringLiteral("<p>原版动画路径：%1。当前资源缺失，未尝试将无扩展名文件当作 GIF 解码。</p>")
        .arg(MissingResource(sourceId).toHtmlEscaped());
    return html;
}

SourceInfoDialog::SourceInfoDialog(const QString& sourceId, QWidget* parent) : QDialog(parent)
{
    setObjectName("sourceInfo_" + sourceId);
    setWindowTitle(Title(sourceId));
    resize(760, 600);
    setStyleSheet(QStringLiteral("QDialog {background:#EDF4FB;color:#163A5F;} QTextBrowser,QLineEdit {background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;} QPushButton {background:#1768B3;color:#FFFFFF;border:1px solid #1768B3;padding:7px 16px;}"));
    auto layout = new QVBoxLayout(this);
    auto searchRow = new QHBoxLayout;
    auto label = new QLabel(QStringLiteral("查找说明"), this);
    m_search = new QLineEdit(this); m_search->setObjectName("sourceInfoSearch");
    m_search->setAccessibleName(QStringLiteral("在原版说明中查找文字"));
    auto next = new QPushButton(QStringLiteral("下一个"), this);
    searchRow->addWidget(label); searchRow->addWidget(m_search, 1); searchRow->addWidget(next);
    layout->addLayout(searchRow);
    m_text = new QTextBrowser(this); m_text->setObjectName("sourceInfoText");
    m_text->setOpenExternalLinks(false); m_text->setHtml(Html(sourceId));
    m_text->setAccessibleName(QStringLiteral("原版历史说明正文"));
    layout->addWidget(m_text, 1);
    auto buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    auto findNext = [this]() {
        if (m_search->text().isEmpty()) return;
        if (!m_text->find(m_search->text())) {
            QTextCursor cursor = m_text->textCursor(); cursor.movePosition(QTextCursor::Start);
            m_text->setTextCursor(cursor); m_text->find(m_search->text());
        }
        m_text->setFocus();
    };
    connect(next, &QPushButton::clicked, this, findNext);
    connect(m_search, &QLineEdit::returnPressed, this, findNext);
    auto shortcut = new QShortcut(QKeySequence::Find, this);
    connect(shortcut, &QShortcut::activated, this, [this] { m_search->setFocus(); });
}

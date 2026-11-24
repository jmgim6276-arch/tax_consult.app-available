#include "contentcatalog.h"
#pragma once
#include "intermediaryrenderer.h"
#include <QDialog>
#include <QLabel>
#include <QMovie>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QTextDocument>
#include <QScrollBar>
#include <QRegularExpression>
#include <QLineEdit>
#include <QFileDialog>
#include <QSaveFile>
#include <QMessageBox>
#include <QPrintDialog>
#include <QPrinter>
#include <QImage>

namespace IntermediaryUi {
inline bool FitResult(QTextBrowser* browser,QString original)
{
    // Keep all original text, including parenthetical explanations and totals.
    original.remove(QRegularExpression(QStringLiteral("font-size\\s*:[^;\"']+;?"),QRegularExpression::CaseInsensitiveOption));
    browser->document()->setDocumentMargin(4);
    browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    bool fits=false;
    for(int size=15;size>=13;--size) {
        browser->setHtml(QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei';font-size:%1px;color:#F7FBFF;}"
            "p{margin:0;line-height:105%;}strong{font-weight:600;}</style></head><body>%2</body></html>").arg(size).arg(original));
        browser->document()->setTextWidth(browser->viewport()->width());
        fits=browser->document()->size().height()<=browser->viewport()->height();
        browser->setProperty("intermediaryFontPixels",size);
        if(fits)break;
    }
    browser->setProperty("intermediaryResultFits",fits);
    browser->verticalScrollBar()->setValue(0);browser->horizontalScrollBar()->setValue(0);
    return fits;
}

class HelpDialog : public QDialog {
public:
    HelpDialog(const QString& topic,const QString& title,QWidget* parent):QDialog(parent)
    {
        setObjectName("intermediaryHelpDialog");setAttribute(Qt::WA_DeleteOnClose);setWindowTitle(title);
        auto root=new QVBoxLayout(this);
        auto image=new QLabel(this);image->setObjectName("intermediaryHelpImage");image->setAlignment(Qt::AlignCenter);
        const QString legacy = QDir(IntermediaryReport::AssetDirectory()).filePath(topic+".gif");
        const QString bundled = QFile::exists(legacy) ? legacy : ":/original-help/"+topic+".gif";
        auto movie=new QMovie(ContentCatalog::Path("animation-intermediary-"+topic,bundled),QByteArray(),this);
        movie->setObjectName("intermediaryHelpMovie");
        const bool ready=movie->isValid();setProperty("animationReady",ready);
        if(ready) {
            movie->jumpToFrame(0);QSize size=movie->currentImage().size();size.scale(QSize(950,560),Qt::KeepAspectRatio);
            movie->setScaledSize(size);image->setFixedSize(size);image->setMovie(movie);
        } else image->setText(QStringLiteral("原版说明资源缺失，请使用完整运行包。"));
        root->addWidget(image);
        auto controls=new QHBoxLayout;
        auto play=new QPushButton(QStringLiteral("播放"),this);play->setObjectName("intermediaryHelpPlay");
        auto restart=new QPushButton(QStringLiteral("从头播放"),this);restart->setObjectName("intermediaryHelpRestart");
        auto next=new QPushButton(QStringLiteral("下一帧"),this);next->setObjectName("intermediaryHelpNext");
        auto close=new QPushButton(QStringLiteral("关闭"),this);
        for(auto button:{play,restart,next}) {button->setEnabled(ready);controls->addWidget(button);}
        controls->addStretch();controls->addWidget(close);root->addLayout(controls);
        connect(play,&QPushButton::clicked,this,[movie,play](){
            if(movie->state()==QMovie::Running){movie->setPaused(true);play->setText(QStringLiteral("播放"));}
            else {movie->start();movie->setPaused(false);play->setText(QStringLiteral("暂停"));}
        });
        connect(restart,&QPushButton::clicked,this,[movie,play](){movie->stop();movie->start();play->setText(QStringLiteral("暂停"));});
        connect(next,&QPushButton::clicked,this,[movie,play](){movie->setPaused(true);movie->jumpToFrame((movie->currentFrameNumber()+1)%qMax(1,movie->frameCount()));play->setText(QStringLiteral("播放"));});
        connect(close,&QPushButton::clicked,this,&QDialog::close);
        adjustSize();setFixedSize(sizeHint());
    }
};

class ReportDialog : public QDialog {
public:
    explicit ReportDialog(QString html,QWidget* parent):QDialog(parent),m_html(std::move(html))
    {
        setObjectName("intermediaryReportDialog");setAttribute(Qt::WA_DeleteOnClose);
        setWindowTitle(QStringLiteral("居间费结果报告"));resize(950,710);
        auto root=new QVBoxLayout(this);root->setContentsMargins(12,10,12,10);
        auto toolbar=new QHBoxLayout;
        auto search=new QLineEdit(this);search->setObjectName("intermediaryReportSearch");
        search->setPlaceholderText(QStringLiteral("搜索报告正文"));search->setMaximumWidth(220);
        toolbar->addWidget(search);
        const auto button=[this,toolbar](const QString& title,const char* id) {
            auto result=new QPushButton(title,this);result->setObjectName(id);toolbar->addWidget(result);return result;
        };
        auto next=button(QStringLiteral("查找下一个"),"intermediaryReportFindNext");
        auto save=button(QStringLiteral("导出 HTML"),"intermediaryReportSave");
        auto print=button(QStringLiteral("打印"),"intermediaryReportPrint");
        auto theme=button(QStringLiteral("高对比度"),"intermediaryReportContrast");
        auto smaller=button(QStringLiteral("A−"),"intermediaryReportSmaller");
        auto larger=button(QStringLiteral("A+"),"intermediaryReportLarger");
        auto full=button(QStringLiteral("全屏"),"intermediaryReportFullscreen");
        auto close=button(QStringLiteral("关闭"),"intermediaryReportClose");
        root->addLayout(toolbar);
        m_browser=new QTextBrowser(this);m_browser->setObjectName("intermediaryReportBody");
        m_browser->setOpenExternalLinks(false);m_browser->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        InstallInlineImages(m_html);
        m_browser->setHtml(m_html);root->addWidget(m_browser,1);
        auto count=new QLabel(QStringLiteral("字数：%1").arg(m_browser->toPlainText().size()),this);
        count->setObjectName("intermediaryReportWordCount");root->addWidget(count,0,Qt::AlignRight);
        const auto find=[this,search](){
            if(search->text().isEmpty())return;
            if(!m_browser->find(search->text())) {
                m_browser->moveCursor(QTextCursor::Start);
                m_browser->find(search->text());
            }
        };
        connect(search,&QLineEdit::returnPressed,this,find);
        connect(next,&QPushButton::clicked,this,find);
        connect(save,&QPushButton::clicked,this,[this](){
            QString path=QFileDialog::getSaveFileName(this,QStringLiteral("导出居间费详细报告"),
                QStringLiteral("居间费结果报告.html"),QStringLiteral("HTML 报告 (*.html)"));
            if(path.isEmpty())return;
            if(!path.endsWith(".html",Qt::CaseInsensitive))path+=".html";
            QSaveFile file(path);const QByteArray bytes=m_html.toUtf8();
            if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit())
                QMessageBox::warning(this,QStringLiteral("导出失败"),QStringLiteral("无法保存报告：")+file.errorString());
        });
        connect(print,&QPushButton::clicked,this,[this](){
            QPrinter printer(QPrinter::HighResolution);QPrintDialog dialog(&printer,this);
            if(dialog.exec()==QDialog::Accepted)m_browser->print(&printer);
        });
        connect(theme,&QPushButton::clicked,this,[this,theme](){
            m_highContrast=!m_highContrast;theme->setText(m_highContrast?QStringLiteral("标准对比度"):QStringLiteral("高对比度"));Refresh();
        });
        connect(smaller,&QPushButton::clicked,this,[this](){m_font=qMax(12,m_font-1);Refresh();});
        connect(larger,&QPushButton::clicked,this,[this](){m_font=qMin(22,m_font+1);Refresh();});
        connect(full,&QPushButton::clicked,this,[this,full](){
            if(isFullScreen()){showNormal();full->setText(QStringLiteral("全屏"));}
            else {showFullScreen();full->setText(QStringLiteral("退出全屏"));}
        });
        connect(close,&QPushButton::clicked,this,&QDialog::close);
    }
private:
    void InstallInlineImages(const QString& html)
    {
        const QRegularExpression image(QStringLiteral("src='(data:image/png;base64,[^']+)'"));
        auto matches=image.globalMatch(html);
        while(matches.hasNext()) {
            const QString source=matches.next().captured(1);
            const QByteArray bytes=QByteArray::fromBase64(source.mid(22).toLatin1());
            const QImage bitmap=QImage::fromData(bytes,"PNG");
            if(!bitmap.isNull())
                m_browser->document()->addResource(QTextDocument::ImageResource,QUrl(source),bitmap);
        }
    }
    void Refresh()
    {
        const int position=m_browser->verticalScrollBar()->value();
        QString html=m_html;
        html.replace(QStringLiteral("font-size:14px;"),QStringLiteral("font-size:%1px;").arg(m_font));
        if(m_highContrast)html.replace(QStringLiteral("</head>"),
            QStringLiteral("<style>body{color:#082A4B;background:#EDF5FF;}h1,h2{color:#064D92;}</style></head>"));
        InstallInlineImages(html);
        m_browser->setHtml(html);m_browser->verticalScrollBar()->setValue(position);
    }
    QString m_html;
    QTextBrowser* m_browser=nullptr;
    int m_font=14;
    bool m_highContrast=false;
};
}

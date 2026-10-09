#include "courseworkspace.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFrame>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QVector>

namespace {
struct Lesson {
    QString title;
    QUrl url;
};

QString CatalogPath(const QString& overridePath)
{
    if (!overridePath.isEmpty()) return overridePath;
    const QString envPath = QString::fromLocal8Bit(qgetenv("SYY_COURSES_PATH"));
    if (!envPath.isEmpty()) return envPath;
    return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("courses.json"));
}

QVector<Lesson> LoadLessons(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return {};
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) return {};
    QVector<Lesson> lessons;
    for (const QJsonValue& value : document.object().value(QStringLiteral("lessons")).toArray()) {
        const QJsonObject item = value.toObject();
        const QString title = item.value(QStringLiteral("title")).toString().trimmed();
        const QUrl url(item.value(QStringLiteral("url")).toString(), QUrl::StrictMode);
        const QString host = url.host().toLower();
        if (title.isEmpty() || !url.isValid() || url.scheme() != QStringLiteral("https") ||
            (host != QStringLiteral("feishu.cn") && !host.endsWith(QStringLiteral(".feishu.cn"))))
            continue;
        lessons.append({title, url});
    }
    return lessons;
}
}

CourseWorkspace::CourseWorkspace(QWidget* parent, const QString& catalogPath) : QWidget(parent)
{
    const QVector<Lesson> lessons = LoadLessons(CatalogPath(catalogPath));
    setObjectName("coursePage");
    setStyleSheet(QStringLiteral(
        "QWidget#coursePage, QWidget#courseContent { background: #EDF4FB; }"
        "QScrollArea#courseScroll { background: #EDF4FB; border: none; }"
        "QFrame#courseHero { background: #164B82; border: none; border-radius: 12px; }"
        "QLabel#courseHeroTitle { color: #FFFFFF; font-size: 27px; font-weight: 700; }"
        "QLabel#courseHeroDetail { color: #E1EDFA; font-size: 14px; }"
        "QLabel#courseSectionTitle { color: #173B60; font-size: 18px; font-weight: 700; }"
        "QLabel#courseSectionCount { color: #52687D; font-size: 13px; }"
        "QFrame#courseLesson, QFrame#courseEmpty { background: #FFFFFF; border: 1px solid #C9D9EB; border-radius: 10px; }"
        "QLabel#courseLessonTitle, QLabel#courseEmptyTitle { color: #173B60; font-size: 17px; font-weight: 700; }"
        "QLabel#courseLessonSource, QLabel#courseEmptyDetail { color: #52687D; font-size: 13px; }"
        "QLabel#courseOpenStatus { color: #A12D33; font-size: 13px; }"
        "QPushButton#courseOpenButton { color: #FFFFFF; background: #1768B3; border: 1px solid #1768B3;"
        " border-radius: 6px; padding: 8px 18px; font-size: 14px; font-weight: 600; }"
        "QPushButton#courseOpenButton:hover { background: #105697; border-color: #105697; }"
        "QPushButton#courseOpenButton:focus { border: 2px solid #0A3A6B; }"));

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea(this);
    scroll->setObjectName("courseScroll");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    root->addWidget(scroll);

    auto* content = new QWidget(scroll);
    content->setObjectName("courseContent");
    scroll->setWidget(content);
    auto* outer = new QHBoxLayout(content);
    outer->setContentsMargins(28, 24, 28, 32);
    outer->addStretch(1);
    auto* column = new QVBoxLayout;
    column->setSpacing(20);
    outer->addLayout(column, 6);
    outer->addStretch(1);

    auto* hero = new QFrame(content);
    hero->setObjectName("courseHero");
    auto* heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 25, 30, 27);
    heroLayout->setSpacing(8);
    auto* heroTitle = new QLabel(QStringLiteral("视频课程"), hero);
    heroTitle->setObjectName("courseHeroTitle");
    auto* heroDetail = new QLabel(lessons.isEmpty()
        ? QStringLiteral("当前还没有可用的课程链接。")
        : QStringLiteral("已接入 %1 节课程。选择课程后将在默认浏览器中打开飞书。").arg(lessons.size()), hero);
    heroDetail->setObjectName("courseHeroDetail");
    heroDetail->setWordWrap(true);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroDetail);
    column->addWidget(hero);

    auto* section = new QHBoxLayout;
    auto* sectionTitle = new QLabel(QStringLiteral("课程目录"), content);
    sectionTitle->setObjectName("courseSectionTitle");
    auto* count = new QLabel(QStringLiteral("共 %1 节").arg(lessons.size()), content);
    count->setObjectName("courseSectionCount");
    section->addWidget(sectionTitle);
    section->addStretch();
    section->addWidget(count);
    column->addLayout(section);

    if (lessons.isEmpty()) {
        auto* empty = new QFrame(content);
        empty->setObjectName("courseEmpty");
        auto* emptyLayout = new QVBoxLayout(empty);
        emptyLayout->setContentsMargins(24, 20, 24, 20);
        auto* title = new QLabel(QStringLiteral("课程尚未接入"), empty);
        title->setObjectName("courseEmptyTitle");
        auto* detail = new QLabel(QStringLiteral("请联系课程维护人员添加可访问的飞书课程链接。"), empty);
        detail->setObjectName("courseEmptyDetail");
        detail->setWordWrap(true);
        emptyLayout->addWidget(title);
        emptyLayout->addWidget(detail);
        column->addWidget(empty);
    }

    for (const Lesson& entry : lessons) {
        auto* lesson = new QFrame(content);
        lesson->setObjectName("courseLesson");
        auto* lessonLayout = new QVBoxLayout(lesson);
        lessonLayout->setContentsMargins(24, 20, 24, 20);
        lessonLayout->setSpacing(12);
        auto* title = new QLabel(entry.title, lesson);
        title->setObjectName("courseLessonTitle");
        title->setWordWrap(true);
        title->setTextInteractionFlags(Qt::TextSelectableByMouse);
        auto* source = new QLabel(QStringLiteral("飞书课程链接 · 可能需要登录有权限的飞书账号"), lesson);
        source->setObjectName("courseLessonSource");
        source->setWordWrap(true);
        auto* actionRow = new QHBoxLayout;
        actionRow->addStretch();
        auto* open = new QPushButton(QStringLiteral("在飞书中打开"), lesson);
        open->setObjectName("courseOpenButton");
        open->setCursor(Qt::PointingHandCursor);
        open->setAccessibleName(QStringLiteral("在飞书中打开：") + entry.title);
        open->setToolTip(QStringLiteral("使用系统默认浏览器打开课程链接"));
        actionRow->addWidget(open);
        lessonLayout->addWidget(title);
        lessonLayout->addWidget(source);
        lessonLayout->addLayout(actionRow);
        column->addWidget(lesson);
        connect(open, &QPushButton::clicked, this, [this, entry]() {
            m_openStatus->hide();
            emit OpenRequested(entry.url);
        });
    }

    m_openStatus = new QLabel(content);
    m_openStatus->setObjectName("courseOpenStatus");
    m_openStatus->setWordWrap(true);
    m_openStatus->hide();
    column->addWidget(m_openStatus);
    column->addStretch();
}

void CourseWorkspace::ShowOpenError()
{
    m_openStatus->setText(QStringLiteral("未能启动浏览器。请检查系统默认浏览器设置后重试。"));
    m_openStatus->show();
}

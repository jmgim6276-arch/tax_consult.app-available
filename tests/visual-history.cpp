#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "dialogs/originalhelp.h"
#include "librarycatalog.h"
#include "externalhelpassets.h"
#include "adaptivewindow.h"
#include "dialogs/socialcontributiondialog.h"
#include <QtWidgets>
#include <QtTest>

namespace {
QJsonObject document(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return {};
    return QJsonDocument::fromJson(file.readAll()).object();
}

bool write(const QString& name, const QJsonValue& data)
{
    const QDir dir(QString::fromLocal8Bit(qgetenv("VISUAL_EVIDENCE")));
    QSaveFile file(dir.filePath(name));
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(data.isObject() ? QJsonDocument(data.toObject()).toJson() : QJsonDocument(data.toArray()).toJson());
    return file.commit();
}

QJsonObject type(const QString& key, const QString& text, const QFont& font, const QColor& color, bool enabled)
{
    const QFontInfo info(font);
    return {{"key",key},{"text",text},{"family",info.family()},{"size",info.pixelSize()},
            {"weight",font.weight()},{"color",color.name()},{"enabled",enabled}};
}

bool validType(const QJsonObject& row)
{
    const QString expected = row["enabled"].toBool() ? "#1768b3" : "#596572";
    return row["family"].toString() == "Microsoft YaHei UI" && row["size"].toInt() == 13
        && row["weight"].toInt() == 63 && row["color"].toString() == expected;
}
}

class VisualHistory : public QObject
{
    Q_OBJECT
private slots:
    void footer()
    {
        const auto inventory = document(QString::fromLocal8Bit(qgetenv("VISUAL_FOOTER_INVENTORY")));
        QCOMPARE(inventory.size(),41);
        MainWindow window;
        window.resize(qEnvironmentVariableIntValue("VISUAL_WIDTH"), qEnvironmentVariableIntValue("VISUAL_HEIGHT"));
        window.show();
        auto* w=window.findChild<SmartTaxWorkspace*>();
        QVERIFY(w);
        for(QWidget* child=w; child && child->parentWidget(); child=child->parentWidget())
            if (auto* stack=qobject_cast<QStackedWidget*>(child->parentWidget())) stack->setCurrentWidget(child);
        QJsonArray rows;
        int errors=0;
        for(const QString& route : inventory.keys()) {
            w->ShowHome();
            QVERIFY2(w->OpenScenario(route),qPrintable(route));
            QTest::qWait(50);
            QJsonArray actual;
            for(auto* button : w->findChildren<QAbstractButton*>()) {
                if(!button->isVisibleTo(w) || button->text().isEmpty()) continue;
                const auto role=button->isEnabled()?QPalette::Active:QPalette::Disabled;
                auto obs=type(button->objectName(),button->text(),button->font(),button->palette().color(role,QPalette::ButtonText),button->isEnabled());
                obs["kind"]="button";
                QStyleOptionButton opt; opt.initFrom(button); opt.rect=button->rect(); opt.text=button->text();
                const auto box=button->style()->subElementRect(QStyle::SE_PushButtonContents,&opt,button);
                int widest=0; for(const auto& line:button->text().split('\n')) widest=qMax(widest,button->fontMetrics().width(line));
                obs["inkWidth"]=widest;obs["availableWidth"]=box.width();
                obs["inkHeight"]=button->fontMetrics().height()*button->text().split('\n').size();obs["availableHeight"]=box.height();
                actual.append(obs);
            }
            for(auto* browser : w->findChildren<QTextBrowser*>("originalHelpFooter")) {
                if(!browser->isVisibleTo(w))continue;
                for(auto block=browser->document()->begin();block.isValid();block=block.next()) {
                    for(auto it=block.begin(); !it.atEnd(); ++it) {
                        const auto fragment=it.fragment(); const auto fmt=fragment.charFormat();
                        if(fmt.anchorHref().isEmpty())continue;
                        auto obs=type(fmt.anchorHref(),fragment.text(),fmt.font().resolve(browser->document()->defaultFont()),fmt.foreground().color(),true);
                        obs["kind"]="anchor";actual.append(obs);
                    }
                }
            }
            for(const auto& expected : inventory[route].toArray()) {
                const auto ref=expected.toArray();
                QJsonObject found;
                for(int i=0;i<actual.size();++i){
                    const auto item=actual.at(i).toObject();
                    if(item["kind"]==ref[0] && item["key"]==ref[1] && item["text"]==ref[2]) {found=item;actual.removeAt(i);break;}
                }
                bool good=!found.isEmpty() && validType(found) && found["enabled"]==ref[3];
                if(found["kind"]=="button")good=good && found["inkHeight"].toInt()<=found["availableHeight"].toInt()
                                                      && found["inkWidth"].toInt()<=found["availableWidth"].toInt();
                found["expected"]=ref;found["route"]=route;found["passed"]=good;
                rows.append(found);if(!good)++errors;
            }
        }
        QVERIFY(write("footers.json",rows));
        QCOMPARE(rows.size(),217);QCOMPARE(errors,0);
    }

    void footerReadability()
    {
        MainWindow window; window.resize(1248,828); window.show();QTest::qWait(100);
        auto* nav=window.findChild<QListWidget*>("moduleList");QVERIFY(nav);
        auto navigate=[&](const QString& id) {
            for(int i=0;i<nav->count();++i)if(nav->item(i)->data(Qt::UserRole).toString()==id) {
                nav->setCurrentRow(i);QApplication::processEvents();return true;
            }
            return false;
        };
        QJsonArray observations;
        for(const auto pair:{qMakePair(QString("financial-statements"),QString("financialParameterNotice")),
                             qMakePair(QString("contract-library"),QString("libraryPageInfo"))}) {
            QVERIFY(navigate(pair.first));
            auto* label=window.findChild<QLabel*>(pair.second);QVERIFY(label);
            const QFontInfo info(label->font());
            const QString color=label->palette().color(QPalette::Active,QPalette::WindowText).name();
            QCOMPARE(info.pixelSize(),13);QCOMPARE(info.weight(),int(QFont::Normal));
            QCOMPARE(color,QString("#596572"));QCOMPARE(label->cursor().shape(),Qt::ArrowCursor);
            observations.append(QJsonObject{{"readOnly",pair.second},{"font",info.pixelSize()},{"weight",info.weight()},{"color",color}});
        }
        QVERIFY(navigate("smart-tax"));
        auto* workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        for(int step=0;step<3;++step) {
            if(step) {
                const bool large=step==1;
                if(!large)window.overrideWindowState(Qt::WindowNoState);
                window.resize(large?QSize(1872,1242):QSize(1248,828));
                QTest::qWait(80);
                if(large)window.overrideWindowState(Qt::WindowMaximized);
                QWindowStateChangeEvent change(large?Qt::WindowNoState:Qt::WindowMaximized);
                QApplication::sendEvent(&window,&change);QTest::qWait(100);
            }
            const int expected=step==1?20:13;
            QCOMPARE(qRound(13*window.property("windowReadabilityFactor").toDouble()),expected);
            for(const QString route:{"annual-planning","capital-reduction","loan-personal","invoice-uplift"}) {
                QVERIFY(workspace->OpenScenario(route));QTest::qWait(30);
                int count=0;
                for(auto* b:workspace->findChildren<QPushButton*>()){
                    if(!b->property("footerReadingLink").toBool() || !b->isVisible() || b->text().isEmpty())continue;
                    QCOMPARE(QFontInfo(b->font()).pixelSize(),expected);++count;
                }
                QVERIFY2(count>0,qPrintable(route));
                observations.append(QJsonObject{{"route",route},{"state",step},{"expectedPixelSize",expected},{"links",count}});
            }
        }
        QVERIFY(write("footer-scale.json",observations));
    }
    void socialFirstOpen()
    {
        AdaptiveWindow::Policy policy(qApp,[](QWidget*){return QRect(4,34,792,562);});
        QList<SocialContributionRules> regions; QString error;
        QVERIFY2(SocialContribution::Load(&regions,&error),qPrintable(error));
        QVERIFY(!regions.isEmpty());
        auto rules=regions.first();
        rules.actualSocialBase=rules.socialMin;
        rules.actualHousingBase=rules.housingMin;
        SocialContributionDialog dlg(rules);
        dlg.show();dlg.activateWindow();QTest::qWait(80);
        QVERIFY(dlg.width()<=792 && dlg.height()<=562);
        auto* scroll=dlg.findChild<QScrollArea*>("socialTableViewport");QVERIFY(scroll);
        const QStringList names={"socialSaveDefault","socialLoadDefault","socialConfirm","socialCancel"};
        QJsonArray rows;
        for(bool end:{false,true}) {
            if(end) {
                scroll->horizontalScrollBar()->setValue(scroll->horizontalScrollBar()->maximum());
                scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
                QApplication::processEvents();
            }
            for(const auto& name:names) {
                auto* b=dlg.findChild<QPushButton*>(name);QVERIFY(b && b->isVisible());
                const QRect rect(b->mapTo(&dlg,QPoint()),b->size());
                QVERIFY(dlg.rect().contains(rect));QCOMPARE(dlg.childAt(rect.center()),static_cast<QWidget*>(b));
                rows.append(QJsonObject{{"id",name},{"end",end},{"x",rect.center().x()},{"y",rect.center().y()}});
            }
            if(!end)QVERIFY(dlg.grab().save(QDir(QString::fromLocal8Bit(qgetenv("VISUAL_EVIDENCE"))).filePath("first-open.png")));
        }
        for(bool reverse:{false,true}) {
            auto* base=dlg.findChild<QLineEdit*>("socialActualBase_0");QVERIFY(base);base->setFocus();
            QSet<QString> seen;
            for(int i=0;i<160 && seen.size()<names.size();++i) {
                QWidget* f=QApplication::focusWidget();
                QTest::keyClick(f?f:&dlg,reverse?Qt::Key_Backtab:Qt::Key_Tab,reverse?Qt::ShiftModifier:Qt::NoModifier);
                QApplication::processEvents();f=QApplication::focusWidget();
                if(f && names.contains(f->objectName()))seen.insert(f->objectName());
            }
            QCOMPARE(seen.size(),4);
        }
        for(bool confirm:{false,true}) {
            SocialContributionDialog interactive(rules);
            interactive.show();interactive.activateWindow();QTest::qWait(30);
            auto* action=interactive.findChild<QPushButton*>(confirm?"socialConfirm":"socialCancel");
            QVERIFY(action && action->isEnabled());
            const QPoint point=action->mapTo(&interactive,action->rect().center());
            QCOMPARE(interactive.childAt(point),static_cast<QWidget*>(action));
            QTimer::singleShot(0,&interactive,[&] {
                if(auto* message=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                    message->done(QMessageBox::Yes);
            });
            QTest::mouseClick(interactive.windowHandle(),Qt::LeftButton,Qt::NoModifier,point);
            QCOMPARE(interactive.result(),confirm?int(QDialog::Accepted):int(QDialog::Rejected));
            rows.append(QJsonObject{{"clicked",action->objectName()},{"result",interactive.result()}});
        }
        QVERIFY(write("social-small.json",rows));
    }
    void documentHotspots()
    {
        QFile f(ExternalHelpAssets::path(":/original-help/catalog.json"));QVERIFY(f.open(QIODevice::ReadOnly));
        const auto topics=QJsonDocument::fromJson(f.readAll()).array();
        LibraryCatalog library;QString error;QVERIFY2(library.Load(&error),qPrintable(error));
        QTemporaryDir copies;QVERIFY(copies.isValid());QJsonArray hits;
        QWidget parent;parent.show();
        QString received;
        OriginalHelp::Install(&parent,[]{return true;},[&](const QString& id,QWidget*){received=id;});
        for(const auto& value:topics){
            const auto item=value.toObject();
            const auto spots=item["spots"].toArray();bool actionable=false;
            for(const auto& spot:spots)if(!spot.toObject()["document"].toString().isEmpty())actionable=true;
            if(!actionable)continue;
            const auto id=item["id"].toString();OriginalHelp::Open(id,&parent);
            auto* dlg=parent.findChild<QDialog*>("originalHelp_"+id);QVERIFY(dlg);
            if(auto* movie=dlg->findChild<QMovie*>("originalHelpMovie")){
                movie->setSpeed(10000);
                while(movie->currentFrameNumber()+1 < movie->frameCount()-1)QVERIFY(movie->jumpToNextFrame());
                QTRY_COMPARE(movie->state(),QMovie::Paused);
                QCOMPARE(movie->currentFrameNumber(),movie->frameCount()-1);
            }
            for(auto* button:dlg->findChildren<QPushButton*>()){
                const auto key=button->property("documentId").toString();if(key.isEmpty())continue;
                QVERIFY(button->isVisible() && button->isEnabled());
                if(auto* scroll=dlg->findChild<QScrollArea*>())scroll->ensureWidgetVisible(button);
                QApplication::processEvents();const QPoint at=button->mapTo(dlg,button->rect().center());
                QCOMPARE(dlg->childAt(at),static_cast<QWidget*>(button));
                QVERIFY(button->width()>=button->fontMetrics().width(button->text()));
                QVERIFY(button->height()>=button->fontMetrics().height());
                received.clear();QTest::mouseClick(dlg->windowHandle(),Qt::LeftButton,Qt::NoModifier,at);QCOMPARE(received,key);
                const auto* entry=library.Find(key);QVERIFY(entry && library.IsAvailable(*entry));
                const auto original=library.FilePath(entry->path);const auto dest=copies.filePath(QString::number(hits.size())+"."+QFileInfo(original).suffix());
                QVERIFY2(LibraryCatalog::SaveCopy(original,dest,&error),qPrintable(error));
                QFile src(original),copy(dest);QVERIFY(src.open(QIODevice::ReadOnly)&&copy.open(QIODevice::ReadOnly));
                const auto bytes=copy.readAll();QVERIFY(!bytes.isEmpty());QVERIFY(src.readAll()==bytes);
                hits.append(QJsonObject{{"topic",id},{"document",key},{"x",at.x()},{"y",at.y()},
                    {"sha256",QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())}});
            }
            dlg->close();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        }
        QVERIFY(write("document-hotspots.json",hits));QCOMPARE(hits.size(),22);
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    app.setApplicationName("ScmVisualRegression");app.setOrganizationName("IsolatedTests");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,QString::fromLocal8Bit(qgetenv("APPDATA")));
    app.setStyle("Fusion");app.setFont(QFont("Microsoft YaHei UI",10));
    QFile style(":/styles/styles.qss");if(!style.open(QIODevice::ReadOnly))return 2;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    VisualHistory suite;return QTest::qExec(&suite,argc,argv);
}
#include "visual-history.moc"

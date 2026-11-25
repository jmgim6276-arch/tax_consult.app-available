#include "smarttaxworkspace.h"
#ifdef CAISHUI_BUSINESS_ENGINE
#include "../cwtjbase.h"
#endif
#include "bonusplanningpanel.h"
#include "salaryraisepanel.h"
#include "dialogs/sourceinfodialog.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include <QApplication>
#include <cstdio>
#include <cstdlib>
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFile>
#include <QDebug>
#include <QHelpEvent>
#include <QJsonDocument>
#include <QMovie>
#include <QMessageBox>
#include <QSet>
#include <QTextBlock>
#include <QToolTip>
#include <QtTest/QTest>

namespace {
void require(bool ok, const QString &reason)
{
    if (!ok) { fprintf(stderr,"%s\n",reason.toUtf8().constData()); std::exit(1); }
}

void settle()
{
    for (int i=0; i<3; ++i) {
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        qApp->processEvents();
    }
}

template<class T> T *control(QWidget *page, const QString &name)
{
    for (auto *w : page->findChildren<T *>(name))
        if (w->isVisible()) return w;
    return nullptr;
}

struct Entry {
    QString key, target, caption, when, original;
};

QStringList richTips(QTextDocument *document)
{
    QStringList tips;
    for (auto block=document->begin(); block.isValid(); block=block.next())
        for (auto it=block.begin(); !it.atEnd(); ++it) {
            const auto fragment=it.fragment();
            if (fragment.text().contains(QChar(0x24D8)))
                tips.append(fragment.charFormat().toolTip());
        }
    return tips;
}

void observe(QWidget *page, const QList<Entry> &entries, QSet<QString> &seen)
{
    settle();
    const auto widgets=page->findChildren<QWidget *>();
    QSet<QString> glyphs;
    for (auto *widget : widgets)
        if (widget->isVisible() && widget->objectName()=="sourceHoverMark")
            glyphs.insert(widget->toolTip());

    for (const auto &entry : entries) {
        if (seen.contains(entry.key)) continue;
        QString original=entry.original;
        if (original.contains("%d")) {
            auto people=control<QLineEdit>(page,"smartTaxInput_people");
            if (!people || people->text().toInt()<2) continue;
            original.replace("%d",people->text());
        }
        for (auto *widget : widgets) {
            if (!widget->isVisible() || (!entry.target.isEmpty() && widget->objectName()!=entry.target)) continue;
            if (!entry.caption.isEmpty()) {
                QString caption=widget->accessibleName();
                if (auto *label=qobject_cast<QLabel *>(widget)) caption=label->text();
                if (auto *button=qobject_cast<QAbstractButton *>(widget)) caption=button->text();
                if (caption!=entry.caption) continue;
            }
            if (widget->toolTip().contains(original) && glyphs.contains(widget->toolTip())) {
                seen.insert(entry.key);
                break;
            }
        }
    }
}

void change(QWidget *page, const QString &condition)
{
    const QString id=condition.section(':',0,0), value=condition.section(':',1);
    if (auto *button=control<QAbstractButton>(page,id)) {
        if ((value=="checked" || value=="unchecked") && button->isChecked()!=(value=="checked")) {
            if (id.contains("Linked") || id=="bonusSalaryFloor_1") QTimer::singleShot(0,[]{
                auto *picker=qobject_cast<QDialog *>(qApp->activeModalWidget());
                if (!picker) return;
                if (picker->objectName()=="socialContributionDialog") {
                    for (const auto *base : {"socialActualBase_0","socialActualBase_1"}) control<QLineEdit>(picker,base)->setText("10000");
                    control<QPushButton>(picker,"socialConfirm")->click();
                } else if (picker->objectName()=="minimumWageDialog") {
                    control<QTableWidget>(picker,"minimumWageRegions")->selectRow(0);
                    control<QPushButton>(picker,"minimumWageConfirm")->click();
                }
                require(!picker->isVisible(),picker->objectName()+" mode selection");
            });
            button->click();
        }
    } else if (auto *combo=control<QComboBox>(page,id)) {
        if (value.startsWith("data=")) combo->setCurrentIndex(combo->findData(value.mid(5).toInt()));
    } else if (auto *edit=control<QLineEdit>(page,id)) {
        if (value=="number>1" || value=="number=1") edit->setText(value=="number=1"?"1":"3");
    }
}

void checkWages(QWidget *page, const QList<Entry> &entries, QSet<QString> &seen)
{
    change(page,"vehicleRental_employee:checked");
    change(page,"vehicleRental_agreement:unchecked");
    auto *open=control<QPushButton>(page,"vehicleRentalWages");
    require(open,"vehicle wage entry");
    for (bool accept : {false,true}) {
        QTimer::singleShot(0,[&] {
            auto *wage=qobject_cast<QDialog *>(qApp->activeModalWidget());
            require(wage && wage->objectName()=="vehicleRentalWageDialog","wage dialog");

            observe(wage,entries,seen);
            auto *social=control<QLineEdit>(wage,"vehicleRentalWage_social");
            auto *fund=control<QLineEdit>(wage,"vehicleRentalWage_fund");
            auto *special=control<QLineEdit>(wage,"vehicleRentalWage_special");
            require(social && fund && special && special->text().toDouble()==0,"outer cancel discarded draft");
            control<QLineEdit>(wage,"vehicleRentalWage_salary")->setText("10000");
            QTimer::singleShot(0,[]{
                auto *picker=qobject_cast<SocialContributionDialog *>(qApp->activeModalWidget());
                require(picker,"social dialog");
                for (const auto *name : {"socialActualBase_0","socialActualBase_1"})
                    control<QLineEdit>(picker,name)->setText("10000");
                control<QPushButton>(picker,"socialConfirm")->click();
                require(!picker->isVisible(),"social confirmation");
            });
            auto *socialAction=control<QPushButton>(wage,"vehicleRentalSocialEstimate");
            require(socialAction,"social button"); socialAction->click();

            require(social->text().toDouble()>0 && fund->text().toDouble()>0,"monthly contribution writeback");
            QTimer::singleShot(0,[]{
                auto *picker=qobject_cast<DeductionItemsDialog *>(qApp->activeModalWidget());
                require(picker,"deduction dialog");
                control<QCheckBox>(picker,"deduction_housing_loan.selected")->setChecked(true);
                QTimer::singleShot(0,[]{
                    auto *review=qobject_cast<QMessageBox *>(qApp->activeModalWidget());
                    require(review,"deduction eligibility prompt");
                    review->button(QMessageBox::Yes)->click();
                });
                control<QPushButton>(picker,"deductionConfirm")->click();
                require(!picker->isVisible(),"deduction confirmation");
            });
            auto *deductionAction=control<QPushButton>(wage,"vehicleRentalDeductionEstimate");
            require(deductionAction,"deduction button"); deductionAction->click();

            require(special->text().toDouble()>0,"monthly deduction writeback");
            auto *buttons=wage->findChild<QDialogButtonBox *>();
            require(buttons,"outer dialog buttons");
            buttons->button(accept?QDialogButtonBox::Ok:QDialogButtonBox::Cancel)->click();
        });
        open->click();

    }
    QTimer::singleShot(0,[&]{
        auto *wage=qobject_cast<QDialog *>(qApp->activeModalWidget());
        auto *special=control<QLineEdit>(wage,"vehicleRentalWage_special");
        require(special && special->text().toDouble()>0,"accepted wage updates calculation input");
        wage->reject();
    });
    open->click();
}

void checkIllustrations(const QString &id, const QJsonArray &entries)
{
    SourceInfoDialog dialog(id);
    dialog.show();
    settle();
    auto *browser=dialog.findChild<QTextBrowser *>("sourceInfoText");
    auto *movie=dialog.findChild<QMovie *>();
    auto *replay=dialog.findChild<QPushButton *>("sourceInfoReplay");
    require(movie && browser,id);
    const bool checkReplay=replay || qApp->arguments().contains("--with-media");
    if (checkReplay) require(replay,id+" missing #154 replay control");
    const auto tips=richTips(browser->document());
    for (const auto &item : entries) {
        const auto row=item.toObject();
        if (row["field"].toString()=="pushButton") {
            if (checkReplay) require(replay->toolTip()==row["text"].toString(),id+" replay tip");
        } else require(tips.contains(row["text"].toString()),id+" "+row["field"].toString());
    }
    if (!checkReplay) return;
    const int frames=movie->frameCount();
    require(frames>1,id+" frame count "+QString::number(frames));
    while (movie->currentFrameNumber()<frames-1)
        require(movie->jumpToNextFrame(),id+" decode next frame");
    require(movie->state()==QMovie::Paused && replay->isVisible(),id+" replay available");
    replay->click();
    require(movie->state()==QMovie::Running && movie->currentFrameNumber()==0 && !replay->isVisible(),id+" replayed frame "+QString::number(movie->currentFrameNumber())+" state "+QString::number(movie->state()));
}
}

int main(int argc,char **argv)
{
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);
    app.setOrganizationName("SourceHoverTest");
    app.setApplicationName("SourceHoverTest");
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    qputenv("SYY_MINIMUM_WAGE_DATA",QFile::encodeName(QFINDTESTDATA("../app/minimum-wage/regions.json")));
    QFile file(":/smart-tax/source-hover.json");
    require(file.open(QIODevice::ReadOnly),"source-hover resource");
    const auto groups=QJsonDocument::fromJson(file.readAll()).object();
    QMap<QString,QList<Entry>> pages;
    QSet<QString> expected, seen;
    int archived=0,held=0,illustrations=0;
    for (auto group=groups.begin(); group!=groups.end(); ++group) {
        const auto source=group.value().toObject();
        const auto rows=source["bindings"].toArray();
        for (const auto &item : rows) {
            const auto row=item.toObject();
            ++archived;
            if (row.contains("hold")) { ++held; continue; }
            if (row["dialog"].toBool()) { ++illustrations; continue; }
            const QString key=group.key()+":"+QString::number(row["line"].toInt());
            const Entry entry{key,row["object"].toString(),row["caption"].toString(),row["when"].toString(),row["text"].toString()};
            expected.insert(key);
            const auto scenarios = row.contains("scenarios") ? row["scenarios"] : source["scenarios"];
            for (const auto &id : scenarios.toArray()) pages[id.toString()].append(entry);
        }
    }
    require(archived==465 && illustrations==31,"original call inventory");
    SmartTaxWorkspace workspace;
    workspace.resize(1360,860);
    workspace.show();
    for (const auto &scenario : SmartTaxEngine::Scenarios()) {
        if (qEnvironmentVariableIsSet("HOVER_TRACE")) fprintf(stderr,"%s\n",scenario.id.toUtf8().constData());
        require(workspace.OpenScenario(scenario.id),scenario.id);
        const auto entries=pages.value(scenario.id);
        observe(&workspace,entries,seen);
        if (scenario.id=="labor-payments") {
            auto *gross=control<QLineEdit>(&workspace,"personalInvoiceInput_1_gross");
            auto *count=control<QLineEdit>(&workspace,"personalInvoiceInput_1_payments");
            auto *action=control<QPushButton>(&workspace,"personalInvoiceCalculate_1");
            auto *result=control<QTextBrowser>(&workspace,"personalInvoiceResult_1");
            require(gross && count && action && result,"labor payment controls");
            gross->setText("10000"); count->setText("2"); action->click();
            QElapsedTimer timeout; timeout.start();
            while (timeout.elapsed()<5000 && !richTips(result->document()).contains(QStringLiteral("单次不含税金额"))) QTest::qWait(10);
            require(richTips(result->document()).contains(QStringLiteral("单次不含税金额")),"per-payment result hover");
        }
        if (scenario.id=="vehicle-rental") checkWages(&workspace,entries,seen);
        if (scenario.id=="property-sale") {
            auto *open=control<QPushButton>(&workspace,"smartTaxExtraFields");
            require(open,"sale extras entry");
            QTimer::singleShot(0,[&] {
                auto *extras=qobject_cast<QDialog *>(qApp->activeModalWidget());
                require(extras,"sale extras dialog");
                observe(extras,entries,seen);
                extras->reject();
            });
            open->click();
        }
        if (auto gross=control<QLineEdit>(&workspace,"vehicle_0_gross")) gross->setText("6000000");
        if (auto payment=control<QComboBox>(&workspace,"smartTaxInput_payment")) {
            for (int i=0;i<payment->count();++i) {
                payment->setCurrentIndex(i);
                observe(&workspace,entries,seen);
            }
        }
        QStringList modes;
        for (const auto &entry : entries)
            if (!entry.when.isEmpty() && !modes.contains(entry.when)) modes.append(entry.when);
        for (const auto &mode : modes) {
            for (const auto &condition : mode.split('&')) change(&workspace,condition);
            observe(&workspace,entries,seen);
        }
        if (scenario.id=="boss-income") {
            auto people=control<QLineEdit>(&workspace,"smartTaxInput_people");
            auto social=control<QLineEdit>(&workspace,"smartTaxInput_social");
            require(people && social,"boss-income inputs");
            people->setText("3"); settle();
            const auto plural=social->toolTip();
            require(plural.contains("3") && !plural.contains("%d"),"formatted count");
            people->setText("1"); settle();
            require(social->toolTip()!=plural,"singular mode restores tooltip");
            QWidget *target=nullptr;
            for (auto *mark : workspace.findChildren<QWidget *>("sourceHoverMark"))
                if (mark->isVisible() && mark->toolTip()==social->toolTip()) target=mark;
            require(target,"hover target");
            QHelpEvent hover(QEvent::ToolTip,target->rect().center(),target->mapToGlobal(target->rect().center()));
            qApp->sendEvent(target,&hover);
            require(QToolTip::text()==social->toolTip(),"native icon hover event");
            QToolTip::hideText();
        }
    }
    const auto missing=expected-seen;
    for (const auto &key : missing) qWarning().noquote()<<"Missing original hover"<<key;
    for (const auto *id : {"qgthcbdlg","qgqfhzrjsdlg","qgzvslwbcdlg","qgzzcdlg"})
        checkIllustrations(id,groups[id].toObject()["bindings"].toArray());
    QTextDocument bonus,raise;
    bonus.setHtml(BonusPlanningPanel::Preview("<p>10000</p>"));
    raise.setHtml(SalaryRaisePanel::PreviewHtml("<p>10000</p>"));
    const QString salaryTip=QStringLiteral("工资部分应纳税所得额，注意有可能出现负数");
    require(richTips(&bonus).contains(salaryTip) && richTips(&raise).contains(salaryTip),"salary calculation notes");
    require(richTips(&bonus).contains(QStringLiteral("年终奖应纳税所得额，不可能为负数")),"bonus calculation note");
#ifdef CAISHUI_BUSINESS_ENGINE
    const std::vector<QStringList> metrics{{QStringLiteral("指标"),QStringLiteral("值")},{QStringLiteral("流动比率"),"1.20"},{QStringLiteral("资产负债率"),"35%"},{QStringLiteral("速动比率"),"0.80"}};
    for (const auto &caption : {QStringLiteral("关键财务指标"),QStringLiteral("指标数据说明")}) {
        QString html;
        for (const auto &line : CWTJ_Base::GetTableHtml(caption,metrics,{},etheme_ppt_commercial)) html+=line;
        QTextDocument report; report.setHtml(html);
        const auto tips=richTips(&report);
        require(tips.size()==2 && tips.contains(QStringLiteral("流动比率：流动资产÷流动负债")) && tips.contains(QStringLiteral("资产负债率：总负债÷总资产×100%")),caption+" financial ratio hover");
    }
#endif
    qInfo()<<"Native widget bindings"<<seen.size()<<"/"<<expected.size()<<"illustration definitions"<<illustrations-4<<"held source calls"<<held;
    if (app.arguments().contains("--with-media")) qInfo()<<"4/4 replay controls verified";
    return missing.isEmpty()?0:1;
}

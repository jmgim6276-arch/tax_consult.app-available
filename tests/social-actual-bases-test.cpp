#include "socialcontribution.h"
#include "contentcatalog.h"
#include <QDir>
#include <QtTest>
#include <limits>
#include "dialogs/socialcontributiondialog.h"
#include "adaptivewindow.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QLineEdit>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QSettings>
#include <QTimer>
#include <QScrollBar>

class SocialActualBasesTest : public QObject
{
    Q_OBJECT
    SocialContributionRules Rules() const {
        SocialContributionRules r;
        r.regionId="synthetic";r.regionName="Synthetic reference";r.version=1;
        r.reviewStatus=QString::fromUtf8("已复核");
        r.socialMin=1000;r.socialMax=10000;r.housingMin=500;r.housingMax=5000;
        r.rates[0].employeeApplicable=true;r.rates[0].employee=8;
        r.rates[0].employerApplicable=true;r.rates[0].employer=16;
        r.rates[5].employeeApplicable=true;r.rates[5].employee=5;
        r.rates[5].employerApplicable=true;r.rates[5].employer=5;
        return r;
    }
    void Answer(int answer) {
        QTimer::singleShot(50,[answer]{
            auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if(box && box->button(static_cast<QMessageBox::StandardButton>(answer)))box->button(static_cast<QMessageBox::StandardButton>(answer))->click();
        });
    }
private slots:
    void totalLabelsRemainVisible() {
        const QFont previous=QApplication::font();
        struct RestoreFont {QFont font;~RestoreFont(){QApplication::setFont(font);}} restore{previous};
        QApplication::setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        const auto oldData=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        struct RestoreData {QByteArray value;~RestoreData(){qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restoreData{oldData};
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        QList<SocialContributionRules> rows;QString error;QVERIFY(SocialContribution::Load(&rows,&error));
        SocialContributionDialog dialog{rows.last()};dialog.show();QTest::qWait(50);
        QVERIFY(dialog.findChild<QPushButton*>("socialConfirm")->isEnabled());
        const QStringList texts={QStringLiteral("个人社保合计"),QStringLiteral("个人公积金合计"),QStringLiteral("单位合计")};
        const auto labels=dialog.findChildren<QLabel*>();
        for(int i=0;i<texts.size();++i) {
            QLabel* label=nullptr;for(auto* candidate:labels)if(candidate->text()==texts[i])label=candidate;
            QVERIFY(label);auto* amount=dialog.findChild<QLineEdit*>("socialTotal_"+QString::number(i));QVERIFY(amount);
            const int required=label->fontMetrics().boundingRect(label->text()).width();
            qInfo()<<texts[i]<<"required"<<required<<"available"<<label->contentsRect().width();
            const QString capture=QString::fromLocal8Bit(qgetenv("SYY_SOCIAL_CAPTURE_DIR"));
            if(!capture.isEmpty())QVERIFY(dialog.grab().save(capture+"/totals.png"));
            QVERIFY2(label->contentsRect().width()>=required,qPrintable(texts[i]+" clipped"));
            const QRect labelRect(label->mapTo(&dialog,QPoint()),label->size());
            const QRect amountRect(amount->mapTo(&dialog,QPoint()),amount->size());
            QVERIFY(!amount->text().isEmpty());
            QVERIFY(label->parentWidget()->contentsRect().contains(label->geometry()));
            QVERIFY(amount->parentWidget()->contentsRect().contains(amount->geometry()));
            QVERIFY(!labelRect.intersects(amountRect));
            QVERIFY(dialog.rect().contains(labelRect));QVERIFY(dialog.rect().contains(amountRect));
        }
    }
    void bundledDefaultsAndOriginalRates() {
        const auto old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        struct Restore {QByteArray value;~Restore(){qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restore{old};
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        auto& state=ContentCatalog::Current();
        struct RestoreDate { QDate& current; QDate old; ~RestoreDate(){current=old;} } date{state.selectedOn,state.selectedOn};
        state.selectedOn=QDate(2026,12,15);
        QList<SocialContributionRules> rows;QString error;QVERIFY2(SocialContribution::Load(&rows,&error),qPrintable(error));
        const double expected[][2]={{7546,2740},{7270,2540},{5521,2680},{5521,2700},{4552,2400},{5025,2660},{5025,5025},{5122,2660},{5180,2510},{4076,2380},{4244,2150},{4526,2200},{5246,2070},{5058,2380},{4533,2230},{4488.9,2230},{4623,2270},{5025,2660},{5122,2660},{4354,2320},{4579,2195},{3990,2600},{4573,2400},{3912,2350},{5333,2080},{5023,2350},{4552,2400},{4106,2200},{5521,2680},{4204.8,2200},{4952.4,2250},{4553,2330},{4699,2330},{4426.05,2130},{4403,2270},{7172.4,2360},{4737,2376},{4579,2270}};
        QCOMPARE(rows.size(),38);
        const QSet<int> verifiedSocial{1,2,5,11,20,23,24,27,28,32,36};
        const QSet<int> verifiedHousing{2,5,6};
        for(int i=0;i<38;++i) {
            QVERIFY(rows[i].hasPlanningDefaults);QVERIFY(rows[i].ReadyToCalculate());
            QCOMPARE(rows[i].socialReferenceKnown,verifiedSocial.contains(i+1));
            QCOMPARE(rows[i].housingReferenceKnown,verifiedHousing.contains(i+1));
            QCOMPARE(rows[i].actualSocialBase,expected[i][0]);QCOMPARE(rows[i].actualHousingBase,expected[i][1]);
            SocialContributionDialog dialog{rows[i]};
            QVERIFY(dialog.findChildren<QComboBox*>().isEmpty());
            QCOMPARE(dialog.findChild<QLineEdit*>("socialActualBase_0")->text().toDouble(),expected[i][0]);
            QCOMPARE(dialog.findChild<QLineEdit*>("socialActualBase_1")->text().toDouble(),expected[i][1]);
            QVERIFY(dialog.findChild<QPushButton*>("socialConfirm")->isEnabled());
        }
        auto other=rows.last();const auto result=SocialContribution::Calculate(other,999999);
        QCOMPARE(result.socialBaseCents,qint64(457900));QCOMPARE(result.housingBaseCents,qint64(227000));
        const QString capture=QString::fromLocal8Bit(qgetenv("SYY_SOCIAL_CAPTURE_DIR"));
        if(!capture.isEmpty()) {SocialContributionDialog shown{other};shown.show();QTest::qWait(100);QVERIFY(shown.grab().save(capture+"/other-restored.png"));}
        state.selectedOn=QDate(2027,1,1);
        QVERIFY2(SocialContribution::Load(&rows,&error),qPrintable(error));
        for(const auto& entry:rows) {
            QVERIFY(!entry.socialReferenceKnown && !entry.housingReferenceKnown);
            QVERIFY(entry.hasPlanningDefaults && entry.ReadyToCalculate());
        }
    }
    void cachedPolicyKeepsShippedDefaultsAndWithdrawal() {
        const auto previous=ContentCatalog::Current();const auto old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        struct Restore {ContentCatalog::Snapshot state;QByteArray value;~Restore(){ContentCatalog::Current()=state;qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restore{previous,old};
        QFile source(QFINDTESTDATA("../app/assets/social-contribution/regions.json"));QVERIFY(source.open(QIODevice::ReadOnly));const auto bytes=source.readAll();
        const QString bundled=QCoreApplication::applicationDirPath()+"/social-contribution/regions.json";
        QVERIFY(!QFile::exists(bundled));QVERIFY(QDir().mkpath(QFileInfo(bundled).absolutePath()));
        struct Cleanup {QString path;~Cleanup(){QFile::remove(path);}} cleanup{bundled};
        QFile local(bundled);QVERIFY(local.open(QIODevice::WriteOnly));local.write(bytes);local.close();
        auto root=QJsonDocument::fromJson(bytes).object();auto rows=root["regions"].toArray();
        for(int i=0;i<rows.size();++i){auto row=rows[i].toObject();row.remove("planning_defaults");rows[i]=row;}root["regions"]=rows;
        QTemporaryDir cache;QVERIFY(cache.isValid());const auto payload=QJsonDocument(root).toJson();
        const auto sha=QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex());
        QFile cached(cache.filePath(sha));QVERIFY(cached.open(QIODevice::WriteOnly));cached.write(payload);cached.close();
        ContentCatalog::Reset();auto& state=ContentCatalog::Current();state.directory=cache.path();state.allowBundledFallback=false;
        state.entries["social-contribution"]=QJsonObject{{"state","published"},{"sha256",sha},{"bytes",payload.size()}};
        qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");QList<SocialContributionRules> loaded;QString error;
        QVERIFY2(SocialContribution::Load(&loaded,&error),qPrintable(error));QCOMPARE(loaded.last().actualSocialBase,4579.0);QVERIFY(loaded.last().ReadyToCalculate());
        const auto selected=loaded.last();
        // Changing the bundled defaults must invalidate an already selected snapshot.
        auto localRoot=QJsonDocument::fromJson(bytes).object();auto localRows=localRoot["regions"].toArray();auto last=localRows.last().toObject();
        auto defaults=last["planning_defaults"].toObject();defaults["social_base"]=4580;last["planning_defaults"]=defaults;localRows[37]=last;localRoot["regions"]=localRows;
        QVERIFY(local.open(QIODevice::WriteOnly|QIODevice::Truncate));local.write(QJsonDocument(localRoot).toJson());local.close();
        QVERIFY(!SocialContribution::IsCurrent(selected,&error));
        state.entries["social-contribution"]["state"]="withdrawn";
        QVERIFY(!SocialContribution::Load(&loaded,&error));QVERIFY(loaded.isEmpty());
    }
    void dialogRoundTripAndCancellation() {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        QJsonArray regions;
        for(int n=0;n<38;++n) {
            QJsonObject rates;
            const auto r=Rules();
            for(int i=0;i<7;++i)rates.insert(SocialContribution::ItemKey(i),QJsonObject{
                {"employee",r.rates[i].employeeApplicable?QJsonValue(r.rates[i].employee):QJsonValue()},
                {"employer",r.rates[i].employerApplicable?QJsonValue(r.rates[i].employer):QJsonValue()}});
            regions.append(QJsonObject{{"id",QString::number(n)},{"name",QString("Synthetic %1").arg(n)},
                {"version",1},{"review_status",QString::fromUtf8("已复核")},
                {"bases",QJsonObject{{"social",QJsonObject{{"min",1000},{"max",10000}}},
                                     {"housing",QJsonObject{{"min",500},{"max",5000}}}}},
                {"rates_percent",rates}});
        }
        QFile file(directory.filePath("regions.json"));QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(QJsonObject{{"schema_version",1},{"regions",regions}}).toJson());file.close();
        const QByteArray old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(file.fileName()));
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,directory.path());
        SocialContributionDialog dialog{SocialContributionRules()};dialog.show();
        auto* social=dialog.findChild<QLineEdit*>("socialActualBase_0");
        auto* housing=dialog.findChild<QLineEdit*>("socialActualBase_1");
        QVERIFY(social && housing);
        social->setText("4321.09");housing->setText("2345.67");
        QCOMPARE(dialog.findChild<QLineEdit*>("socialTotal_0")->text(),QString("345.69"));
        dialog.findChild<QPushButton*>("socialSaveDefault")->click();
        social->setText("9999");
        Answer(QMessageBox::Yes);dialog.findChild<QPushButton*>("socialLoadDefault")->click();
        QCOMPARE(social->text(),QString("4321.09"));QCOMPARE(housing->text(),QString("2345.67"));
        Answer(QMessageBox::No);dialog.findChild<QPushButton*>("socialRegion_1")->click();
        QCOMPARE(dialog.Selection().regionId,QString("0"));QCOMPARE(social->text(),QString("4321.09"));
        social->clear();QVERIFY(!dialog.findChild<QPushButton*>("socialConfirm")->isEnabled());
        QVERIFY(dialog.findChild<QLineEdit*>("socialTotal_0")->text().isEmpty());
        social->setText("999.99");
        Answer(QMessageBox::No);dialog.findChild<QPushButton*>("socialConfirm")->click();
        QVERIFY(dialog.isVisible());
        social->setText("4321.09");dialog.findChild<QPushButton*>("socialConfirm")->click();
        QCOMPARE(dialog.result(),int(QDialog::Accepted));
        const auto accepted=dialog.Selection();
        QCOMPARE(SocialContribution::Calculate(accepted,999999).socialBaseCents,qint64(432109));
        SocialContributionDialog reopen{accepted};
        QCOMPARE(reopen.findChild<QLineEdit*>("socialActualBase_0")->text(),QString("4321.09"));
        reopen.findChild<QLineEdit*>("socialActualBase_0")->setText("7777");
        reopen.findChild<QPushButton*>("socialCancel")->click();
        QCOMPARE(reopen.result(),int(QDialog::Rejected));QCOMPARE(accepted.actualSocialBase,4321.09);
        // Model the 3840x2160 desktop's logical work area at both requested scales.
        for(int scale:{150,300}) {
            const QRect area(0,0,384000/scale,216000/scale-50);
            AdaptiveWindow::Policy policy(qApp,[area](QWidget*){return area;});
            SocialContributionDialog fitted{accepted};fitted.show();QTest::qWait(20);
            QVERIFY(fitted.width()<=area.width());QVERIFY(fitted.height()<=area.height());
            auto* scroll=fitted.findChild<QScrollArea*>("socialTableViewport");
            QVERIFY(scroll);
            for (bool atEnd : {false,true}) {
                if (atEnd) {
                    scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
                    scroll->horizontalScrollBar()->setValue(scroll->horizontalScrollBar()->maximum());
                }
                for (const auto name : {"socialSaveDefault","socialLoadDefault","socialConfirm","socialCancel"}) {
                    auto* action=fitted.findChild<QPushButton*>(name);
                    QVERIFY(action && action->isVisible());
                    const QRect bounds(action->mapTo(&fitted,QPoint()),action->size());
                    QVERIFY(fitted.rect().contains(bounds));
                    QCOMPARE(fitted.childAt(bounds.center()),static_cast<QWidget*>(action));
                }
            }
            const QString output=QString::fromLocal8Bit(qgetenv("SYY_SOCIAL_CAPTURE_DIR"));
            if(!output.isEmpty())QVERIFY(fitted.grab().save(output+QString("/social-%1.png").arg(scale)));
        }
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",old);
    }
    void pendingReferencesRequireExplicitInputs() {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        QJsonObject rates;
        for(int i=0;i<7;++i)rates.insert(SocialContribution::ItemKey(i),QJsonObject{{"employee",0},{"employer",QJsonValue()}});
        QJsonObject row{{"id","pending"},{"name",QString::fromUtf8("待核实地区")},{"version",1},
            {"review_status",QString::fromUtf8("待核实适用期")},
            {"bases",QJsonObject{{"social",QJsonObject{{"min",1000},{"max",10000}}},{"housing",QJsonObject{{"min",500},{"max",5000}}}}},
            {"rates_percent",rates}};
        QFile file(directory.filePath("pending.json"));QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(QJsonObject{{"schema_version",1},{"regions",QJsonArray{row}}}).toJson());file.close();
        const QByteArray old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(file.fileName()));
        QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,directory.path());
        QList<SocialContributionRules> loaded;QString error;QVERIFY(SocialContribution::Load(&loaded,&error));
        QVERIFY(loaded[0].IsValid());QVERIFY(!loaded[0].ReadyToCalculate());QVERIFY(!SocialContribution::Calculate(loaded[0],5000).valid);
        QVERIFY(!SocialContribution::IsCurrent(loaded[0],&error));QVERIFY(!error.isEmpty());
        SocialContributionDialog dialog{SocialContributionRules()};dialog.show();
        auto* social=dialog.findChild<QLineEdit*>("socialActualBase_0");auto* housing=dialog.findChild<QLineEdit*>("socialActualBase_1");
        auto* confirm=dialog.findChild<QPushButton*>("socialConfirm");
        QVERIFY(social->text().isEmpty());QVERIFY(housing->text().isEmpty());QVERIFY(!confirm->isEnabled());
        social->setText("4321.09");housing->setText("0");QVERIFY(!confirm->isEnabled());
        QVERIFY(dialog.findChildren<QComboBox*>().isEmpty());
        for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
            auto* rate=dialog.findChild<QDoubleSpinBox*>(QString("socialRate_%1_%2").arg(i).arg(side));
            QVERIFY(!rate->isHidden());rate->setValue(1);
            if(side==1)rate->setValue(0);
        }
        QVERIFY(confirm->isEnabled());
        QVERIFY(dialog.Selection().rates[0].employerApplicable);
        QCOMPARE(dialog.Selection().rates[0].employer,0.0);
        // Unknown historical input is still refused. Only the explicitly
        // confirmed planning defaults may restore the original numeric rates.
        row["planning_defaults"]=QJsonObject{{"kind","user_confirmed_reference_20261117"},
            {"rates_basis","restore_0.4.8.1112"},{"social_base",4579},{"housing_base",2270}};
        QVERIFY(file.open(QIODevice::WriteOnly|QIODevice::Truncate));
        file.write(QJsonDocument(QJsonObject{{"schema_version",1},{"regions",QJsonArray{row}}}).toJson());file.close();
        SocialContributionDialog approved{SocialContributionRules()};approved.show();
        QVERIFY(approved.findChildren<QComboBox*>().isEmpty());
        QCOMPARE(approved.findChild<QLineEdit*>("socialActualBase_0")->text(),QString("4579.00"));
        QCOMPARE(approved.findChild<QLineEdit*>("socialActualBase_1")->text(),QString("2270.00"));
        auto* rate=approved.findChild<QDoubleSpinBox*>("socialRate_0_0");
        QCOMPARE(rate->minimum(),0.0);QCOMPARE(rate->width(),67);
        QCOMPARE(approved.findChild<QLineEdit*>("socialAmount_0_0")->width(),100);
        rate->setValue(8);
        QCOMPARE(approved.findChild<QLineEdit*>("socialTotal_0")->text(),QString("366.32"));
        QVERIFY(approved.findChild<QPushButton*>("socialConfirm")->isEnabled());
        QVERIFY(!approved.findChild<QDoubleSpinBox*>("socialRate_0_1")->isVisible());
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",old);
    }
    void pendingSchema2RegionCanEnterOriginalNumericRates() {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        QJsonObject components;
        for(const auto& key:{"social_base","housing_base"})components[key]=QJsonObject{{"state","pending"},{"min",QJsonValue()},{"max",QJsonValue()}};
        for(int i=0;i<7;++i)for(const auto& side:{"employee","employer"})
            components[SocialContribution::ItemKey(i)+"_"+side]=QJsonObject{{"state","pending"},{"percent",QJsonValue()}};
        QJsonObject row{{"id","new-schema2-region"},{"name","New synthetic region"},{"version",1},
            {"review_status",QString::fromUtf8("待核实适用期")},{"scope","Synthetic only"},{"components",components}};
        QFile file(directory.filePath("regions.json"));QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(QJsonObject{{"schema_version",2},{"regions",QJsonArray{row}}}).toJson());file.close();
        const auto old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        struct Restore{QByteArray value;~Restore(){qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restore{old};
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(file.fileName()));
        SocialContributionDialog dialog{SocialContributionRules()};dialog.show();
        dialog.findChild<QLineEdit*>("socialActualBase_0")->setText("5000");
        dialog.findChild<QLineEdit*>("socialActualBase_1")->setText("2000");
        auto* confirm=dialog.findChild<QPushButton*>("socialConfirm");QVERIFY(!confirm->isEnabled());
        for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
            auto* rate=dialog.findChild<QDoubleSpinBox*>(QString("socialRate_%1_%2").arg(i).arg(side));
            QVERIFY(!rate->isHidden());QVERIFY(rate->findChild<QLineEdit*>()->text().trimmed().isEmpty());
            if(i!=0 || side!=0)rate->setValue(1);
        }
        QVERIFY(!confirm->isEnabled());
        auto* zero=dialog.findChild<QDoubleSpinBox*>("socialRate_0_0");
        zero->findChild<QLineEdit*>()->setText("0.00");QMetaObject::invokeMethod(zero,"editingFinished",Qt::DirectConnection);
        QVERIFY(confirm->isEnabled());QVERIFY(dialog.Selection().rates[0].employeeKnown);
        QVERIFY(dialog.Selection().rates[0].employeeApplicable);QCOMPARE(dialog.Selection().rates[0].employee,0.0);
        confirm->click();QCOMPARE(dialog.result(),int(QDialog::Accepted));
    }
    void legacyReferenceBehavior() {
        const auto r=Rules();
        QCOMPARE(SocialContribution::Calculate(r,0).socialBaseCents,qint64(100000));
        QCOMPARE(SocialContribution::Calculate(r,1000).socialBaseCents,qint64(100000));
        QCOMPARE(SocialContribution::Calculate(r,1000.01).socialBaseCents,qint64(100001));
        QCOMPARE(SocialContribution::Calculate(r,20000).socialBaseCents,qint64(1000000));
    }
    void largeLegacySalaryStillUsesReferenceMaximum() {
        for(double salary:{1000000.01,1000000000.0,std::numeric_limits<double>::max()}) {
            const auto a=SocialContribution::Calculate(Rules(),salary);
            QVERIFY(a.valid);QCOMPARE(a.socialBaseCents,qint64(1000000));
            QCOMPARE(a.housingBaseCents,qint64(500000));QCOMPARE(a.employeeSocial,qint64(80000));
        }
    }
    void actualBasesSurviveSalaryRecalculation() {
        auto r=Rules();r.useActualBases=true;r.actualSocialBase=4321.09;r.actualHousingBase=2345.67;
        for(double salary:{0.0,1000.0,999999.0}) {
            const auto result=SocialContribution::Calculate(r,salary);
            QVERIFY(result.valid);QCOMPARE(result.socialBaseCents,qint64(432109));
            QCOMPARE(result.housingBaseCents,qint64(234567));
            QCOMPARE(result.employeeSocial,qint64(34569));
            QCOMPARE(result.employeeHousing,qint64(11728));
            QCOMPARE(result.employerTotal,qint64(80865));
        }
        QCOMPARE(r.socialMin,1000.0);QCOMPARE(r.housingMax,5000.0);
    }
    void explicitOutsideReferenceIsNotClamped() {
        auto r=Rules();r.useActualBases=true;r.actualSocialBase=999.99;r.actualHousingBase=5000.01;
        auto a=SocialContribution::Calculate(r,9000);
        QVERIFY(a.valid);QCOMPARE(a.socialBaseCents,qint64(99999));QCOMPARE(a.housingBaseCents,qint64(500001));
        r.actualSocialBase=0;r.actualHousingBase=0;
        a=SocialContribution::Calculate(r,9000);QVERIFY(a.valid);QCOMPARE(a.employeeSocial,qint64(0));
    }
    void rejectInvalidMoneyBeforeIntegerConversion() {
        for(double bad:{-0.01,0.001,1000000.01,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}) {
            auto r=Rules();r.useActualBases=true;r.actualSocialBase=bad;r.actualHousingBase=500;
            QVERIFY(!r.IsValid());QVERIFY(!SocialContribution::Calculate(r,0).valid);
            r=Rules();r.socialMax=bad;QVERIFY(!r.IsValid());
            QVERIFY(!SocialContribution::Calculate(r,0).valid);
        }
    }
    void roundingAndRateBoundaries() {
        auto r=Rules();r.useActualBases=true;r.actualSocialBase=0.01;r.actualHousingBase=1;
        r.rates[0].employee=50;r.rates[0].employer=100;
        auto a=SocialContribution::Calculate(r,0);QVERIFY(a.valid);
        QCOMPARE(a.employeeSocial,qint64(1));QCOMPARE(a.employer[0],qint64(1));
        r.rates[0].employee=0;QCOMPARE(SocialContribution::Calculate(r,0).employeeSocial,qint64(0));
        r.rates[0].employee=100.01;QVERIFY(!SocialContribution::Calculate(r,0).valid);
        r=Rules();r.rates[0].employee=0.001;QVERIFY(!r.IsValid());
    }
};
int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication application(argc,argv);
    SocialActualBasesTest test;
    return QTest::qExec(&test,argc,argv);
}
#include "social-actual-bases-test.moc"

#include "socialcontribution.h"
#include <QtTest>
#include <limits>
#include "dialogs/socialcontributiondialog.h"
#include "adaptivewindow.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QLineEdit>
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
            auto* scroll=fitted.findChild<QScrollArea*>("adaptiveDialogViewport");
            if(scroll)scroll->ensureWidgetVisible(fitted.findChild<QPushButton*>("socialConfirm"));
            QVERIFY(fitted.findChild<QPushButton*>("socialConfirm")->isVisible());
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
        for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
            auto* state=dialog.findChild<QComboBox*>(QString("socialRateState_%1_%2").arg(i).arg(side));
            QCOMPARE(state->currentIndex(),0);state->setCurrentIndex(2);
        }
        QVERIFY(confirm->isEnabled());
        auto* state=dialog.findChild<QComboBox*>("socialRateState_0_0");state->setCurrentIndex(1);
        QVERIFY(!confirm->isEnabled());
        auto* rate=dialog.findChild<QDoubleSpinBox*>("socialRate_0_0");rate->setValue(0);
        QVERIFY(confirm->isEnabled());QVERIFY(dialog.Selection().rates[0].employeeApplicable);
        QCOMPARE(dialog.findChild<QLineEdit*>("socialTotal_0")->text(),QString("0.00"));
        rate->setValue(8);QCOMPARE(dialog.findChild<QLineEdit*>("socialTotal_0")->text(),QString("345.69"));
        dialog.findChild<QPushButton*>("socialSaveDefault")->click();state->setCurrentIndex(0);
        QVERIFY(!confirm->isEnabled());QVERIFY(dialog.findChild<QLineEdit*>("socialTotal_0")->text().isEmpty());
        Answer(QMessageBox::Yes);dialog.findChild<QPushButton*>("socialLoadDefault")->click();
        QVERIFY(confirm->isEnabled());QCOMPARE(state->currentIndex(),1);QCOMPARE(rate->value(),8.0);
        confirm->click();QCOMPARE(dialog.result(),int(QDialog::Accepted));
        const auto result=SocialContribution::Calculate(dialog.Selection(),999999);QVERIFY(result.valid);QCOMPARE(result.employeeSocial,qint64(34569));
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",old);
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

#include <QtTest>
#include <QtWidgets>
#include <QtGui/private/qzipreader_p.h>
#include "dialogs/businesscontractdialog.h"

// Run against the installed product's blank templates only. Keep all filled
// documents and remembered profiles in the test process's temporary directory.
class BusinessContractFeedbackTest : public QObject
{
    Q_OBJECT
    QTemporaryDir temp;
    QString library;
    static QLineEdit *edit(QDialog& d, const QString& name) { return d.findChild<QLineEdit*>(name); }
    static void initialize(QDialog& d) {
        edit(d, "contractClientName")->setText("合成客户");
        edit(d, "a_name")->setText("甲方样本");
        edit(d, "b_name")->setText("乙方样本");
        d.resize(600, 430);
        d.show();
        QCoreApplication::processEvents();
    }
private slots:
    void initTestCase() {
        QVERIFY(temp.isValid());
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
        qApp->setOrganizationName("ContractReviewFixture");
        qApp->setAttribute(Qt::AA_DontUseNativeDialogs);
        library=QString::fromLocal8Bit(qgetenv("SYY_LIBRARY_PATH"));
        for (QString kind: {"ldht","zfht","zcht","xsht","house-receipt"}) {
            ContractTemplate file; QString error;
            QVERIFY2(file.Load(BusinessContractDialog::TemplatePath(kind,library),error),
                     "Set SYY_LIBRARY_PATH to the packaged library with its templates subdirectory");
        }
    }
    void termRemarks() {
        QFile catalog(":/contracts/business.json");
        QVERIFY(catalog.open(QIODevice::ReadOnly));
        const auto contracts=QJsonDocument::fromJson(catalog.readAll()).object();
        for (QString kind: {"ldht","zcht"}) {
            QWidget scope;
            BusinessContractDialog d(kind,library,{},&scope,[]{return true;});
            initialize(d);
            const auto notes=contracts.value(kind).toObject().value("notes").toObject();
            QCOMPARE(notes.size(),kind=="ldht"?3:1);
            for (const auto& key:notes.keys()) {
                const auto icons=d.findChildren<QWidget*>("termNote_"+key);
                QCOMPARE(icons.size(),1);
                auto *icon=icons.first();
                QVERIFY(!qobject_cast<QAbstractButton*>(icon));
                QCOMPARE(icon->focusPolicy(),Qt::NoFocus);
                QCOMPARE(icon->toolTip(),notes.value(key).toString());
                QCOMPARE(icon->accessibleDescription(),icon->toolTip());
                QVERIFY(!icon->accessibleName().isEmpty());
                auto *label=d.findChild<QLabel*>("termLabel_"+key);
                QVERIFY(label && !label->text().contains(QChar(0x24D8)));
                QCOMPARE(label->toolTip(),icon->toolTip());
                QCOMPARE(label->buddy(),d.findChild<QWidget*>("term_"+key));
            }
        }
    }
    void conditionalPropertyFee() {
        QWidget scope;
        BusinessContractDialog d("zfht",library,{{"leaseMonths","12"}},&scope,[]{return true;});
        initialize(d);
        const QString path=temp.filePath("lease.docx"); QString error;
        auto tenant=d.findChild<QCheckBox*>("tenantCosts物业费");
        auto landlord=d.findChild<QCheckBox*>("landlordCosts物业费");
        QVERIFY(tenant && landlord);
        tenant->setChecked(true);
        QVERIFY(!d.WriteDocument(path,error));
        QVERIFY(!QFile::exists(path)); QVERIFY(error.contains("承租") && error.contains("建筑面积"));
        QCOMPARE(d.focusWidget(),static_cast<QWidget*>(edit(d,"term_area")));
        edit(d,"term_area")->setText("0");
        QVERIFY(!d.WriteDocument(path,error)); QVERIFY(error.contains("建筑面积"));
        edit(d,"term_area")->setText("80");
        landlord->setChecked(true); QVERIFY(!tenant->isChecked());
        // A future regression opening the save picker must fail, not hang CI.
        QTimer::singleShot(250,&d,[]{
            if(auto dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget()))dialog->reject();
        });
        d.findChild<QPushButton*>("businessContractGenerate")->click();
        auto status=d.findChild<QLabel*>("contractStatus");
        QVERIFY(status->text().contains("出租") && status->text().contains("物业费"));
        auto fee=edit(d,"term_propertyFee");
        QCOMPARE(d.focusWidget(),static_cast<QWidget*>(fee));
        auto viewport=d.findChild<QScrollArea*>()->viewport();
        QVERIFY(viewport->rect().contains(fee->mapTo(viewport,fee->rect().center())));
        fee->setText("0"); // explicitly waived, not missing
        QVERIFY2(d.WriteDocument(path,error),qPrintable(error));
        fee->setText("3");
        const auto priced=temp.filePath("priced.docx");
        QVERIFY(d.WriteDocument(priced,error));
        QZipReader doc(priced);
        QVERIFY(doc.fileData("word/document.xml").contains("2880.00"));
        landlord->setChecked(false); fee->clear(); edit(d,"term_area")->clear();
        QVERIFY(d.WriteDocument(temp.filePath("unassigned.docx"),error));
    }
    void identifiersAndSave() {
        QWidget scope;
        BusinessContractDialog d("ldht",library,{},&scope,[]{return true;});
        initialize(d);
        auto a=edit(d,"a_id"), b=edit(d,"b_id");
        a->setText("bad#");
        d.findChild<QPushButton*>("businessSaveSubjects")->click();
        QVERIFY(scope.property("contractClientId").toString().isEmpty());
        auto status=d.findChild<QLabel*>("contractStatus");
        QVERIFY(status->text().contains("单位税号") && !status->text().contains(a->text()));
        QCOMPARE(d.focusWidget(),static_cast<QWidget*>(a));
        QString error; const auto file=temp.filePath("employee.docx");
        a->setText(QString(15,'0'));
        b->setText(QString(6,'0')+"20000231"+"000x");
        QVERIFY(!d.WriteDocument(file,error));
        QVERIFY(error.contains("员工") && error.contains("身份证号") && !error.contains(b->text()));
        b->setText(QString(6,'0')+"20000229"+"000x");
        QVERIFY2(d.WriteDocument(file,error),qPrintable(error));
        a->setText(QString(18,'A'));
        b->setText("ALT-TEST");
        QVERIFY(!d.WriteDocument(file,error));
        auto alternate=d.findChild<QCheckBox*>("b_otherId");
        QVERIFY(alternate && alternate->isVisible());
        alternate->setChecked(true);
        QVERIFY(d.WriteDocument(file,error));
        b->setText("OTHER-TEST"); QVERIFY(!d.WriteDocument(file,error));
        b->clear(); a->clear(); QVERIFY(d.WriteDocument(file,error));
    }
    void trialDates() {
        QWidget scope;
        BusinessContractDialog d("ldht",library,{},&scope,[]{return true;});
        initialize(d);
        QString error; const auto file=temp.filePath("trial.docx");
        auto months=edit(d,"term_trial");
        auto start=d.findChild<QDateEdit*>("term_trialStart");
        d.findChild<QDateEdit*>("term_fixedStart")->setDate(QDate(2025,1,1));
        d.findChild<QDateEdit*>("term_fixedEnd")->setDate(QDate(2025,12,31));
        start->setDate(QDate(2025,1,1));
        for (QString n: {"1.5","9999999999","-1","abc"}) {
            months->setText(n);
            QVERIFY(!d.WriteDocument(file,error)); QVERIFY(error.contains("试用"));
            QCOMPARE(d.focusWidget(),static_cast<QWidget*>(months));
        }
        months->setText("1");
        start->setDate(QDate(2024,12,31)); QVERIFY(!d.WriteDocument(file,error));
        QCOMPARE(d.focusWidget(),static_cast<QWidget*>(start));
        start->setDate(QDate(2025,12,2)); QVERIFY(!d.WriteDocument(file,error));
        start->setDate(QDate(2025,12,1)); QVERIFY2(d.WriteDocument(file,error),qPrintable(error));
        auto term=d.findChild<QComboBox*>("term_term");
        term->setCurrentIndex(1);
        d.findChild<QDateEdit*>("term_openStart")->setDate(QDate(2026,1,1));
        QVERIFY(!d.WriteDocument(file,error));
        start->setDate(QDate(2026,1,1)); QVERIFY(d.WriteDocument(file,error));
        term->setCurrentIndex(2);
        QVERIFY(!d.WriteDocument(file,error)); QVERIFY(error.contains("任务"));
        months->setText("0"); QVERIFY(d.WriteDocument(file,error));
    }
    void invalidTemplateAndFallback() {
        QTemporaryDir copy;
        QVERIFY(copy.isValid());
        QWidget scope;
        for (QString kind: {"xsht","zcht"}) {
            BusinessContractDialog missing(kind,copy.path(),{},&scope,[]{return true;});
            QVERIFY(!missing.findChild<QPushButton*>("businessContractGenerate")->isEnabled());
        }
        QVERIFY(QDir(copy.path()).mkdir("templates"));
        const auto source=BusinessContractDialog::TemplatePath("house-receipt",copy.path());
        QCOMPARE(QFileInfo(source).absolutePath(),QDir(copy.path()).absoluteFilePath("templates"));
        QVERIFY(QFile::copy(BusinessContractDialog::TemplatePath("house-receipt",library),source));
        // The installed template may be read-only. Only the disposable copy is removed below.
        QVERIFY(QFile::setPermissions(source,QFile::permissions(source)|QFile::WriteOwner|QFile::WriteUser));
        bool current=true;
        BusinessContractDialog d("house-receipt",copy.path(),{},&scope,[&]{return current;});
        initialize(d);
        auto blank=d.findChild<QPushButton*>("businessSaveBlankTemplate");
        QVERIFY(blank && !blank->isVisible());
        const auto file=temp.filePath("empty.docx");QString error;
        edit(d,"a_name")->setText("$VALUE1");
        QVERIFY(!d.WriteDocument(file,error)); QVERIFY(blank->isVisible());
        QTimer::singleShot(50,&d,[&](){
            auto picker=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
            if (picker) { picker->selectFile(file);QMetaObject::invokeMethod(picker,"accept"); }
        });
        QTimer::singleShot(2500,&d,[]{
            if(auto dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget()))dialog->reject();
        });
        blank->click();
        QZipReader doc(file); const auto xml=doc.fileData("word/document.xml");
        QVERIFY(!xml.isEmpty() && !xml.contains("$VALUE") && !xml.contains("乙方样本"));
        QVERIFY(scope.property("contractClientId").toString().isEmpty());
        QVERIFY(!d.WriteDocument(file,error));
        current=false; blank->click(); QVERIFY(!blank->isVisible());
        current=true;
        QVERIFY(QFile::remove(source));
        QVERIFY(!d.WriteDocument(file,error)); QVERIFY(!blank->isVisible());
    }
};
QTEST_MAIN(BusinessContractFeedbackTest)
#include "business-contract-feedback-test.moc"

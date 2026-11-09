#include <QtTest>
#include <QAbstractItemView>
#include <QScrollBar>
#include "reportbatchpanel.h"

class ReportChoiceTest:public QObject {
    Q_OBJECT
private slots:
    void initTestCase(){
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style("app/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void selectedCandidateKeepsReadableText(){
        WorkAuthorization auth;auth.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.resize(1100,400);panel.show();
        const QDir fixtures(QString::fromLocal8Bit(qgetenv("SYY_CHOICE_FIXTURES")));
        panel.ImportSources({fixtures.filePath(QStringLiteral("财报.xlsx")),fixtures.filePath(QStringLiteral("重复财报.xlsx"))});
        QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);
        QTRY_VERIFY(panel.findChild<QDialog*>("reportReviewDialog"));auto* dialog=panel.findChild<QDialog*>("reportReviewDialog");QVERIFY(dialog->isVisible());
        auto* combo=dialog->findChild<QComboBox*>("reportReview_balance");QVERIFY(combo);QVERIFY(combo->count()>2);
        combo->setCurrentIndex(2);combo->showPopup();QTest::qWait(120);
        auto* view=combo->view();const QModelIndex index=combo->model()->index(2,0);view->setCurrentIndex(index);QTest::mouseMove(view->viewport(),view->visualRect(index).center());QTest::qWait(80);
        const QRect row=view->visualRect(index).adjusted(32,2,-12,-2).intersected(view->viewport()->rect());QVERIFY(!row.isEmpty());
        const QImage image=view->viewport()->grab().toImage().convertToFormat(QImage::Format_RGB32);
        int dark=0;for(int y=row.top();y<=row.bottom();++y)for(int x=row.left();x<=row.right();++x){const QColor color=image.pixel(x,y);if(color.red()<110&&color.green()<130&&color.blue()<150)++dark;}
        qInfo()<<"selected row dark text pixels"<<dark<<"size"<<row.size();
        const QString capture=QString::fromLocal8Bit(qgetenv("SYY_CHOICE_CAPTURE"));
        if(!capture.isEmpty()){QVERIFY(!QFileInfo::exists(capture));QVERIFY(view->window()->grab().save(capture));}
        QVERIFY2(dark>30,"Selected candidate must retain dark, readable text; white-on-white reproduces the reported blank row");
        const int target=combo->count()-1;const QVariant file=combo->itemData(target),sheet=combo->itemData(target,Qt::UserRole+1);QVERIFY(sheet.isValid());QVERIFY(sheet.toInt()>0);
        while(view->currentIndex().row()<target)QTest::keyClick(view,Qt::Key_Down);
        QTest::keyClick(view,Qt::Key_Return);QCOMPARE(combo->currentIndex(),target);
        QCOMPARE(combo->currentData(),file);QCOMPARE(combo->currentData(Qt::UserRole+1),sheet);
        QVERIFY(combo->toolTip().contains(combo->itemData(target,Qt::ToolTipRole).toString()));
        combo->setCurrentIndex(1);QVERIFY(combo->toolTip().isEmpty());combo->setCurrentIndex(target);
        auto* profit=dialog->findChild<QComboBox*>("reportReview_profit");QVERIFY(profit);profit->setCurrentIndex(profit->count()-1);
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);
        QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("selected").toObject().value("balance").toArray(),QJsonArray{file.toInt()});
        const auto actualSheets=panel.Selection().value("selectedSheets").toObject().value("balance").toObject();QVERIFY(actualSheets.contains(QString::number(file.toInt())));
        QCOMPARE(actualSheets.value(QString::number(file.toInt())).toInt(),sheet.toInt());
        QCOMPARE(panel.Paths("appendix").size(),2);
    }
    void longCandidatesAndManyOptionsStayWithinScreen(){
        QDialog dialog;dialog.setStyleSheet("QComboBox{background:white;min-height:28px;border:1px solid #a5bad2;padding-left:6px}");dialog.resize(920,560);
        auto* layout=new QVBoxLayout(&dialog);auto* combo=new ReportChoiceCombo(&dialog);combo->setObjectName("longChoice");layout->addWidget(combo);layout->addStretch();
        const QString name=QStringLiteral("匿名验收企业股份有限公司_")+QString(100,QChar(0x8d44))+QStringLiteral("_资产负债表_202609.xlsx");
        for(int i=0;i<24;++i){combo->addItem(name+QString::number(i),100+i);combo->setItemData(i,i+20,Qt::UserRole+1);combo->SetSource(i,i==1?QStringLiteral("匿名验收企业_利润表_202609.pdf"):name,i==1?QString():QStringLiteral("资产负债表_202609_工作表%1").arg(i),QStringLiteral("匿名资料/")+name);}
        dialog.show();combo->setCurrentIndex(1);combo->showPopup();QTest::qWait(100);
        auto* view=combo->view();const QRect available=QApplication::desktop()->availableGeometry(combo);QVERIFY(available.contains(view->window()->frameGeometry()));QVERIFY(view->window()->width()<=900);QCOMPARE(dialog.width(),920);
        QVERIFY(view->verticalScrollBar()->maximum()>0);QCOMPARE(view->horizontalScrollBar()->maximum(),0);
        for(int i:{0,1,23}){const QModelIndex index=combo->model()->index(i,0);view->scrollTo(index);view->setCurrentIndex(index);QTest::qWait(30);const QRect row=view->visualRect(index);QVERIFY(row.height()>=54);QVERIFY(view->viewport()->rect().contains(row.center()));}
        combo->hidePopup();QCOMPARE(combo->itemData(23).toInt(),123);QCOMPARE(combo->itemData(23,Qt::UserRole+1).toInt(),43);
        const QString capture=QString::fromLocal8Bit(qgetenv("SYY_CHOICE_LONG_CAPTURE"));
        if(!capture.isEmpty()){combo->setCurrentIndex(1);combo->showPopup();QTest::qWait(100);QVERIFY(!QFileInfo::exists(capture));QVERIFY(view->window()->grab().save(capture));combo->hidePopup();}
    }
    void simpleChoicesUseTheSameReadablePopup_data(){QTest::addColumn<bool>("invoice");QTest::newRow("type")<<false;QTest::newRow("invoice")<<true;}
    void simpleChoicesUseTheSameReadablePopup(){
        QFETCH(bool,invoice);
        QDialog dialog;auto* layout=new QVBoxLayout(&dialog);auto* combo=new ReportChoiceCombo(&dialog);layout->addWidget(combo);combo->addItem(invoice?QStringLiteral("非发票 / 待确认"):QStringLiteral("仅保留附件"),"attachment");combo->addItem(invoice?QStringLiteral("进项发票"):QStringLiteral("现金流量表"),"cashflow");combo->addItem(invoice?QStringLiteral("销项发票"):QStringLiteral("科目余额表"),"ledger");dialog.resize(500,200);dialog.show();combo->showPopup();QTest::qWait(80);
        auto* view=combo->view();QTest::mouseClick(view->viewport(),Qt::LeftButton,Qt::NoModifier,view->visualRect(combo->model()->index(1,0)).center());QCOMPARE(combo->currentData().toString(),QString("cashflow"));
        const QString folder=QString::fromLocal8Bit(qgetenv("SYY_CHOICE_SIMPLE_CAPTURE_DIR"));if(!folder.isEmpty()){combo->showPopup();QTest::qWait(80);const QString path=QDir(folder).filePath(invoice?"invoice.png":"type.png");QVERIFY(!QFileInfo::exists(path));QVERIFY(view->window()->grab().save(path));combo->hidePopup();}
        combo->setEnabled(false);QVERIFY(!combo->isEnabled());QCOMPARE(combo->currentData().toString(),QString("cashflow"));
    }
};
QTEST_MAIN(ReportChoiceTest)
#include "report-choice-test.moc"

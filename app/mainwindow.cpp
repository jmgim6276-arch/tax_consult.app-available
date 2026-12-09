#include "dialogs/originalhelp.h"
#include "footerreading.h"
#include "contentcatalog.h"
#include "mainwindow.h"
#include "windowreadability.h"
#include "reportcenterpage.h"
#include "startupappearance.h"
#include "adaptivewindow.h"

#include "analysisworkspace.h"
#include "modulecatalog.h"
#include "smarttaxworkspace.h"
#include "dialogs/qgzchdlg.h"
#include "dialogs/qlwbcdlg.h"
#include "dialogs/qgthdlg.h"
#include "dialogs/qkpjsdlg.h"
#include "dialogs/qgqdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "libraryworkspace.h"
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "accountclient.h"
#include "accountwidget.h"
#include <QPushButton>
#include <QTimer>
#endif

#include <QAbstractItemView>
#include <QEvent>
#include <QFontDatabase>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPainter>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStyle>
#include <QPushButton>
#include <QVBoxLayout>
#include <functional>

namespace {
QList<QPair<QString,QString>> SidebarArticlesForScenario(const QString& id)
{
    if(id=="individual-fixed" || id=="individual-profit" || id=="individual-levy" || id=="individual-books") return {
        {QStringLiteral("个体户缴税相关优惠政策解读"),QStringLiteral("article-2-1-1")},
        {QStringLiteral("核定与查账缴税差10倍？"),QStringLiteral("article-2-5")},
        {QStringLiteral("大额核定会多缴冤枉税？"),QStringLiteral("article-2-20")},
        {QStringLiteral("临时转查账如何报税？"),QStringLiteral("article-2-22")},
        {QStringLiteral("个体户要做汇算清缴吗？"),QStringLiteral("article-2-24")},
        {QStringLiteral("查账个体户成本费用有哪些？"),QStringLiteral("article-2-25")},
        {QStringLiteral("查账个体户缺成本怎么办？"),QStringLiteral("article-2-26-1")},
        {QStringLiteral("个体户无票支出能否税前扣除"),QStringLiteral("article-2-34")},
        {QStringLiteral("个体户能用个人卡收款吗"),QStringLiteral("article-2-30")}
    };
    if(id=="individual-company") return {
        {QStringLiteral("如何区分个体户和公司"),QStringLiteral("article-2-18")},
        {QStringLiteral("个体户的4大优势"),QStringLiteral("article-2-7")},
        {QStringLiteral("个体户的4大劣势"),QStringLiteral("article-2-8")},
        {QStringLiteral("个体户能给老板发工资吗"),QStringLiteral("article-2-23")},
        {QStringLiteral("个体户给员工交税上社保"),QStringLiteral("article-2-27-1")},
        {QStringLiteral("查账个体户如何计算个税"),QStringLiteral("article-2-9")},
        {QStringLiteral("个体户转为一般纳税人"),QStringLiteral("article-2-35")}
    };
    if(id=="property-rental") return {
        {QStringLiteral("个人租房给公司，要交哪些税"),QStringLiteral("article-1-24-1")},
        {QStringLiteral("租房拿不到发票怎么办？"),QStringLiteral("article-3-2")},
        {QStringLiteral("如何在手机上开具租房发票？"),QStringLiteral("article-3-3")},
        {QStringLiteral("房租对应的个税由谁申报？"),QStringLiteral("article-3-4")},
        {QStringLiteral("老板个人垫付了房租该如何处理？"),QStringLiteral("article-3-5")},
        {QStringLiteral("《住房租赁条例》核心内容"),QStringLiteral("article-3-6")}
    };
    if(id=="salary") return {
        {QStringLiteral("年终奖“雷区”是什么?"),QStringLiteral("article-1-8")},
        {QStringLiteral("年终奖单独还是合并计税?"),QStringLiteral("article-1-7")},
        {QStringLiteral("个税汇算清缴哪些情况补个税"),QStringLiteral("article-1-3")},
        {QStringLiteral("个税汇算清缴哪些情况退个税"),QStringLiteral("article-1-4")},
        {QStringLiteral("工资个税如何计算?"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算?"),QStringLiteral("article-1-6")}
    };
    if(id=="bonus-planning") return {
        {QStringLiteral("年终奖个税如何计算？"),QStringLiteral("article-1-6")},
        {QStringLiteral("年终奖该单独还是合并计税？"),QStringLiteral("article-1-7")},
        {QStringLiteral("年终奖“雷区”指什么？"),QStringLiteral("article-1-8")},
        {QStringLiteral("公司可以不发年终奖吗？"),QStringLiteral("article-1-26")},
        {QStringLiteral("最低月工资可以发到多少？"),QStringLiteral("article-1-27")},
        {QStringLiteral("年终奖能够以实物发放吗？"),QStringLiteral("article-1-33")},
        {QStringLiteral("年终奖需要纳入社保基数吗？"),QStringLiteral("article-1-34")},
        {QStringLiteral("在多处领年终奖的注意事项"),QStringLiteral("article-1-35")}
    };
    if(id=="annual-planning") return {
        {QStringLiteral("工资发多少可以免个税?"),QStringLiteral("article-1-1")},
        {QStringLiteral("工资个税如何计算?"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算?"),QStringLiteral("article-1-6")},
        {QStringLiteral("专项附加扣除如何扣?"),QStringLiteral("article-1-14")},
        {QStringLiteral("年中更新专项附加扣除如何处理"),QStringLiteral("article-1-40-1")},
        {QStringLiteral("发工资的证据链有哪些?"),QStringLiteral("article-1-9")},
        {QStringLiteral("工资发放的风险有哪些?"),QStringLiteral("article-1-13")},
        {QStringLiteral("老板要给自己发工资吗?"),QStringLiteral("article-1-32")}
    };
    if(id=="boss-income") return {
        {QStringLiteral("老板要给自己发工资吗?"),QStringLiteral("article-1-32")},
        {QStringLiteral("老板可以给家人发工资吗?"),QStringLiteral("article-1-37")},
        {QStringLiteral("发工资的8项证据链"),QStringLiteral("article-1-9")},
        {QStringLiteral("工资个税如何计算"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算"),QStringLiteral("article-1-6")}
    };
    if(id=="multi-source-income") return {
        {QStringLiteral("劳务报酬个税如何计算?"),QStringLiteral("article-1-15-1")},
        {QStringLiteral("劳务报酬和工资的6大区别"),QStringLiteral("article-1-16")},
        {QStringLiteral("工资和劳务报酬哪个更省税?"),QStringLiteral("article-1-17")},
        {QStringLiteral("工资个税如何计算?"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算?"),QStringLiteral("article-1-6")},
        {QStringLiteral("发放劳务报酬的8项证据链"),QStringLiteral("article-1-38")},
        {QStringLiteral("在手机上代开劳务报酬发票"),QStringLiteral("article-1-31")},
        {QStringLiteral("3种劳务关系会被认定为劳动关系"),QStringLiteral("article-1-36")}
    };
    if(id=="people-planning") return {
        {QStringLiteral("老板要给自己发工资吗?"),QStringLiteral("article-1-32")},
        {QStringLiteral("老板可以给家人发工资吗?"),QStringLiteral("article-1-37")},
        {QStringLiteral("发工资的证据链有哪些?"),QStringLiteral("article-1-9")},
        {QStringLiteral("工资发放的风险有哪些?"),QStringLiteral("article-1-13")},
        {QStringLiteral("工资个税如何计算?"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算?"),QStringLiteral("article-1-6")}
    };
    if(id=="income-forms") return {
        {QStringLiteral("工资个税如何计算?"),QStringLiteral("article-1-5")},
        {QStringLiteral("年终奖个税如何计算?"),QStringLiteral("article-1-6")},
        {QStringLiteral("劳务报酬个税如何计算?"),QStringLiteral("article-1-15-1")},
        {QStringLiteral("工资和劳务报酬哪个更省税?"),QStringLiteral("article-1-17")},
        {QStringLiteral("定期定额个税怎么算？"),QStringLiteral("article-2-12")},
        {QStringLiteral("核定利润率（所得率）个税"),QStringLiteral("article-2-13")},
        {QStringLiteral("核定附征率个税怎么算？"),QStringLiteral("article-2-14")},
        {QStringLiteral("查账个体户如何计算个税?"),QStringLiteral("article-2-9")}
    };
    if(id=="equity-structure") return {
        {QStringLiteral("股权9条生命线"),QStringLiteral("article-5-1")},
        {QStringLiteral("3类有问题的股权设计"),QStringLiteral("article-5-2")}
    };
    if(id=="severance") return {
        {QStringLiteral("离职补偿金发放6大要点"),QStringLiteral("article-1-10")},
        {QStringLiteral("老板家人离职能够\n发放离职补偿金吗？"),QStringLiteral("article-1-39")}
    };
    return {};
}

template <typename Dialog>
Dialog* CreateCalculatorDialog(QWidget* parent, WorkAuthorization* authorization)
{
    Dialog* dialog = new Dialog(parent);
    dialog->SetAuthorization(authorization);
    return dialog;
}

QIcon ModuleIcon(const QString& moduleId, const QPalette& palette, QStyle* style,qreal readability=1)
{
    static const QMap<QString, QPair<ushort, QString>> icons = {
        {"smart-tax", {0xf1ec, "#1768B3"}},               // calculator
        {"financial-statements", {0xf21e, "#91A8BF"}},    // heartbeat
        {"purchase-sales-invoices", {0xf145, "#91A8BF"}}, // ticket
        {"tax-library", {0xf02d, "#91A8BF"}},             // book
        {"contract-library", {0xf006, "#91A8BF"}},        // star-o
        {"report-center", {0xf15c, "#397ACC"}},           // file-text
        {"account", {0xf007, "#91A8BF"}}                  // user
    };
    static const int fontId = QFontDatabase::addApplicationFont(
        ":/historical/fontawesome4/fonts/fontawesome-webfont.ttf");
    static const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
    const auto icon = icons.constFind(moduleId);
    if (families.isEmpty() || icon == icons.constEnd())
        return style->standardIcon(QStyle::SP_FileIcon);

    QColor color(icon->second);
    if (palette.color(QPalette::Window).lightness() < 128)
        color = color.lighter(150);

    QFont font(families.first());
    font.setPixelSize(qRound(20*readability));
    QIcon result;
    // Keep a 24px logical box and sharp glyphs at common Windows scale factors.
    for (int scale : {1, 2, 3}) {
        const int box=qRound(24*readability);
        QPixmap pixmap(box * scale, box * scale);
        pixmap.setDevicePixelRatio(scale);
        pixmap.fill(Qt::transparent);
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::TextAntialiasing);
        painter.setFont(font);
        painter.setPen(color);
        painter.drawText(QRect(0, 0, box, box), Qt::AlignCenter, QString(QChar(icon->first)));
        painter.end();
        // Explicit selected/active pixmaps prevent the style from recoloring them.
        result.addPixmap(pixmap, QIcon::Normal);
        result.addPixmap(pixmap, QIcon::Active);
        result.addPixmap(pixmap, QIcon::Selected);
    }
    return result;
}
}

MainWindow::MainWindow(QWidget* parent, WorkAuthorization* authorization, bool reportTestOnly, bool accountFirst)
    : QMainWindow(parent),
      m_moduleList(0),
      m_workspaceStack(0),
      m_authorization(authorization)
{
    setObjectName("mainWindow");
    setWindowTitle(QStringLiteral("税参谋2.0"));
    setWindowIcon(StartupAppearance::WindowIcon());
    AdaptiveWindow::FitMainWindow(this);

    QWidget* centralWidget = new QWidget(this);
    centralWidget->setObjectName("appRoot");
    setCentralWidget(AdaptiveWindow::Viewport(centralWidget, this, "applicationViewport"));

    QVBoxLayout* windowLayout = new QVBoxLayout(centralWidget);
    windowLayout->setContentsMargins(0, 0, 0, 0);
    windowLayout->setSpacing(0);
    if(!ContentCatalog::Current().notice.isEmpty()) {
        auto* notice=new QLabel(ContentCatalog::Current().notice,centralWidget);
        notice->setObjectName("contentSnapshotNotice");notice->setWordWrap(true);
        notice->setContentsMargins(16,8,16,8);notice->setTextInteractionFlags(Qt::TextSelectableByMouse);
        windowLayout->addWidget(notice);
    }
    QFrame* header = new QFrame(centralWidget);
    header->setObjectName("workspaceHeader");
    QHBoxLayout* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(14, 0, 16, 0);
    headerLayout->setSpacing(5);
    QLabel* brandIcon=new QLabel(QString(QChar(0xf0ac)),header);
    static const int brandFontId=QFontDatabase::addApplicationFont(":/historical/fontawesome4/fonts/fontawesome-webfont.ttf");
    const QStringList brandFamilies=QFontDatabase::applicationFontFamilies(brandFontId);
    if(!brandFamilies.isEmpty()) {QFont iconFont(brandFamilies.first());iconFont.setPixelSize(24);brandIcon->setFont(iconFont);}
    brandIcon->setObjectName("workspaceBrandIcon");
    brandIcon->setFixedWidth(36);
    headerLayout->addWidget(brandIcon);
    QLabel* brand = new QLabel(QStringLiteral("税参谋2.0"), header);
    brand->setObjectName("workspaceBrand");
    brand->setMinimumWidth(145);
    headerLayout->addWidget(brand);
    m_headerSearch = new QLineEdit(header);
    m_headerSearch->setObjectName("workspaceSearch");
    m_headerSearch->setPlaceholderText(QStringLiteral("搜索算税场景"));
    m_headerSearch->setAccessibleName(QStringLiteral("搜索算税场景"));
    m_headerSearch->setMaxLength(80);
    m_headerSearch->setClearButtonEnabled(true);
    headerLayout->addWidget(m_headerSearch);
    headerLayout->addStretch();
    m_headerTitle = new QLabel(header);
    m_headerTitle->hide();
    windowLayout->addWidget(header);
    QHBoxLayout* shellLayout = new QHBoxLayout;
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);
    windowLayout->addLayout(shellLayout, 1);

    QFrame* sidebar = new QFrame(centralWidget);
    m_sidebar = sidebar;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(190);

    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(10, 12, 10, 18);
    sidebarLayout->setSpacing(0);

    m_sidebarToggle = new QPushButton(sidebar);
    m_sidebarToggle->setObjectName("sidebarToggle");
    m_sidebarToggle->setIcon(style()->standardIcon(QStyle::SP_ArrowLeft));
    m_sidebarToggle->setAccessibleName(QStringLiteral("收起导航"));
    m_sidebarToggle->setToolTip(m_sidebarToggle->accessibleName());
    m_sidebarToggle->setFixedSize(36, 36);
    sidebarLayout->addWidget(m_sidebarToggle, 0, Qt::AlignRight);

    QLabel* productLabel = new QLabel(QStringLiteral("税参谋2.0"), sidebar);
    productLabel->setObjectName("productName");
    QLabel* productDescription = new QLabel(QStringLiteral("风险分析与智能算税"), sidebar);
    productDescription->setObjectName("productDescription");
    productLabel->hide(); productDescription->hide(); m_sidebarToggle->hide();

    m_moduleList = new QListWidget(sidebar);
    m_moduleList->setObjectName("moduleList");
    m_moduleList->setFrameShape(QFrame::NoFrame);
    m_moduleList->setIconSize(QSize(24, 24));
    m_moduleList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_moduleList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_moduleList->setFocusPolicy(Qt::StrongFocus);
    m_moduleList->setAccessibleName(QStringLiteral("分析模块导航"));

    QFrame* sidebarDivider = new QFrame(sidebar);
    sidebarDivider->setObjectName("sidebarDivider");
    sidebarDivider->setFrameShape(QFrame::HLine);

    QLabel* usageHint = new QLabel(
        QStringLiteral("选择模块开始分析或测算。结果需结合实际业务与专业判断复核。"),
        sidebar);
    usageHint->setObjectName("sidebarHint");
    usageHint->setWordWrap(true);
    usageHint->hide(); sidebarDivider->hide();

    sidebarLayout->addWidget(productLabel);
    sidebarLayout->addSpacing(4);
    sidebarLayout->addWidget(productDescription);
    sidebarLayout->addSpacing(8);
    sidebarLayout->addWidget(m_moduleList);
    m_reportCenterButton = new QPushButton(QStringLiteral("报告中心"), sidebar);
    m_reportCenterButton->setObjectName("secondaryNavigation");
    m_reportCenterButton->setIconSize(m_moduleList->iconSize());
    m_reportCenterButton->setIcon(ModuleIcon("report-center",m_reportCenterButton->palette(),style()));
    m_reportCenterButton->setCheckable(true);
    m_reportCenterButton->setAccessibleName(QStringLiteral("报告中心"));
    sidebarLayout->addWidget(m_reportCenterButton);
    m_accountButton = new QPushButton(QStringLiteral("我的"), sidebar);
    m_accountButton->setObjectName("secondaryNavigation");
    m_accountButton->setIconSize(m_moduleList->iconSize());
    m_accountButton->setIcon(ModuleIcon("account",m_accountButton->palette(),style()));
    m_accountButton->setCheckable(true);
    sidebarLayout->addWidget(m_accountButton);
    sidebarLayout->addStretch(1);
    m_sidebarResources = new QWidget(sidebar);
    m_sidebarResources->setObjectName("sidebarResources");
    m_sidebarResources->setFixedHeight(310);
    auto sidebarResourcesLayout = new QVBoxLayout(m_sidebarResources);
    sidebarResourcesLayout->setContentsMargins(0,0,0,0);
    sidebarResourcesLayout->setSpacing(0);
    m_sidebarResources->hide();
    sidebarLayout->addWidget(m_sidebarResources);
    sidebarLayout->addWidget(sidebarDivider);
    sidebarLayout->addSpacing(16);
    sidebarLayout->addWidget(usageHint);

    QWidget* content = new QWidget(centralWidget);
    content->setObjectName("contentColumn");
    QVBoxLayout* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    m_workspaceStack = new AdaptiveWindow::PageStack(content);
    m_workspaceStack->setObjectName("workspaceStack");
    contentLayout->addWidget(AdaptiveWindow::Viewport(m_workspaceStack, content, "workspaceViewport"), 1);

    shellLayout->addWidget(sidebar);
    shellLayout->addWidget(content, 1);

    const QList<AnalysisModuleDefinition> modules = ModuleCatalog::DefaultModules();
    for (const AnalysisModuleDefinition& definition : modules)
        if (!reportTestOnly || definition.id == QStringLiteral("financial-statements"))
            RegisterModule(definition);
    m_moduleList->setFixedHeight(m_moduleList->count() * 54 + 8);

    if (!reportTestOnly) {
#ifndef CAISHUI_ACCOUNT_CLIENT
    m_accountPage = new QWidget(m_workspaceStack);
    m_accountPage->setObjectName("accountUnavailablePage");
    QVBoxLayout* accountLayout = new QVBoxLayout(m_accountPage);
    accountLayout->setContentsMargins(40, 36, 40, 36);
    accountLayout->setSpacing(12);
    QLabel* accountTitle = new QLabel(QStringLiteral("我的"), m_accountPage);
    accountTitle->setObjectName("pageTitle");
    accountLayout->addWidget(accountTitle);
    QLabel* accountMessage = new QLabel(QStringLiteral("当前 UI 壳构建未接入账号服务；我的功能须在专用账号构建中使用。"), m_accountPage);
    accountMessage->setObjectName("accountUnavailableMessage");
    accountMessage->setWordWrap(true);
    accountLayout->addWidget(accountMessage);
    accountLayout->addStretch();
    m_workspaceStack->addWidget(m_accountPage);
#endif
    }

    connect(m_workspaceStack, &QStackedWidget::currentChanged, centralWidget, [centralWidget](int) { centralWidget->updateGeometry(); });

    connect(m_moduleList, &QListWidget::currentRowChanged,
            this, &MainWindow::ActivateModule);
    connect(m_moduleList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        ActivateModule(m_moduleList->row(item));
        if(item->data(Qt::UserRole).toString()=="smart-tax" && m_smartTax) m_smartTax->ShowHome();
    });
    connect(m_reportCenterButton, &QPushButton::clicked, this, &MainWindow::ShowReportCenterPage);
    connect(m_accountButton, &QPushButton::clicked, this, &MainWindow::ShowAccountPage);
    connect(m_sidebarToggle, &QPushButton::clicked, this, [this]() {
        SetSidebarCollapsed(!m_sidebarCollapsed);
    });

    if (!accountFirst && m_moduleList->count() > 0)
        m_moduleList->setCurrentRow(0);
    if (reportTestOnly) {
        setWindowTitle(QStringLiteral("财税报告临时测试"));
        brand->setText(QStringLiteral("财税报告临时测试"));
        m_headerSearch->hide();
        m_sidebar->hide();
    }
    new WindowReadability::Policy(this,[this](qreal factor){ApplyReadabilityScale(factor);});
}

void MainWindow::ApplyReadabilityScale(qreal factor)
{
    m_sidebar->setFixedWidth(qRound((m_sidebarCollapsed?64:190)*factor));
    m_sidebarToggle->setFixedSize(qRound(36*factor),qRound(36*factor));
    m_sidebarResources->setFixedHeight(qRound(310*factor));
    m_moduleList->setFixedHeight(qRound((m_moduleList->count()*54+8)*factor));
    m_moduleList->setIconSize(QSize(qRound(24*factor),qRound(24*factor)));
    for(int row=0;row<m_moduleList->count();++row) {
        auto* item=m_moduleList->item(row);
        const QString id=item->data(Qt::UserRole).toString();
        const bool library=id=="tax-library" || id=="contract-library";
        item->setSizeHint(QSize(0,qRound((library?56:54)*factor)));
        item->setIcon(ModuleIcon(id,palette(),style(),factor));
    }
    for(auto* button:{m_reportCenterButton,m_accountButton}) {
        button->setIconSize(QSize(qRound(24*factor),qRound(24*factor)));
        button->setIcon(ModuleIcon(button==m_reportCenterButton?"report-center":"account",palette(),style(),factor));
    }
    if(auto* brand=findChild<QLabel*>("workspaceBrandIcon"))brand->setFixedWidth(qRound(36*factor));
    if(auto* brand=findChild<QLabel*>("workspaceBrand"))brand->setMinimumWidth(qRound(145*factor));
    if(m_smartTax)m_smartTax->SetDisplayScale(factor);
    FooterReading::refreshLinks(this);
    for (auto* browser : findChildren<QTextBrowser*>())
        if (auto* footer = dynamic_cast<OriginalHelp::Footer*>(browser)) footer->RefreshReadingSize();
}

void MainWindow::RegisterModule(const AnalysisModuleDefinition& definition)
{
    if (definition.id.isEmpty() || definition.title.isEmpty() || m_definitions.contains(definition.id))
        return;

    m_definitions.insert(definition.id, definition);
    const QString displayTitle = definition.id == "financial-statements" ? QStringLiteral("财税体检") :
        definition.id == "purchase-sales-invoices" ? QStringLiteral("票据处理") : definition.title;
    QListWidgetItem* item = new QListWidgetItem(displayTitle, m_moduleList);
    item->setData(Qt::UserRole, definition.id);
    item->setData(Qt::UserRole + 1, displayTitle);
    item->setSizeHint(QSize(0, definition.workflow == AnalysisModuleDefinition::ResourceLibrary ? 56 : 54));
    item->setToolTip(definition.description);
    item->setIcon(ModuleIcon(definition.id, m_moduleList->palette(), style()));

}

QWidget* MainWindow::EnsureModulePage(const QString& moduleId)
{
    if (QWidget* existing = m_workspacePages.value(moduleId)) return existing;
    const auto it = m_definitions.constFind(moduleId);
    if (it == m_definitions.constEnd()) return nullptr;
    const auto& definition = it.value();
    if (definition.workflow == AnalysisModuleDefinition::ResourceLibrary) {
        LibraryWorkspace* library = new LibraryWorkspace(definition.id == "tax-library" ? "articles" : "contracts", m_workspaceStack, true);
        library->SetAuthorization(m_authorization);
        m_workspacePages.insert(definition.id, library);
        m_workspaceStack->addWidget(library);
        return library;
    }

    QScrollArea* scrollArea = new QScrollArea(m_workspaceStack);
    scrollArea->setObjectName(definition.workflow == AnalysisModuleDefinition::SmartTax ?
        "smartTaxScrollArea" : "analysisScrollArea");
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setWidgetResizable(true);
    QWidget* modulePage = scrollArea;

    if (definition.workflow == AnalysisModuleDefinition::SmartTax) {
        // Keep SmartTaxWorkspace directly inside its original scroll area:
        // existing scene sizing/scroll restoration relies on that parent chain.
        auto equityPages = new QStackedWidget(m_workspaceStack);
        equityPages->setObjectName("equityIncomeWorkspaceStack");
        equityPages->addWidget(scrollArea);
        modulePage = equityPages;
        SmartTaxWorkspace* smartTax = new SmartTaxWorkspace(scrollArea);
        m_smartTax=smartTax;
        if (property("windowReadabilityFactor").isValid())
            smartTax->SetDisplayScale(property("windowReadabilityFactor").toDouble());
        connect(smartTax,&SmartTaxWorkspace::ScenarioChanged,this,
            [this, equityPages, scrollArea](const QString& id){
                equityPages->setCurrentWidget(scrollArea);
                UpdateSidebarResources(id);
            });
        connect(m_headerSearch,&QLineEdit::textChanged,smartTax,&SmartTaxWorkspace::SetSearchQuery);
        smartTax->SetAuthorization(m_authorization);
        const QMap<QString, std::function<QDialog*()>> calculatorFactories = {
            {"qgzch", [this, smartTax]() {
                auto dialog = CreateCalculatorDialog<QGZCHDlg>(this, m_authorization);
                connect(dialog, &QGZCHDlg::MonthlyPayrollRequested, this, [this, smartTax, dialog]() {
                    if (m_authorization && !m_authorization->Allows("smart-tax")) return;
                    if (smartTax->OpenScenario("monthly-payroll")) dialog->hide();
                });
                return dialog;
            }},
            {"qlwbc", [this]() { return CreateCalculatorDialog<QLWBCDlg>(this, m_authorization); }},
            {"qgth", [this]() { return CreateCalculatorDialog<QGTHDlg>(this, m_authorization); }},
            {"qkpjs", [this]() { return CreateCalculatorDialog<QKPJSDlg>(this, m_authorization); }},
            {"qgq", [this, equityPages, scrollArea, smartTax]() {
                auto page = new QGQDlg(equityPages);
                page->SetEmbedded(); page->SetAuthorization(m_authorization);
                equityPages->addWidget(page);
                connect(page, &QGQDlg::BackRequested, this, [equityPages, scrollArea, smartTax]() {
                    equityPages->setCurrentWidget(scrollArea);
                    smartTax->ShowHome();
                });
                return page;
            }}
        };
        QMap<QString, QDialog*> calculatorDialogs;
        connect(smartTax, &SmartTaxWorkspace::CalculatorDialogRequested, this,
                [this, equityPages, calculatorFactories, calculatorDialogs](const QString& id) mutable {
            if (m_authorization && !m_authorization->Allows("smart-tax")) return;
            const QString key = id == "equity-income" || id == "dividend" ? "qgq" : id;
            const auto factory = calculatorFactories.constFind(key);
            if (factory == calculatorFactories.constEnd()) return;
            QDialog* dialog = calculatorDialogs.value(key);
            if (!dialog) {
                dialog = factory.value()();
                calculatorDialogs.insert(key, dialog);
            }
            if (key == "qgq") {
                for (int row = 0; row < m_moduleList->count(); ++row)
                    if (m_moduleList->item(row)->data(Qt::UserRole).toString() == "smart-tax") {
                        m_moduleList->setCurrentRow(row);
                        ActivateModule(row);
                        break;
                    }
                auto session = static_cast<QGQDlg*>(dialog)->Session();
                session->Activate("equity-income");
                if (id == "dividend")
                    session->SetValues("equity-income", {{"mode", 0}, {"investor", 0}, {"target", 0}});
                equityPages->setCurrentWidget(dialog);
                UpdateSidebarResources("equity-income");
                dialog->setFocus(Qt::OtherFocusReason);
                return;
            }
            dialog->show(); dialog->raise(); dialog->activateWindow();
        });
        scrollArea->setWidget(smartTax);
        connect(smartTax, &SmartTaxWorkspace::BrowseMaterialsRequested, this, [this](const QString& category) {
            if (m_authorization && !m_authorization->Allows("contract-library")) {
                ShowAccountPage();
                return;
            }
            LibraryWorkspace* library = qobject_cast<LibraryWorkspace*>(EnsureModulePage("contract-library"));
            if (!library) return;
            library->ShowCategory(category);
            for (int row = 0; row < m_moduleList->count(); ++row)
                if (m_moduleList->item(row)->data(Qt::UserRole).toString() == "contract-library") m_moduleList->setCurrentRow(row);
        });
    } else {
        AnalysisWorkspace* workspace = new AnalysisWorkspace(definition, scrollArea);
        workspace->SetAuthorization(m_authorization);
#ifdef CAISHUI_ACCOUNT_CLIENT
        if (definition.id == "purchase-sales-invoices") workspace->SetPayslipService(m_payslipService);
#endif
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea->setWidget(workspace);
        m_workspaces.insert(definition.id, workspace);
        connect(workspace, &AnalysisWorkspace::InvoiceImportRequested, this, &MainWindow::InvoiceImportRequested);
        connect(workspace, &AnalysisWorkspace::ValidationRequested,
                this, &MainWindow::ValidationRequested);
        connect(workspace, &AnalysisWorkspace::GenerationRequested,
                this, &MainWindow::GenerationRequested);
        connect(workspace, &AnalysisWorkspace::ReviewRequested, this, &MainWindow::ReviewRequested);
        connect(workspace, &AnalysisWorkspace::ExportRequested, this, &MainWindow::ExportRequested);
    }
    m_workspacePages.insert(definition.id, modulePage);
    m_workspaceStack->addWidget(modulePage);

    return modulePage;
}

void MainWindow::changeEvent(QEvent* event)
{
    QMainWindow::changeEvent(event);
    if (event->type() == QEvent::PaletteChange && m_moduleList) {
        for (int row = 0; row < m_moduleList->count(); ++row) {
            QListWidgetItem* item = m_moduleList->item(row);
            item->setIcon(ModuleIcon(item->data(Qt::UserRole).toString(), palette(), style(),
                property("windowReadabilityFactor").isValid()?property("windowReadabilityFactor").toDouble():1));
        }
    }
}

void MainWindow::ShowPreviewReadyState()
{
    AnalysisWorkspace* finance = FindWorkspace("financial-statements");
    if (!finance)
        return;

    finance->SetPreviewReadyState(QStringList()
        << QStringLiteral("C:/演示数据/资产负债表_2026年7月.xlsx")
        << QStringLiteral("C:/演示数据/利润表_2026年7月.xlsx"));
}

void MainWindow::SetValidationResult(const QString& moduleId,
                                     quint64 requestId,
                                     bool passed,
                                     const QString& message)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace)
        workspace->SetValidationResult(requestId, passed, message);
}

void MainWindow::SetFinancialPreview(const QString& moduleId, quint64 requestId,
                                    const FinancialPreviewData& preview)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace) workspace->SetFinancialPreview(requestId, preview);
}

void MainWindow::SetInvoiceImportResult(quint64 requestId, quint64 revision, bool passed,
                                      const QString& message, const InvoicePreviewData& preview)
{
    AnalysisWorkspace* workspace = FindWorkspace(QStringLiteral("purchase-sales-invoices"));
    if (workspace) workspace->SetInvoiceImportResult(requestId, revision, passed, message, preview);
}

void MainWindow::SetInvoicePreview(const QString& moduleId, quint64 requestId,
                                   const InvoicePreviewData& preview)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace) workspace->SetInvoicePreview(requestId, preview);
}

void MainWindow::SetGenerating(const QString& moduleId, quint64 requestId, bool generating)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace)
        workspace->SetGenerating(requestId, generating);
}

void MainWindow::SetReportReady(const QString& moduleId,
                                quint64 requestId,
                                const QString& reportPath)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace)
        workspace->SetReportReady(requestId, reportPath);
}

void MainWindow::SetAnalysisReady(const QString& moduleId, quint64 requestId, const AnalysisSummary& summary)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace) workspace->SetAnalysisReady(requestId, summary);
}

void MainWindow::SetExportReady(const QString& moduleId, quint64 requestId, const QString& path)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace) workspace->SetExportReady(requestId, path);
}

void MainWindow::SetModuleError(const QString& moduleId,
                                quint64 requestId,
                                const QString& message)
{
    AnalysisWorkspace* workspace = FindWorkspace(moduleId);
    if (workspace)
        workspace->SetModuleError(requestId, message);
}

void MainWindow::ActivateModule(int row)
{
    if (row < 0 || row >= m_moduleList->count())
        return;

    const QString moduleId = m_moduleList->item(row)->data(Qt::UserRole).toString();
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        ShowAccountPage();
        return;
    }
    QWidget* page = EnsureModulePage(moduleId);
    if (page) {
        m_workspaceStack->setCurrentWidget(page);
        m_headerTitle->setText(m_moduleList->item(row)->data(Qt::UserRole + 1).toString());
        m_headerSearch->setEnabled(moduleId=="smart-tax");
        m_reportCenterButton->setChecked(false);
        m_accountButton->setChecked(false);
        UpdateSidebarResources(m_sidebarScenarioId);
    }
}

void MainWindow::ShowReportCenterPage()
{
    if (!m_reportCenterPage) {
        m_reportCenterPage = new ReportCenterPage(m_authorization, m_workspaceStack);
        m_workspaceStack->addWidget(m_reportCenterPage);
    }
    m_workspaceStack->setCurrentWidget(m_reportCenterPage);
    m_moduleList->clearSelection();
    m_headerTitle->setText(QStringLiteral("报告中心"));
    m_headerSearch->setEnabled(false);
    m_reportCenterButton->setChecked(true);
    m_accountButton->setChecked(false);
    UpdateSidebarResources(m_sidebarScenarioId);
}

void MainWindow::OpenReportEntry(const QString& moduleId, const QString& reportId)
{
    // The center is navigation, never a new entitlement or an authorization bypass.
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        ShowAccountPage();
        return;
    }
    for (int row = 0; row < m_moduleList->count(); ++row) {
        if (m_moduleList->item(row)->data(Qt::UserRole).toString() != moduleId) continue;
        m_moduleList->setCurrentRow(row);
        ActivateModule(row); // Also works when returning to the already selected row.
        if (moduleId == "smart-tax" && m_smartTax) m_smartTax->OpenScenario(reportId);
        else if (AnalysisWorkspace* workspace = FindWorkspace(moduleId))
            workspace->FocusReportEntry(reportId);
        return;
    }
}

void MainWindow::ShowAccountPage()
{
    if (!m_accountPage) return;
    m_workspaceStack->setCurrentWidget(m_accountPage);
    m_moduleList->clearSelection();
    m_headerTitle->setText(QStringLiteral("我的"));
    m_headerSearch->setEnabled(false);
    m_reportCenterButton->setChecked(false);
    m_accountButton->setChecked(true);
    UpdateSidebarResources(m_sidebarScenarioId);
}

void MainWindow::UpdateSidebarResources(const QString& scenarioId)
{
    m_sidebarScenarioId=scenarioId;
    QVBoxLayout* layout=qobject_cast<QVBoxLayout*>(m_sidebarResources->layout());
    while(QLayoutItem* item=layout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    const bool smartTaxVisible=m_smartTax &&
        m_workspaceStack->currentWidget()==m_workspacePages.value("smart-tax");
    const QList<QPair<QString,QString>> articles=SidebarArticlesForScenario(scenarioId);
    if(!smartTaxVisible || m_sidebar->width()<=100 || articles.isEmpty()) {
        m_sidebarResources->hide();
        return;
    }
    for(const auto& article:articles) {
        QPushButton* link=new QPushButton(article.first,m_sidebarResources);
        link->setObjectName("sidebarResourceLink");
        link->setProperty("resourceId",article.second);
        link->setFixedHeight(36);
        link->setCursor(Qt::PointingHandCursor);
        link->setFocusPolicy(Qt::StrongFocus);
        link->setToolTip(article.first);
        link->setStyleSheet(QStringLiteral("QPushButton#sidebarResourceLink{background:transparent;border:0;"
            "color:#1768B3;text-align:left;font-weight:600;text-decoration:underline;font-size:%1px;padding:0 3px;}"
            "QPushButton#sidebarResourceLink:disabled{color:#667B91;text-decoration:none;}"
            "QPushButton#sidebarResourceLink:focus{border:1px solid #1768B3;}")
            .arg(article.first.size()>=14?11:12));
        link->setEnabled(m_smartTax->HasLibraryArticle(article.second));
        if(!link->isEnabled())link->setToolTip(QStringLiteral("当前资料包缺少对应文章：")+article.first);
        const QString id=article.second;
        connect(link,&QPushButton::clicked,m_smartTax,[this,id](){m_smartTax->OpenLibraryArticle(id);});
        layout->addWidget(link);
    }
    layout->addStretch(1);
    m_sidebarResources->show();
}

void MainWindow::SetSidebarCollapsed(bool collapsed)
{
    m_sidebarCollapsed=collapsed;
    const qreal factor=property("windowReadabilityFactor").isValid()?property("windowReadabilityFactor").toDouble():1;
    m_sidebar->setFixedWidth(qRound((collapsed ? 64 : 190)*factor));
    for (const char* name : {"productName", "productDescription", "sidebarHint"})
        if (QLabel* label = m_sidebar->findChild<QLabel*>(name)) label->hide();
    for (int row = 0; row < m_moduleList->count(); ++row) {
        QListWidgetItem* item = m_moduleList->item(row);
        item->setText(collapsed ? QString() : item->data(Qt::UserRole + 1).toString());
        item->setToolTip(item->data(Qt::UserRole + 1).toString());
    }
    m_reportCenterButton->setText(collapsed ? QString() : QStringLiteral("报告中心"));
    m_accountButton->setText(collapsed ? QString() : QStringLiteral("我的"));
    m_reportCenterButton->setToolTip(QStringLiteral("报告中心"));
    m_accountButton->setToolTip(QStringLiteral("我的"));
    m_sidebarToggle->setIcon(style()->standardIcon(collapsed ? QStyle::SP_ArrowRight : QStyle::SP_ArrowLeft));
    m_sidebarToggle->setAccessibleName(collapsed ? QStringLiteral("展开导航") : QStringLiteral("收起导航"));
    m_sidebarToggle->setToolTip(m_sidebarToggle->accessibleName());
    UpdateSidebarResources(m_sidebarScenarioId);
}

#ifdef CAISHUI_ACCOUNT_CLIENT
void MainWindow::SetAccountClient(AccountClient* client, PayslipService* payslipService)
{
    m_payslipService = payslipService;
    QScrollArea* scroll = new QScrollArea(m_workspaceStack);
    scroll->setFrameShape(QFrame::NoFrame); scroll->setWidgetResizable(true);
    scroll->setWidget(new AccountWidget(client, scroll));
    m_accountPage = scroll; m_workspaceStack->addWidget(scroll);
    if (auto* invoices = FindWorkspace("purchase-sales-invoices"))
        invoices->SetPayslipService(payslipService);
    auto apply = [this]() {
        for (auto it = m_workspacePages.constBegin(); it != m_workspacePages.constEnd(); ++it) {
            const bool allowed = m_authorization && m_authorization->Allows(it.key());
            it.value()->setEnabled(allowed);
            if (!allowed && m_workspaceStack->currentWidget() == it.value())
                ShowAccountPage();
        }
    };
    connect(client, &AccountClient::Changed, this, apply);
    if(m_authorization)m_authorization->Watch(this,apply);
    apply(); ShowAccountPage();
}
#endif

AnalysisWorkspace* MainWindow::FindWorkspace(const QString& moduleId) const
{
    return m_workspaces.value(moduleId, 0);
}

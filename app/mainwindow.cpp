#include "mainwindow.h"
#include "startupappearance.h"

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
template <typename Dialog>
Dialog* CreateCalculatorDialog(QWidget* parent, WorkAuthorization* authorization)
{
    Dialog* dialog = new Dialog(parent);
    dialog->SetAuthorization(authorization);
    return dialog;
}

QIcon ModuleIcon(const QString& moduleId, const QPalette& palette, QStyle* style)
{
    static const QMap<QString, QPair<ushort, QString>> icons = {
        {"smart-tax", {0xf1ec, "#397ACC"}},               // calculator
        {"financial-statements", {0xf080, "#C8750D"}},    // bar-chart
        {"purchase-sales-invoices", {0xf0f6, "#448C64"}}, // file-text-o
        {"tax-library", {0xf02d, "#6257BE"}},             // book
        {"contract-library", {0xf15c, "#318BA2"}}         // file-text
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
    font.setPixelSize(20);
    QIcon result;
    // Keep a 24px logical box and sharp glyphs at common Windows scale factors.
    for (int scale : {1, 2, 3}) {
        QPixmap pixmap(24 * scale, 24 * scale);
        pixmap.setDevicePixelRatio(scale);
        pixmap.fill(Qt::transparent);
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::TextAntialiasing);
        painter.setFont(font);
        painter.setPen(color);
        painter.drawText(QRect(0, 0, 24, 24), Qt::AlignCenter, QString(QChar(icon->first)));
        painter.end();
        // Explicit selected/active pixmaps prevent the style from recoloring them.
        result.addPixmap(pixmap, QIcon::Normal);
        result.addPixmap(pixmap, QIcon::Active);
        result.addPixmap(pixmap, QIcon::Selected);
    }
    return result;
}
}

MainWindow::MainWindow(QWidget* parent, WorkAuthorization* authorization)
    : QMainWindow(parent),
      m_moduleList(0),
      m_workspaceStack(0),
      m_authorization(authorization)
{
    setObjectName("mainWindow");
    setWindowTitle(QStringLiteral("财税分析工具"));
    setWindowIcon(StartupAppearance::WindowIcon());
    setMinimumSize(1120, 720);
    resize(1360, 860);

    QWidget* centralWidget = new QWidget(this);
    centralWidget->setObjectName("appRoot");
    setCentralWidget(centralWidget);

    QHBoxLayout* shellLayout = new QHBoxLayout(centralWidget);
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);

    QFrame* sidebar = new QFrame(centralWidget);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(248);

    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(18, 26, 18, 22);
    sidebarLayout->setSpacing(0);

    QLabel* productLabel = new QLabel(QStringLiteral("财税分析工具"), sidebar);
    productLabel->setObjectName("productName");
    QLabel* productDescription = new QLabel(QStringLiteral("风险分析与智能算税"), sidebar);
    productDescription->setObjectName("productDescription");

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

    sidebarLayout->addWidget(productLabel);
    sidebarLayout->addSpacing(4);
    sidebarLayout->addWidget(productDescription);
    sidebarLayout->addSpacing(28);
    sidebarLayout->addWidget(m_moduleList, 1);
    sidebarLayout->addWidget(sidebarDivider);
    sidebarLayout->addSpacing(16);
    sidebarLayout->addWidget(usageHint);

    m_workspaceStack = new QStackedWidget(centralWidget);
    m_workspaceStack->setObjectName("workspaceStack");

    shellLayout->addWidget(sidebar);
    shellLayout->addWidget(m_workspaceStack, 1);

    const QList<AnalysisModuleDefinition> modules = ModuleCatalog::DefaultModules();
    for (const AnalysisModuleDefinition& definition : modules)
        RegisterModule(definition);

    connect(m_moduleList, &QListWidget::currentRowChanged,
            this, &MainWindow::ActivateModule);
    connect(m_moduleList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        ActivateModule(m_moduleList->row(item));
    });

    if (m_moduleList->count() > 0)
        m_moduleList->setCurrentRow(0);
}

void MainWindow::RegisterModule(const AnalysisModuleDefinition& definition)
{
    if (definition.id.isEmpty() || definition.title.isEmpty() || m_workspacePages.contains(definition.id))
        return;

    if (definition.workflow == AnalysisModuleDefinition::ResourceLibrary) {
        LibraryWorkspace* library = new LibraryWorkspace(definition.id == "tax-library" ? "articles" : "contracts", m_workspaceStack, true);
        library->SetAuthorization(m_authorization);
        m_workspacePages.insert(definition.id, library);
        m_workspaceStack->addWidget(library);
        QListWidgetItem* item = new QListWidgetItem(definition.title, m_moduleList);
        item->setData(Qt::UserRole, definition.id); item->setSizeHint(QSize(0, 56)); item->setToolTip(definition.description);
        item->setIcon(ModuleIcon(definition.id, m_moduleList->palette(), style()));
        return;
    }

    QScrollArea* scrollArea = new QScrollArea(m_workspaceStack);
    scrollArea->setObjectName("analysisScrollArea");
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setWidgetResizable(true);

    if (definition.workflow == AnalysisModuleDefinition::SmartTax) {
        SmartTaxWorkspace* smartTax = new SmartTaxWorkspace(scrollArea);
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
            {"qgq", [this]() { return CreateCalculatorDialog<QGQDlg>(this, m_authorization); }}
        };
        QMap<QString, QDialog*> calculatorDialogs;
        connect(smartTax, &SmartTaxWorkspace::CalculatorDialogRequested, this,
                [this, calculatorFactories, calculatorDialogs](const QString& id) mutable {
            if (m_authorization && !m_authorization->Allows("smart-tax")) return;
            const QString key = id == "equity-income" || id == "dividend" ? "qgq" : id;
            const auto factory = calculatorFactories.constFind(key);
            if (factory == calculatorFactories.constEnd()) return;
            QDialog* dialog = calculatorDialogs.value(key);
            if (!dialog) {
                dialog = factory.value()();
                calculatorDialogs.insert(key, dialog);
            }
            if (key == "qgq") static_cast<QGQDlg*>(dialog)->Session()->Activate(id == "dividend" ? "dividend" : "equity-income");
            dialog->show(); dialog->raise(); dialog->activateWindow();
        });
        scrollArea->setWidget(smartTax);
        connect(smartTax, &SmartTaxWorkspace::BrowseMaterialsRequested, this, [this](const QString& category) {
            if (m_authorization && !m_authorization->Allows("contract-library")) {
                ShowAccountPage();
                return;
            }
            LibraryWorkspace* library = qobject_cast<LibraryWorkspace*>(m_workspacePages.value("contract-library"));
            if (!library) return;
            library->ShowCategory(category);
            for (int row = 0; row < m_moduleList->count(); ++row)
                if (m_moduleList->item(row)->data(Qt::UserRole).toString() == "contract-library") m_moduleList->setCurrentRow(row);
        });
    } else {
        AnalysisWorkspace* workspace = new AnalysisWorkspace(definition, scrollArea);
        scrollArea->setWidget(workspace);
        m_workspaces.insert(definition.id, workspace);
        connect(workspace, &AnalysisWorkspace::ValidationRequested,
                this, &MainWindow::ValidationRequested);
        connect(workspace, &AnalysisWorkspace::GenerationRequested,
                this, &MainWindow::GenerationRequested);
        connect(workspace, &AnalysisWorkspace::ReviewRequested, this, &MainWindow::ReviewRequested);
        connect(workspace, &AnalysisWorkspace::ExportRequested, this, &MainWindow::ExportRequested);
    }
    m_workspacePages.insert(definition.id, scrollArea);
    m_workspaceStack->addWidget(scrollArea);

    QListWidgetItem* item = new QListWidgetItem(definition.title, m_moduleList);
    item->setData(Qt::UserRole, definition.id);
    item->setSizeHint(QSize(0, 56));
    item->setToolTip(definition.description);
    item->setIcon(ModuleIcon(definition.id, m_moduleList->palette(), style()));

}

void MainWindow::changeEvent(QEvent* event)
{
    QMainWindow::changeEvent(event);
    if (event->type() == QEvent::PaletteChange && m_moduleList) {
        for (int row = 0; row < m_moduleList->count(); ++row) {
            QListWidgetItem* item = m_moduleList->item(row);
            item->setIcon(ModuleIcon(item->data(Qt::UserRole).toString(), palette(), style()));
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
    QWidget* page = m_workspacePages.value(moduleId, 0);
    if (page) {
        m_workspaceStack->setCurrentWidget(page);
        if (m_accountButton) m_accountButton->setChecked(false);
    }
}

void MainWindow::ShowAccountPage()
{
    if (!m_accountPage) return;
    m_workspaceStack->setCurrentWidget(m_accountPage);
    m_moduleList->setCurrentRow(-1);
    if (m_accountButton) m_accountButton->setChecked(true);
}

#ifdef CAISHUI_ACCOUNT_CLIENT
void MainWindow::SetAccountClient(AccountClient* client)
{
    QScrollArea* scroll = new QScrollArea(m_workspaceStack);
    scroll->setFrameShape(QFrame::NoFrame); scroll->setWidgetResizable(true);
    scroll->setWidget(new AccountWidget(client, scroll));
    m_accountPage = scroll; m_workspaceStack->addWidget(scroll);
    QPushButton* accountButton = new QPushButton(QStringLiteral("我的"), m_moduleList->parentWidget());
    m_accountButton = accountButton; accountButton->setCheckable(true);
    accountButton->setObjectName("accountSecondary");
    qobject_cast<QVBoxLayout*>(m_moduleList->parentWidget()->layout())->addWidget(accountButton);
    connect(accountButton, &QPushButton::clicked, this, &MainWindow::ShowAccountPage);
    auto apply = [this]() {
        for (auto it = m_workspacePages.constBegin(); it != m_workspacePages.constEnd(); ++it) {
            const bool allowed = m_authorization && m_authorization->Allows(it.key());
            it.value()->setEnabled(allowed);
            if (!allowed && m_workspaceStack->currentWidget() == it.value())
                ShowAccountPage();
        }
    };
    connect(client, &AccountClient::Changed, this, apply);
    QTimer* clock = new QTimer(this); clock->setInterval(1000);
    connect(clock, &QTimer::timeout, this, apply); clock->start();
    apply(); ShowAccountPage();
}
#endif

AnalysisWorkspace* MainWindow::FindWorkspace(const QString& moduleId) const
{
    return m_workspaces.value(moduleId, 0);
}

#ifndef SMARTTAXWORKSPACE_H
#define SMARTTAXWORKSPACE_H
#include <QToolButton>
#include <QHash>
#include <QElapsedTimer>

#include "smarttaxengine.h"
#include "salaryraisepanel.h"
#include "individualcompanypanel.h"
#include "librarycatalog.h"
#include "dialogs/contracttemplatedialog.h"
#include "workauthorization.h"
#include "bonusplanningstate.h"
#include "multisourceincomepanel.h"
#include <QWidget>
#include <QVariant>
#include <QPointer>

class QComboBox;
class QTimer;
class QCheckBox;
class QVBoxLayout;
class QSplitter;
class QTabBar;
class QLabel;
class QLineEdit;
class QPushButton;
class QTextBrowser;
namespace OriginalHelp { class Footer; }
class SmartTaxCalculationThread;
class SmartTaxRecordImportThread;
class QTableWidget;
class QTemporaryDir;
class QGridLayout;
class QHBoxLayout;
class QFrame;
class QResizeEvent;
class QHideEvent;
class QShowEvent;
class QScrollArea;
class ScenarioHelpDialog;
class QDialog;
class QVariantAnimation;
class SalaryMeasurementPanel;
class BonusPlanningPanel;
class MonthlyPayrollPanel;
class IndividualTaxPanel;
class InvoiceTaxPanel;
namespace RetirementUi { class Panel; }
class CapitalAssessmentPanel;
namespace ProcurementUi { class Panel; }
class PersonalInvoicePanel;
class VehicleRentalPanel;
class AffiliationPanel;
class LoanInterestPanel;
class BusinessEntityPanel;
namespace TaxCost { class Panel; }
class VehicleTradePanel;
class CapitalReductionPanel;

class SmartTaxWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit SmartTaxWorkspace(QWidget* parent = 0);
    ~SmartTaxWorkspace();
    QString ResultHtml() const;
    bool SaveResult(const QString& path, QString* error = 0) const;
    bool StartRecordImport(const QString& path);
    bool OpenScenario(const QString& id);
    bool HasLibraryArticle(const QString& id) const;
    void OpenLibraryArticle(const QString& id);
    void SetSearchQuery(const QString& query);
    void ShowHome();
    void SetDisplayScale(qreal factor);
    void SetAuthorization(WorkAuthorization* authorization);

signals:
    void CalculatorDialogRequested(const QString& id);
    void BrowseMaterialsRequested(const QString& category);
    void ScenarioChanged(const QString& id);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void ChangeScenario();
    void ChangeUnit(int index);
    void Invalidate();
    void Calculate();
    void CalculationFinished();
    void StartAnnualPreview();
    void Reset();
    void Export();
    void OpenReport();
    void AddShareholder();
    void UpdateShareholderRoles();
    void RefreshEquityBoard();
    void UpdateConditionalFields();
    void AddRecord();
    void ShowCategories();
    void FilterCategories();
    void ToggleFavorite(int index);

private:
    qreal m_displayScale = 1;
    const SmartTaxScenario& CurrentScenario() const;
    void EnsureSalaryPanel();
    void EnsureIndividualPanel();
    QString RenderResult(const SmartTaxResult& result,const SmartTaxScenario* reportScenario=nullptr) const;
    void ShowError(const QString& message, const QString& field = QString());
    void OpenCategory(int index);
    void ScrollToTop();
    void ArrangeFields();
    void RefreshFormGeometry();
    void UpdateMaterialLinks();
    void OpenHelp(const SmartTaxScenario& scenario,const QString& anchor = QString());
    void InvalidateResult();
    void RecordRecent(const QString& id);
    void RefreshRecent();
    bool IsSampleScenario(const QString& id) const;
    QVariantMap CaptureDraft(const QString& id) const;
    QVariantMap DefaultSampleDraft(const SmartTaxScenario& scenario) const;
    void RestoreDraft(const QString& id, bool invoiceTypeOnly);
    void RestoreTableDraft(const QString& id);
    void RefreshRecordPage();
    void SyncPeopleDeductions();
    void BuildBatchPlanningPanel();
    void BuildBonusPlanningPanel();
    void BuildSalaryRaisePanel();
    void BuildIndividualCompanyPanel();
    void BuildPropertyRentalPanel();
    void BuildVehicleRentalPanel();
    QPointer<VehicleRentalPanel> m_vehicleRentalPanel;
    void BuildSeverancePanel();
    void UpdateSeveranceResultGeometry();
    void ShowMonthlyPayrollPanel();
    IndividualTaxPanel* m_individualPanel = nullptr;
    void ShowInvoiceTaxPanel();
    InvoiceTaxPanel* m_invoiceTaxPanel = nullptr;
    void ShowRetirementPanel();
    RetirementUi::Panel* m_retirementPanel = nullptr;
    void ShowProcurementPanel();
    void ShowPersonalInvoicePanel();
    void ShowAffiliationPanel();
    AffiliationPanel* m_affiliationPanel = nullptr;
    void ShowLoanInterestPanel();
    LoanInterestPanel* m_loanPanel = nullptr;
    void ShowBusinessEntityPanel();
    BusinessEntityPanel* m_businessEntityPanel = nullptr;
    void ShowTaxCostPanel();
    TaxCost::Panel* m_taxCostPanel = nullptr;
    void ShowVehicleTradePanel();
    void ShowCapitalReductionPanel();
    int EquityRowForSlot(int slot) const;
    void UpdateBodyLayout();
    void QueueVatLayoutPaint();
    void FitVatActions(int viewportWidth);
    void BuildCapitalAssessmentPanel();
    void RestoreCapitalAssessmentPage();
    CapitalAssessmentPanel* m_capitalPanel = nullptr;
    QList<QPointer<QWidget>> m_capitalVisibleWidgets;
    QList<int> m_capitalRootStretches;
    QMargins m_capitalMargins;
    int m_capitalSpacing = 0;
    void UpdateInvoiceUpliftGeometry();
    void FitDocumentPageHeight();
    void OpenInvoiceUpliftMargin();
    void OpenInvoiceUpliftVat();
    Qt::ScrollBarPolicy m_invoiceResultVertical = Qt::ScrollBarAsNeeded;
    Qt::ScrollBarPolicy m_invoiceResultHorizontal = Qt::ScrollBarAsNeeded;
    void UpdateAnnualResultGeometry();
    void ArrangeBossIncomeFields();
    void UpdateBossIncomeResultGeometry();
    void UpdateMultiSourceResultGeometry();
    MultiSourceIncomeState m_multiSourceState;
    MultiSourceIncomePanel* m_multiSourcePanel = nullptr;
    Qt::ScrollBarPolicy m_multiSourceResultVertical = Qt::ScrollBarAsNeeded;
    Qt::ScrollBarPolicy m_multiSourceResultHorizontal = Qt::ScrollBarAsNeeded;
    void UpdatePeopleResultGeometry();
    void RestorePeoplePage();
    void OpenPeopleSocialContribution();
    void OpenPeopleDeductionItems();
    void ClearFieldErrors();
    void OpenSocialContribution();
    bool ConfigureSocialContribution(int requestedMode);
    void SelectAnnualSocialMode(int requestedMode);
    void UpdateAnnualComputedFields();
    bool BuildAnnualPlanningRequest(SmartTaxRequest* request,QString* error,QString* field) const;
    void QueueAnnualPreview();
    void CancelAnnualPreview();
    void ClearAnnualComputedAmounts();
    void ApplyAnnualComputedAmounts(const SmartTaxResult& result);
    void OpenDeductionItems();
    void OpenIncomeFormsSocialContribution();
    void OpenIntermediarySocialContribution();
    void OpenIncomeFormsDeductionItems();
    void OpenInternetLaborSocialContribution();
    void OpenInternetLaborDeductionItems();
    void UpdateIncomeFormsResultGeometry();
    void UpdateIntermediaryResultGeometry();
    void OpenIntermediaryDeductionItems();
    DeductionSnapshot m_intermediaryDeductions;
    SocialContributionRules m_intermediarySocialRules;
    bool m_intermediaryReportReady = false;
    void UpdateInternetLaborResultGeometry();

    QWidget *m_home, *m_detail, *m_categoryGrid;
    OriginalHelp::Footer* m_originalHelpFooter;
    QFrame* m_annualFrameOuter = nullptr;
    QFrame* m_annualFrameInner = nullptr;
    QLineEdit* m_search;
    QLabel *m_catalogStatus, *m_categoryTitle;
    QLabel* m_recordingCategory = nullptr;
    QGridLayout* m_grid;
    QList<QPushButton*> m_categoryButtons;
    QList<QLabel*> m_groupTitles;
    QList<QPushButton*> m_groupFilters;
    QList<int> m_displayOrder;
    QHBoxLayout* m_recentLinks = nullptr;
    QLabel* m_recentEmpty = nullptr;
    QStringList m_favorites;
    QStringList m_recentRecords;
    int m_activeGroup = -1;
    bool m_trackRecent = false;
    int m_categoryIndex = -1;
    int m_gridColumns = 4;
    int m_homeScrollPosition = 0;

    QList<SmartTaxScenario> m_scenarios;
    QHash<QString, int> m_scenarioIndex;
    QTabBar* m_scenario;
    QToolButton* m_moreScenarios = nullptr;
    QComboBox* m_unit;
    QLabel *m_description, *m_basis, *m_status, *m_breadcrumb = nullptr;
    QLabel* m_unitLabel = nullptr;
    QLabel* m_resultUnitLabel = nullptr;
    QWidget* m_introSpacer = nullptr;
    QPointer<QVariantAnimation> m_annualShiftAnimation;
    QWidget* m_bodyLead = nullptr;
    QWidget* m_bodyTrail = nullptr;
    QVBoxLayout* m_form;
    QWidget* m_actionRowHost = nullptr;
    QSplitter* m_body;
    SalaryMeasurementPanel* m_salaryPanel = nullptr;
    QWidget* m_resultSpacer = nullptr;
    QWidget* m_annualLinks = nullptr;
    QList<QPushButton*> m_footerLinks;
    QHBoxLayout* m_resultHeaderLayout = nullptr;
    QHBoxLayout* m_resultActionsLayout = nullptr;
    QHBoxLayout* m_bodyLineLayout = nullptr;
    QLabel *m_inputTitle, *m_resultTitle;
    QPushButton* m_annualMonthly = nullptr;
    QMap<QString,QWidget*> m_fieldCells;
    QMap<QString,QLabel*> m_fieldLabels;
    QList<QGridLayout*> m_fieldGrids;
    QMap<QString,QWidget*> m_inputs;
    BonusPlanningPanel* m_bonusPanel = nullptr;
    QWidget* m_bonusOriginalForm = nullptr;
    BonusPlanningState m_bonusState;
    QPointer<SalaryRaisePanel> m_salaryRaisePanel;
    SalaryRaiseState m_salaryRaiseState;
    QPointer<IndividualCompanyPanel> m_individualCompanyPanel;
    IndividualCompanyState m_individualCompanyState;
    SocialContributionRules m_socialRules;
    DeductionSnapshot m_deductions;
    SocialContributionRules m_incomeFormsSocialRules;
    DeductionSnapshot m_incomeFormsDeductions;
    SocialContributionRules m_internetLaborSocialRules;
    DeductionSnapshot m_internetLaborDeductions;
    QMap<QString,QLabel*> m_fieldErrors;
    QMap<QString,QVariantMap> m_drafts;
    QMap<QString,QVariantMap> m_initialDrafts;
    QString m_formScenarioId;
    QString m_activeScenarioId;
    bool m_skipDraftSnapshot = false;
    QTextBrowser* m_result;
    QWidget* m_resultCards = nullptr;
    QTextBrowser* m_dualResult = nullptr;
    QPushButton* m_dualCalculate = nullptr;
    QPushButton* m_dualReport = nullptr;
    QString m_dualResultHtml;
    QWidget* m_intermediaryPaymentHost = nullptr;
    QDialog* m_extraFields = nullptr;
    QPushButton* m_extraFieldsButton = nullptr;
    QList<QTextBrowser*> m_resultCardBrowsers;
    QPushButton *m_calculate, *m_export, *m_copy, *m_openReport;
    QPushButton* m_clearResult = nullptr;
    QWidget* m_actionLead = nullptr;
    QWidget* m_actionGap = nullptr;
    QTableWidget* m_shareholders;
    QList<QPushButton*> m_equitySlots;
    QComboBox* m_equityType = nullptr;
    QLineEdit* m_equityShare = nullptr;
    QComboBox* m_equityRole = nullptr;
    QWidget* m_ownershipPreview = nullptr;
    QTableWidget* m_records;
    ProcurementUi::Panel* m_procurementPanel=nullptr;
    MonthlyPayrollPanel* m_monthlyPanel = nullptr;
    PersonalInvoicePanel* m_personalInvoicePanel = nullptr;
    VehicleTradePanel* m_vehiclePanel = nullptr;
    CapitalReductionPanel* m_capitalReductionPanel = nullptr;
    QLabel* m_batchCount = nullptr;
    QLabel* m_batchSummary = nullptr;
    SmartTaxResult m_batchResult;
    QCheckBox* m_peopleSync = nullptr;
    bool m_peopleSyncSuspended = false;
    int m_recordPage = 0;
    QPushButton* m_recordPrevious = nullptr;
    QPushButton* m_recordNext = nullptr;
    QLabel* m_recordPageLabel = nullptr;
    QLabel* m_shareTotal;
    QCheckBox* m_ownershipConfirmed = nullptr;
    QTemporaryDir* m_previewDirectory;
    QWidget* m_inputForm;
    QScrollArea* m_formScroll = nullptr;
    SmartTaxCalculationThread* m_worker;
    QTimer* m_annualPreviewTimer = nullptr;
    SmartTaxCalculationThread* m_annualPreviewWorker = nullptr;
    quint64 m_annualPreviewRevision = 0;
    bool m_annualPreviewPending = false;
    SmartTaxRecordImportThread* m_importWorker = nullptr;
    QPushButton* m_recordImport = nullptr;
    QPushButton* m_sourceHelp = nullptr;
    QPushButton* m_materialMenuButton = nullptr;
    QWidget* m_supportRow = nullptr;
    quint64 m_revision, m_runningRevision;
    WorkAuthorization* m_closureAuthorization=nullptr;
    quint64 m_closureAuthorizationRevision=0;
    QString m_runningScenarioId;
    SmartTaxRequest::Unit m_currentUnit;
    QString m_resultHtml;
    QVariantMap m_documentResult;
    QString m_documentScenario;
    quint64 m_documentRevision=0;
    void BindBusinessDocument(QPushButton* button,const QString& kind);
    void RefreshBusinessDocuments();
    void OpenBusinessDocument(const QString& kind);
    void SetBusinessResult(const SmartTaxResult& result);

    int m_annualResultWidth = 0;
    QLabel* m_bossElapsed = nullptr;
    QElapsedTimer m_bossTimer;
    Qt::ScrollBarPolicy m_peopleResultVerticalPolicy = Qt::ScrollBarAsNeeded;
    Qt::ScrollBarPolicy m_peopleFormVerticalPolicy = Qt::ScrollBarAsNeeded;
    int m_peopleFormContentsSpacing = 12;
    QString m_peopleFormStyle;
    int m_peopleResultMinimumHeight = 120;
    int m_peopleResultMaximumHeight = QWIDGETSIZE_MAX;
    qreal m_peopleResultTextWidth = -1;
    qreal m_peopleResultDocumentMargin = 0;
    SocialContributionRules m_peopleSocialRules;
    DeductionSnapshot m_peopleDeductions;
    LibraryCatalog m_materialCatalog;
    QWidget* m_materialLinks = nullptr;
    QGridLayout* m_materialGrid = nullptr;
    QMetaObject::Connection m_authorizationChanged;
    WorkAuthorization* m_authorization = nullptr;
    QMap<QString,ScenarioHelpDialog*> m_helpDialogs;
    ContractDialogCache m_contractDialogs;
    QHBoxLayout* m_vatSecondaryRow = nullptr;
    QPushButton* m_vatSecondaryClear = nullptr;
    bool m_fittingVat = false;
    bool m_vatPaintQueued = false;
};
#endif

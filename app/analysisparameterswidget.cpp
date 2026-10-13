#include "analysisparameterswidget.h"

#include <QComboBox>
#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QStringList>
#include <QStyle>
#include <QToolButton>
#include <QVBoxLayout>

namespace
{
QLabel* CreateFieldLabel(const QString& text, QComboBox* buddy, QWidget* parent)
{
    QLabel* label = new QLabel(text, parent);
    label->setObjectName("analysisParameterLabel");
    label->setBuddy(buddy);
    return label;
}
}

AnalysisParametersWidget::AnalysisParametersWidget(QWidget* parent)
    : QFrame(parent),
      m_toggleButton(0),
      m_summaryLabel(0),
      m_body(0),
      m_industryCombo(0),
      m_taxpayerTypeCombo(0),
      m_enterpriseSizeCombo(0),
      m_regionCombo(0),
      m_updating(false)
{
    setObjectName("analysisParametersPanel");

    QVBoxLayout* panelLayout = new QVBoxLayout(this);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    panelLayout->setSpacing(0);

    QWidget* header = new QWidget(this);
    header->setObjectName("analysisParametersHeader");
    QHBoxLayout* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 10, 16, 10);
    headerLayout->setSpacing(10);

    m_toggleButton = new QToolButton(header);
    m_toggleButton->setObjectName("analysisParametersToggle");
    m_toggleButton->setText(QStringLiteral("分析参数"));
    m_toggleButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_toggleButton->setArrowType(Qt::DownArrow);
    m_toggleButton->setCheckable(true);
    m_toggleButton->setChecked(true);
    m_toggleButton->setAccessibleName(QStringLiteral("展开或折叠分析参数"));

    m_summaryLabel = new QLabel(header);
    m_summaryLabel->setObjectName("analysisParametersSummary");
    m_summaryLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    headerLayout->addWidget(m_toggleButton);
    headerLayout->addStretch();
    headerLayout->addWidget(m_summaryLabel, 1);

    m_body = new QWidget(this);
    m_body->setObjectName("analysisParametersBody");
    QGridLayout* fieldsLayout = new QGridLayout(m_body);
    fieldsLayout->setContentsMargins(16, 4, 16, 14);
    fieldsLayout->setHorizontalSpacing(14);
    fieldsLayout->setVerticalSpacing(6);

    m_industryCombo = new QComboBox(m_body);
    m_industryCombo->setObjectName("analysisIndustrySelect");
    m_industryCombo->setAccessibleName(QStringLiteral("行业"));
    AddOptions(m_industryCombo, AnalysisIndustryOptions());

    m_taxpayerTypeCombo = new QComboBox(m_body);
    m_taxpayerTypeCombo->setObjectName("analysisTaxpayerTypeSelect");
    m_taxpayerTypeCombo->setAccessibleName(QStringLiteral("纳税人类型"));
    AddOptions(m_taxpayerTypeCombo, AnalysisTaxpayerTypeOptions());

    m_enterpriseSizeCombo = new QComboBox(m_body);
    m_enterpriseSizeCombo->setObjectName("analysisEnterpriseSizeSelect");
    m_enterpriseSizeCombo->setAccessibleName(QStringLiteral("企业规模"));
    AddOptions(m_enterpriseSizeCombo, AnalysisEnterpriseSizeOptions());

    m_regionCombo = new QComboBox(m_body);
    m_regionCombo->setObjectName("analysisRegionSelect");
    m_regionCombo->setAccessibleName(QStringLiteral("地区"));
    AddOptions(m_regionCombo, AnalysisRegionOptions());

    const QList<QComboBox*> comboBoxes = QList<QComboBox*>()
        << m_industryCombo
        << m_taxpayerTypeCombo
        << m_enterpriseSizeCombo
        << m_regionCombo;
    const QStringList labels = QStringList()
        << QStringLiteral("行业 *")
        << QStringLiteral("纳税人类型 *")
        << QStringLiteral("企业规模 *")
        << QStringLiteral("地区 *");
    for (int index=0; index<comboBoxes.count(); ++index)
    {
        QComboBox* comboBox = comboBoxes.at(index);
        comboBox->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        comboBox->setMinimumContentsLength(8);
        fieldsLayout->addWidget(CreateFieldLabel(labels.at(index), comboBox, m_body), 0, index);
        fieldsLayout->addWidget(comboBox, 1, index);
        fieldsLayout->setColumnStretch(index, 1);
        connect(comboBox,
                static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this,
                &AnalysisParametersWidget::HandleSelectionChanged);
    }

    panelLayout->addWidget(header);
    panelLayout->addWidget(m_body);

    connect(m_toggleButton, &QToolButton::toggled,
            this, &AnalysisParametersWidget::ToggleExpanded);

    UpdateSummary();
}

void AnalysisParametersWidget::UseFinancialOverviewLayout()
{
    if (m_financialBody) return;
    m_financialBody = new QWidget(this);
    m_financialBody->setObjectName("financialParameterGroups");
    QHBoxLayout* groupsLayout = new QHBoxLayout(m_financialBody);
    groupsLayout->setContentsMargins(0, 0, 0, 0);
    groupsLayout->setSpacing(6);
    const QList<QComboBox*> fields = {m_industryCombo, m_taxpayerTypeCombo,
                                     m_enterpriseSizeCombo, m_regionCombo};
    const QList<QList<AnalysisParameterOption>> options = {AnalysisIndustryOptions(),
        AnalysisTaxpayerTypeOptions(), AnalysisEnterpriseSizeOptions(), AnalysisRegionOptions()};
    const QStringList titles = {QStringLiteral("行业选择"), QStringLiteral("企业类型选择"),
        QStringLiteral("企业属性选择"), QStringLiteral("企业地区选择")};
    const QStringList descriptions = {QStringLiteral("不同行业相关财税指标合理值不同"),
        QStringLiteral("不同类型企业增值税缴纳方式不同"), QStringLiteral("不同属性企业所得税缴纳方式不同"),
        QStringLiteral("不同地区企业附加税计算方式不同")};
    for (int field = 0; field < fields.size(); ++field)
    {
        QFrame* card = new QFrame(m_financialBody);
        card->setObjectName("financialParameterGroup");
        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 7, 10, 7);
        cardLayout->setSpacing(5);
        QLabel* title = new QLabel(titles.at(field), card);
        title->setObjectName("financialParameterTitle");
        title->setAlignment(Qt::AlignCenter);
        cardLayout->addWidget(title);
        QLabel* description = new QLabel(descriptions.at(field), card);
        description->setObjectName("financialParameterDescription");
        description->setWordWrap(true);
        cardLayout->addWidget(description);
        QGridLayout* choices = new QGridLayout;
        choices->setContentsMargins(0, 0, 0, 0);
        choices->setHorizontalSpacing(4);
        choices->setVerticalSpacing(2);
        QButtonGroup* group = new QButtonGroup(card);
        group->setExclusive(true);
        const int columns = field == 0 ? 2 : 1;
        for (int index = 0; index < options.at(field).size(); ++index)
        {
            const AnalysisParameterOption& option = options.at(field).at(index);
            QRadioButton* choice = new QRadioButton(option.label, card);
            choice->setObjectName("financialParameterChoice");
            choice->setProperty("parameterValue", option.value);
            choice->setToolTip(option.label);
            group->addButton(choice, index + 1);
            choices->addWidget(choice, index / columns, index % columns);
            QComboBox* combo = fields.at(field);
            connect(choice, &QRadioButton::clicked, this, [combo, index] {
                combo->setCurrentIndex(index + 1);
            });
        }
        QComboBox* combo = fields.at(field);
        connect(combo, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, [group](int index) {
            group->setExclusive(false);
            for (QAbstractButton* button : group->buttons()) button->setChecked(false);
            group->setExclusive(true);
            if (QAbstractButton* button = group->button(index)) button->setChecked(true);
        });
        cardLayout->addLayout(choices);
        cardLayout->addStretch();
        groupsLayout->addWidget(card, 1);
        if (QAbstractButton* selected = group->button(combo->currentIndex())) selected->setChecked(true);
    }
    qobject_cast<QVBoxLayout*>(layout())->addWidget(m_financialBody);
    m_body->hide();
    m_toggleButton->parentWidget()->hide();
    setObjectName("financialParametersPanel");
}

AnalysisParameters AnalysisParametersWidget::Parameters() const
{
    AnalysisParameters parameters;
    parameters.industry = m_industryCombo->currentData().toString();
    parameters.taxpayerType = m_taxpayerTypeCombo->currentData().toString();
    parameters.enterpriseSize = m_enterpriseSizeCombo->currentData().toString();
    parameters.region = m_regionCombo->currentData().toString();
    return parameters;
}

bool AnalysisParametersWidget::IsComplete() const
{
    return Parameters().IsComplete();
}

void AnalysisParametersWidget::SetParameters(const AnalysisParameters& parameters)
{
    m_updating = true;
    SetComboValue(m_industryCombo, parameters.industry);
    SetComboValue(m_taxpayerTypeCombo, parameters.taxpayerType);
    SetComboValue(m_enterpriseSizeCombo, parameters.enterpriseSize);
    SetComboValue(m_regionCombo, parameters.region);
    m_updating = false;

    if (!IsComplete())
    {
        QSignalBlocker blocker(m_toggleButton);
        m_toggleButton->setChecked(true);
        ToggleExpanded(true);
    }

    UpdateSummary();
    emit ParametersChanged();
}

void AnalysisParametersWidget::Clear()
{
    SetParameters(AnalysisParameters());
}

void AnalysisParametersWidget::HandleSelectionChanged()
{
    if (m_updating)
        return;

    if (!IsComplete() && !m_toggleButton->isChecked())
    {
        QSignalBlocker blocker(m_toggleButton);
        m_toggleButton->setChecked(true);
        ToggleExpanded(true);
    }

    UpdateSummary();
    emit ParametersChanged();
}

void AnalysisParametersWidget::ToggleExpanded(bool expanded)
{
    if (m_financialBody) { m_body->hide(); return; }
    if (!expanded && !IsComplete())
    {
        QSignalBlocker blocker(m_toggleButton);
        m_toggleButton->setChecked(true);
        m_toggleButton->setToolTip(QStringLiteral("请先完成四项必填参数"));
        return;
    }

    m_body->setVisible(expanded);
    m_toggleButton->setArrowType(expanded ? Qt::DownArrow : Qt::RightArrow);
    m_toggleButton->setToolTip(expanded
        ? QStringLiteral("折叠分析参数")
        : QStringLiteral("展开分析参数"));
}

void AnalysisParametersWidget::AddOptions(
    QComboBox* comboBox,
    const QList<AnalysisParameterOption>& options)
{
    comboBox->addItem(QStringLiteral("请选择"), QString());
    for (const AnalysisParameterOption& option : options)
        comboBox->addItem(option.label, option.value);
}

void AnalysisParametersWidget::SetComboValue(QComboBox* comboBox, const QString& value)
{
    const int index = comboBox->findData(value);
    comboBox->setCurrentIndex(index >= 0 ? index : 0);
}

void AnalysisParametersWidget::UpdateSummary()
{
    const AnalysisParameters parameters = Parameters();
    if (parameters.IsComplete())
    {
        m_summaryLabel->setText(parameters.Summary());
        m_summaryLabel->setProperty("complete", true);
        m_toggleButton->setToolTip(m_toggleButton->isChecked()
            ? QStringLiteral("折叠分析参数")
            : QStringLiteral("展开分析参数"));
    }
    else
    {
        m_summaryLabel->setText(QStringLiteral("4 项必填，请逐项选择"));
        m_summaryLabel->setProperty("complete", false);
        m_toggleButton->setToolTip(QStringLiteral("请先完成四项必填参数"));
    }

    m_summaryLabel->style()->unpolish(m_summaryLabel);
    m_summaryLabel->style()->polish(m_summaryLabel);
}

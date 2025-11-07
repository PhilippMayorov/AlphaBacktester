#include "StrategyParameterDialog.h"
#include <QVBoxLayout>
#include <QMessageBox>

StrategyParameterDialog::StrategyParameterDialog(const QString& strategyName, QWidget *parent)
    : QDialog(parent)
    , m_strategyName(strategyName)
    , m_formLayout(new QFormLayout)
    , m_buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel))
{
    setupUI();
}

StrategyParameterDialog::~StrategyParameterDialog()
{
    // Qt parent-child ownership handles cleanup
}

void StrategyParameterDialog::setupUI()
{
    setWindowTitle("Configure " + m_strategyName + " Strategy");
    setModal(true);
    setMinimumWidth(400);

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Add description label
    QLabel *descLabel = new QLabel(
        "Configure parameters for <b>" + m_strategyName + "</b> strategy.\n"
        "Default values are provided. Adjust as needed."
    );
    descLabel->setWordWrap(true);
    descLabel->setStyleSheet("QLabel { margin-bottom: 10px; }");
    mainLayout->addWidget(descLabel);

    // Add form layout for parameters
    mainLayout->addLayout(m_formLayout);

    // Setup strategy-specific parameters
    if (m_strategyName == "Moving Average" || m_strategyName == "MA") {
        setupMovingAverageParameters();
    }
    else if (m_strategyName == "Mean Reversion") {
        setupMeanReversionParameters();
    }
    else if (m_strategyName == "Momentum") {
        setupMomentumParameters();
    }
    else if (m_strategyName == "Buy and Hold") {
        setupBuyAndHoldParameters();
    }

    // Add button box
    mainLayout->addWidget(m_buttonBox);

    // Connect signals
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &StrategyParameterDialog::validateAndAccept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    setLayout(mainLayout);
}

void StrategyParameterDialog::setupMovingAverageParameters()
{
    addIntParameter("shortWindow", "Short Window Period:", 10, 1, 100, " days");
    addIntParameter("longWindow", "Long Window Period:", 50, 2, 200, " days");

    // Add informational label
    QLabel *infoLabel = new QLabel(
        "<i>The short window must be less than the long window.\n"
        "Typical values: Short=10-20, Long=50-200</i>"
    );
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet("QLabel { color: #666; font-size: 9pt; margin-top: 5px; }");
    m_formLayout->addRow("", infoLabel);
}

void StrategyParameterDialog::setupMeanReversionParameters()
{
    addIntParameter("lookbackPeriod", "Lookback Period:", 20, 5, 100, " days");
    addDoubleParameter("deviationThreshold", "Deviation Threshold:", 2.0, 0.5, 5.0, 1);

    // Add informational label
    QLabel *infoLabel = new QLabel(
        "<i>Lookback period: Rolling window for mean calculation.\n"
        "Deviation threshold: Number of standard deviations for signal.</i>"
    );
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet("QLabel { color: #666; font-size: 9pt; margin-top: 5px; }");
    m_formLayout->addRow("", infoLabel);
}

void StrategyParameterDialog::setupMomentumParameters()
{
    addIntParameter("momentumPeriod", "Momentum Period:", 14, 5, 50, " days");
    addDoubleParameter("threshold", "Signal Threshold:", 0.0, -10.0, 10.0, 2);

    // Add informational label
    QLabel *infoLabel = new QLabel(
        "<i>Momentum period: Period for momentum calculation.\n"
        "Threshold: Minimum momentum value for signal generation.</i>"
    );
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet("QLabel { color: #666; font-size: 9pt; margin-top: 5px; }");
    m_formLayout->addRow("", infoLabel);
}

void StrategyParameterDialog::setupBuyAndHoldParameters()
{
    // Buy and Hold has no parameters
    QLabel *noParamsLabel = new QLabel(
        "<i>This strategy has no configurable parameters.\n"
        "It simply buys at the start and holds until the end.</i>"
    );
    noParamsLabel->setWordWrap(true);
    noParamsLabel->setStyleSheet("QLabel { color: #666; font-size: 10pt; margin: 10px; }");
    m_formLayout->addRow(noParamsLabel);
}

void StrategyParameterDialog::addIntParameter(const QString& name, const QString& label,
                                               int defaultValue, int min, int max, const QString& suffix)
{
    QSpinBox *spinBox = new QSpinBox(this);
    spinBox->setMinimum(min);
    spinBox->setMaximum(max);
    spinBox->setValue(defaultValue);
    spinBox->setSuffix(suffix);
    spinBox->setMinimumWidth(150);

    m_intParameters[name] = spinBox;
    m_formLayout->addRow(label, spinBox);
}

void StrategyParameterDialog::addDoubleParameter(const QString& name, const QString& label,
                                                  double defaultValue, double min, double max, int decimals)
{
    QDoubleSpinBox *spinBox = new QDoubleSpinBox(this);
    spinBox->setMinimum(min);
    spinBox->setMaximum(max);
    spinBox->setValue(defaultValue);
    spinBox->setDecimals(decimals);
    spinBox->setMinimumWidth(150);

    m_doubleParameters[name] = spinBox;
    m_formLayout->addRow(label, spinBox);
}

void StrategyParameterDialog::validateAndAccept()
{
    // Validate Moving Average parameters
    if (m_strategyName == "Moving Average" || m_strategyName == "MA") {
        int shortWindow = m_intParameters["shortWindow"]->value();
        int longWindow = m_intParameters["longWindow"]->value();

        if (shortWindow >= longWindow) {
            QMessageBox::warning(this, "Invalid Parameters",
                "Short window period must be less than long window period.\n\n"
                "Please adjust the values and try again.");
            return;
        }
    }

    // Validate Mean Reversion parameters
    if (m_strategyName == "Mean Reversion") {
        double threshold = m_doubleParameters["deviationThreshold"]->value();
        
        if (threshold <= 0) {
            QMessageBox::warning(this, "Invalid Parameters",
                "Deviation threshold must be greater than zero.\n\n"
                "Please adjust the value and try again.");
            return;
        }
    }

    // All validations passed
    accept();
}

std::vector<std::pair<std::string, double>> StrategyParameterDialog::getParameters() const
{
    std::vector<std::pair<std::string, double>> params;

    // Collect integer parameters
    for (auto it = m_intParameters.begin(); it != m_intParameters.end(); ++it) {
        params.push_back({it.key().toStdString(), static_cast<double>(it.value()->value())});
    }

    // Collect double parameters
    for (auto it = m_doubleParameters.begin(); it != m_doubleParameters.end(); ++it) {
        params.push_back({it.key().toStdString(), it.value()->value()});
    }

    return params;
}

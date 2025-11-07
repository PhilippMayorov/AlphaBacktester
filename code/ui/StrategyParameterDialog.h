#pragma once

#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QLabel>
#include <QString>
#include <QMap>
#include <vector>
#include <utility>

/**
 * @brief Dynamic parameter input dialog for trading strategies
 * 
 * Displays strategy-specific parameters with default values,
 * validation, and clear labeling. Follows Qt design guidelines
 * for consistent UI appearance.
 */
class StrategyParameterDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Construct parameter dialog for a specific strategy
     * @param strategyName Name of the strategy
     * @param parent Parent widget
     */
    explicit StrategyParameterDialog(const QString& strategyName, QWidget *parent = nullptr);
    ~StrategyParameterDialog();

    /**
     * @brief Get the parameters entered by the user
     * @return Vector of parameter name-value pairs
     */
    std::vector<std::pair<std::string, double>> getParameters() const;

private:
    QString m_strategyName;
    QFormLayout *m_formLayout;
    QDialogButtonBox *m_buttonBox;
    
    // Store parameter widgets (keyed by parameter name)
    QMap<QString, QSpinBox*> m_intParameters;
    QMap<QString, QDoubleSpinBox*> m_doubleParameters;

    /**
     * @brief Setup dialog UI based on strategy type
     */
    void setupUI();

    /**
     * @brief Configure Moving Average strategy parameters
     */
    void setupMovingAverageParameters();

    /**
     * @brief Configure Mean Reversion strategy parameters
     */
    void setupMeanReversionParameters();

    /**
     * @brief Configure Momentum strategy parameters
     */
    void setupMomentumParameters();

    /**
     * @brief Configure Buy and Hold strategy (no parameters)
     */
    void setupBuyAndHoldParameters();

    /**
     * @brief Add an integer parameter field
     * @param name Parameter name
     * @param label Display label
     * @param defaultValue Default value
     * @param min Minimum value
     * @param max Maximum value
     * @param suffix Optional suffix (e.g., "days")
     */
    void addIntParameter(const QString& name, const QString& label, 
                        int defaultValue, int min, int max, const QString& suffix = "");

    /**
     * @brief Add a double parameter field
     * @param name Parameter name
     * @param label Display label
     * @param defaultValue Default value
     * @param min Minimum value
     * @param max Maximum value
     * @param decimals Number of decimal places
     */
    void addDoubleParameter(const QString& name, const QString& label,
                           double defaultValue, double min, double max, int decimals = 2);

private slots:
    /**
     * @brief Validate parameters before accepting
     */
    void validateAndAccept();
};

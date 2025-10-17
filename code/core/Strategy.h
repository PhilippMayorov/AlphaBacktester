#pragma once

#include <string>
#include <vector>

namespace core {

struct PriceBar;

/**
 * @brief Trading signal types
 */
enum class Signal {
    NONE,   // No action
    BUY,    // Enter long position
    SELL    // Exit position or enter short
};

/**
 * @brief Abstract base class for all trading strategies
 * 
 * Defines the interface that all concrete strategies must implement.
 * Strategies generate trading signals based on market data.
 */
class Strategy {
public:
    virtual ~Strategy() = default;

    /**
     * @brief Generate a trading signal based on current market data
     * @param bars Historical price bars (bars[0] is most recent)
     * @param currentIndex Current position in the backtest
     * @return Trading signal (BUY, SELL, or NONE)
     */
    virtual Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const = 0;

    /**
     * @brief Get the strategy name
     */
    virtual std::string getName() const = 0;

    /**
     * @brief Configure strategy parameters
     * @param params Key-value pairs of parameter names and values
     */
    virtual void setParameters(const std::vector<std::pair<std::string, double>>& params) = 0;
};

/**
 * @brief Simple Moving Average Crossover Strategy
 * 
 * Generates BUY when short MA crosses above long MA,
 * SELL when short MA crosses below long MA.
 */
class SMAStrategy : public Strategy {
public:
    SMAStrategy(int shortPeriod = 10, int longPeriod = 50);
    ~SMAStrategy() override = default;

    Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const override;
    std::string getName() const override;
    void setParameters(const std::vector<std::pair<std::string, double>>& params) override;

private:
    int m_shortPeriod;
    int m_longPeriod;

    double calculateSMA(const std::vector<PriceBar>& bars, size_t endIndex, int period) const;
};

/**
 * @brief Buy and Hold Strategy
 * 
 * Simply buys at the beginning and holds until the end.
 */
class BuyAndHoldStrategy : public Strategy {
public:
    BuyAndHoldStrategy();
    ~BuyAndHoldStrategy() override = default;

    Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const override;
    std::string getName() const override;
    void setParameters(const std::vector<std::pair<std::string, double>>& params) override;

private:
    mutable bool m_hasBought;
};

} // namespace core

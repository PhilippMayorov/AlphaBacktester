#pragma once

#include <string>
#include <vector>

namespace core {

struct PriceBar;

/**
 * @brief Trading signal types
 */
enum class Signal {
    HOLD,   // No action / Hold current position
    BUY,    // Enter long position
    SELL    // Exit position or enter short
};

/**
 * @brief Abstract base class for all trading strategies (Strategy Pattern)
 * 
 * Defines the interface that all concrete strategies must implement.
 * This follows the Open-Closed Principle: new strategies can be added
 * without modifying the BacktestEngine.
 */
class TradingStrategy {
public:
    virtual ~TradingStrategy() = default;

    /**
     * @brief Generate a trading signal based on current market data
     * @param bars Historical price bars (bars[0] is most recent)
     * @param currentIndex Current position in the backtest
     * @return Trading signal (BUY, SELL, or HOLD)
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
 * @brief Moving Average Crossover Strategy
 * 
 * Generates BUY when short-term MA crosses above long-term MA (uptrend),
 * SELL when short-term MA crosses below long-term MA (downtrend),
 * otherwise HOLD.
 * 
 * User-configurable parameters:
 * - shortWindow: Short-term moving average period (default: 10)
 * - longWindow: Long-term moving average period (default: 50)
 */
class MovingAverageStrategy : public TradingStrategy {
public:
    MovingAverageStrategy(int shortWindow = 10, int longWindow = 50);
    ~MovingAverageStrategy() override = default;

    Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const override;
    std::string getName() const override;
    void setParameters(const std::vector<std::pair<std::string, double>>& params) override;

private:
    int m_shortWindow;  // Short-term moving average period
    int m_longWindow;   // Long-term moving average period

    /**
     * @brief Calculate Simple Moving Average
     * @param bars Historical price data
     * @param endIndex End index for calculation
     * @param period Number of bars to average
     * @return SMA value
     */
    double calculateSMA(const std::vector<PriceBar>& bars, size_t endIndex, int period) const;
};

/**
 * @brief Mean Reversion Strategy (Placeholder for future implementation)
 * 
 * Generates signals based on mean reversion principle:
 * - BUY when price is significantly below its mean
 * - SELL when price is significantly above its mean
 * 
 * TODO: Implement in Phase 2
 */
class MeanReversionStrategy : public TradingStrategy {
public:
    MeanReversionStrategy();
    ~MeanReversionStrategy() override = default;

    Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const override;
    std::string getName() const override;
    void setParameters(const std::vector<std::pair<std::string, double>>& params) override;

private:
    int m_lookbackPeriod;
    double m_deviationThreshold;
};

/**
 * @brief Momentum Strategy (Placeholder for future implementation)
 * 
 * Generates signals based on price momentum:
 * - BUY when momentum is positive and increasing
 * - SELL when momentum is negative or decreasing
 * 
 * TODO: Implement in Phase 2
 */
class MomentumStrategy : public TradingStrategy {
public:
    MomentumStrategy();
    ~MomentumStrategy() override = default;

    Signal generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const override;
    std::string getName() const override;
    void setParameters(const std::vector<std::pair<std::string, double>>& params) override;

private:
    int m_momentumPeriod;
    double m_threshold;
};

/**
 * @brief Buy and Hold Strategy (Baseline for comparison)
 * 
 * Simply buys at the beginning and holds until the end.
 * Useful as a benchmark to compare other strategies against.
 */
class BuyAndHoldStrategy : public TradingStrategy {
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

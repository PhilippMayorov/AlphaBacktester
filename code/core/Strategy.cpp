#include "Strategy.h"
#include "HistoricalData.h"
#include <numeric>
#include <cmath>

namespace core {

// ===== MovingAverageStrategy =====

MovingAverageStrategy::MovingAverageStrategy(int shortWindow, int longWindow)
    : m_shortWindow(shortWindow)
    , m_longWindow(longWindow)
{
    // Validate parameters
    if (m_shortWindow <= 0) m_shortWindow = 10;
    if (m_longWindow <= 0) m_longWindow = 50;
    if (m_shortWindow >= m_longWindow) {
        // Short window must be shorter than long window
        m_shortWindow = m_longWindow / 2;
    }
}

Signal MovingAverageStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // Need enough data for long MA
    if (currentIndex < static_cast<size_t>(m_longWindow)) {
        return Signal::HOLD;
    }

    // Compute short-term and long-term moving averages
    double shortMA = calculateSMA(bars, currentIndex, m_shortWindow);
    double longMA = calculateSMA(bars, currentIndex, m_longWindow);

    // Calculate previous MAs for crossover detection
    double prevShortMA = calculateSMA(bars, currentIndex - 1, m_shortWindow);
    double prevLongMA = calculateSMA(bars, currentIndex - 1, m_longWindow);

    // Bullish crossover: short MA crosses above long MA (UPTREND)
    if (prevShortMA <= prevLongMA && shortMA > longMA) {
        return Signal::BUY;
    }

    // Bearish crossover: short MA crosses below long MA (DOWNTREND)
    if (prevShortMA >= prevLongMA && shortMA < longMA) {
        return Signal::SELL;
    }

    // Otherwise, hold current position
    return Signal::HOLD;
}

std::string MovingAverageStrategy::getName() const
{
    // Return the strategy name with its MA parameters
    return "Moving Average (" + std::to_string(m_shortWindow) + "/" + std::to_string(m_longWindow) + ")";
}

void MovingAverageStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // Update MA periods using the provided parameter list
    for (const auto& [key, value] : params) {
        if (key == "shortWindow" || key == "short") {
            m_shortWindow = static_cast<int>(value);
        } else if (key == "longWindow" || key == "long") {
            m_longWindow = static_cast<int>(value);
        }
    }
}

double MovingAverageStrategy::calculateSMA(const std::vector<PriceBar>& bars, size_t endIndex, int period) const
{
    // Ensure enough data points are available
    if (endIndex < static_cast<size_t>(period - 1)) {
        return 0.0;
    }

     // Sum up the last 'period' closing prices
    double sum = 0.0;
    for (int i = 0; i < period; ++i) {
        sum += bars[endIndex - i].close;
    }
     // Return average as the simple moving average
    return sum / period;
}

// ===== MeanReversionStrategy (Placeholder) =====

MeanReversionStrategy::MeanReversionStrategy()
    : m_lookbackPeriod(20)
    , m_deviationThreshold(2.0)
{
    // TODO: Initialize mean reversion parameters
}

Signal MeanReversionStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // TODO: Implement mean reversion logic in Phase 2
    // For now, return HOLD
    (void)bars;
    (void)currentIndex;
    return Signal::HOLD;
}

std::string MeanReversionStrategy::getName() const
{
    return "Mean Reversion (Not Implemented)";
}

void MeanReversionStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // TODO: Implement parameter setting in Phase 2
    (void)params;
}

// ===== MomentumStrategy (Placeholder) =====

MomentumStrategy::MomentumStrategy()
    : m_momentumPeriod(14)
    , m_threshold(0.0)
{
    // TODO: Initialize momentum parameters
}

Signal MomentumStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // TODO: Implement momentum logic in Phase 2
    // For now, return HOLD
    (void)bars;
    (void)currentIndex;
    return Signal::HOLD;
}

std::string MomentumStrategy::getName() const
{
    return "Momentum (Not Implemented)";
}

void MomentumStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // TODO: Implement parameter setting in Phase 2
    (void)params;
}

// ===== BuyAndHoldStrategy =====

BuyAndHoldStrategy::BuyAndHoldStrategy()
    : m_hasBought(false)
{
    // Initialize buy-and-hold state
}

Signal BuyAndHoldStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // Buy on the first bar, then hold
    if (currentIndex == 0) {
        m_hasBought = true;
        return Signal::BUY;
    }
    // After initial buy, no further actions
    return Signal::HOLD;
}

std::string BuyAndHoldStrategy::getName() const
{
    // Simple, long-term investing strategy name
    return "Buy and Hold";
}

void BuyAndHoldStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // No parameters for buy and hold
    (void)params;
}

} // namespace core

#include "Strategy.h"
#include "HistoricalData.h"
#include <numeric>

namespace core {

// ===== SMAStrategy =====

SMAStrategy::SMAStrategy(int shortPeriod, int longPeriod)
    : m_shortPeriod(shortPeriod)
    , m_longPeriod(longPeriod)
{
    // Initialize SMA periods
}

Signal SMAStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // Need enough data for long MA
    if (currentIndex < static_cast<size_t>(m_longPeriod)) {
        return Signal::NONE;
    }

    // Compute short-term and long-term moving averages
    double shortMA = calculateSMA(bars, currentIndex, m_shortPeriod);
    double longMA = calculateSMA(bars, currentIndex, m_longPeriod);

    // Calculate previous MAs for crossover detection
    double prevShortMA = calculateSMA(bars, currentIndex - 1, m_shortPeriod);
    double prevLongMA = calculateSMA(bars, currentIndex - 1, m_longPeriod);

    // Bullish crossover: short MA crosses above long MA
    if (prevShortMA <= prevLongMA && shortMA > longMA) {
        return Signal::BUY;
    }

    // Bearish crossover: short MA crosses below long MA
    if (prevShortMA >= prevLongMA && shortMA < longMA) {
        return Signal::SELL;
    }

    // Otherwise, no signal
    return Signal::NONE;
}

std::string SMAStrategy::getName() const
{
    // Return the strategy name with its SMA parameters
    return "SMA Crossover (" + std::to_string(m_shortPeriod) + "/" + std::to_string(m_longPeriod) + ")";
}

void SMAStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // Update SMA periods using the provided parameter list
    for (const auto& [key, value] : params) {
        if (key == "shortPeriod") {
            m_shortPeriod = static_cast<int>(value);
        } else if (key == "longPeriod") {
            m_longPeriod = static_cast<int>(value);
        }
    }
}

double SMAStrategy::calculateSMA(const std::vector<PriceBar>& bars, size_t endIndex, int period) const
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
    return Signal::NONE;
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

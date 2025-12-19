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

// ===== MeanReversionStrategy =====

MeanReversionStrategy::MeanReversionStrategy()
    : m_lookbackPeriod(20)
    , m_deviationThreshold(2.0)
{
}

Signal MeanReversionStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // Need enough data for lookback period
    if (currentIndex < static_cast<size_t>(m_lookbackPeriod)) {
        return Signal::HOLD;
    }

    // Calculate mean and standard deviation over lookback period
    double sum = 0.0;
    for (int i = 0; i < m_lookbackPeriod; ++i) {
        sum += bars[currentIndex - i].close;
    }
    double mean = sum / m_lookbackPeriod;

    // Calculate standard deviation
    double variance = 0.0;
    for (int i = 0; i < m_lookbackPeriod; ++i) {
        double diff = bars[currentIndex - i].close - mean;
        variance += diff * diff;
    }
    double stdDev = std::sqrt(variance / m_lookbackPeriod);

    // Current price
    double currentPrice = bars[currentIndex].close;

    // Calculate z-score (number of standard deviations from mean)
    double zScore = (currentPrice - mean) / stdDev;

    // Mean reversion logic:
    // If price is significantly below mean (oversold), BUY
    if (zScore < -m_deviationThreshold) {
        return Signal::BUY;
    }

    // If price is significantly above mean (overbought), SELL
    if (zScore > m_deviationThreshold) {
        return Signal::SELL;
    }

    // Otherwise, hold
    return Signal::HOLD;
}

std::string MeanReversionStrategy::getName() const
{
    return "Mean Reversion (" + std::to_string(m_lookbackPeriod) + "/" + 
           std::to_string(m_deviationThreshold) + " SD)";
}

void MeanReversionStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    for (const auto& [key, value] : params) {
        if (key == "lookbackPeriod" || key == "lookback") {
            m_lookbackPeriod = static_cast<int>(value);
            if (m_lookbackPeriod < 5) m_lookbackPeriod = 5;
        } else if (key == "deviationThreshold" || key == "threshold") {
            m_deviationThreshold = value;
            if (m_deviationThreshold < 0.5) m_deviationThreshold = 0.5;
        }
    }
}

// ===== MomentumStrategy =====

MomentumStrategy::MomentumStrategy()
    : m_momentumPeriod(14)
    , m_threshold(0.0)
{
}

Signal MomentumStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    // Need enough data for momentum calculation
    if (currentIndex < static_cast<size_t>(m_momentumPeriod)) {
        return Signal::HOLD;
    }

    // Calculate momentum as Rate of Change (ROC)
    // ROC = ((Current Price - Price N periods ago) / Price N periods ago) * 100
    double currentPrice = bars[currentIndex].close;
    double pastPrice = bars[currentIndex - m_momentumPeriod].close;
    
    double momentum = ((currentPrice - pastPrice) / pastPrice) * 100.0;

    // Also check recent momentum trend (comparing current vs previous momentum)
    if (currentIndex >= static_cast<size_t>(m_momentumPeriod + 1)) {
        double prevPrice = bars[currentIndex - 1].close;
        double prevPastPrice = bars[currentIndex - m_momentumPeriod - 1].close;
        double prevMomentum = ((prevPrice - prevPastPrice) / prevPastPrice) * 100.0;

        // BUY when momentum is positive and above threshold, and increasing
        if (momentum > m_threshold && momentum > prevMomentum) {
            return Signal::BUY;
        }

        // SELL when momentum is negative or below threshold, and decreasing
        if (momentum < m_threshold || momentum < prevMomentum) {
            return Signal::SELL;
        }
    } else {
        // Simpler logic without trend comparison
        if (momentum > m_threshold) {
            return Signal::BUY;
        } else if (momentum < m_threshold) {
            return Signal::SELL;
        }
    }

    return Signal::HOLD;
}

std::string MomentumStrategy::getName() const
{
    return "Momentum (" + std::to_string(m_momentumPeriod) + " period)";
}

void MomentumStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    for (const auto& [key, value] : params) {
        if (key == "momentumPeriod" || key == "period") {
            m_momentumPeriod = static_cast<int>(value);
            if (m_momentumPeriod < 5) m_momentumPeriod = 5;
        } else if (key == "threshold") {
            m_threshold = value;
        }
    }
}

// ===== BuyAndHoldStrategy =====

BuyAndHoldStrategy::BuyAndHoldStrategy()
    : m_hasBought(false)
{
}

Signal BuyAndHoldStrategy::generateSignal(const std::vector<PriceBar>& bars, size_t currentIndex) const
{
    (void)bars;  // Unused parameter
    
    // Buy on the first bar only
    if (!m_hasBought && currentIndex == 0) {
        m_hasBought = true;
        return Signal::BUY;
    }
    
    // After initial buy, always hold
    return Signal::HOLD;
}

std::string BuyAndHoldStrategy::getName() const
{
    return "Buy and Hold";
}

void BuyAndHoldStrategy::setParameters(const std::vector<std::pair<std::string, double>>& params)
{
    // No parameters for buy and hold
    (void)params;
}

} // namespace core

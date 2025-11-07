#pragma once

#include <memory>
#include <string>
#include <vector>

namespace core {

class TradingStrategy;

/**
 * @brief Factory class for creating trading strategies (Factory Method Pattern)
 * 
 * Implements the Factory Method pattern to dynamically instantiate
 * concrete strategy implementations by name. This supports the
 * Open-Closed Principle by allowing new strategies to be added
 * without modifying the BacktestEngine.
 */
class StrategyFactory {
public:
    /**
     * @brief Create a strategy instance by name
     * @param strategyName Name of the strategy ("MovingAverage", "MeanReversion", etc.)
     * @return Unique pointer to the created strategy, or nullptr if unknown
     */
    static std::unique_ptr<TradingStrategy> createStrategy(const std::string& strategyName);

    /**
     * @brief Get list of all available strategy names
     */
    static std::vector<std::string> getAvailableStrategies();

private:
    StrategyFactory() = delete; // Static-only class
};

} // namespace core

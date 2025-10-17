#pragma once

#include <memory>
#include <string>
#include <vector>

namespace core {

class Strategy;

/**
 * @brief Factory class for creating trading strategies
 * 
 * Implements the Factory Method pattern to dynamically instantiate
 * concrete strategy implementations by name.
 */
class StrategyFactory {
public:
    /**
     * @brief Create a strategy instance by name
     * @param strategyName Name of the strategy ("SMA", "BuyAndHold", etc.)
     * @return Unique pointer to the created strategy, or nullptr if unknown
     */
    static std::unique_ptr<Strategy> createStrategy(const std::string& strategyName);

    /**
     * @brief Get list of all available strategy names
     */
    static std::vector<std::string> getAvailableStrategies();

private:
    StrategyFactory() = delete; // Static-only class
};

} // namespace core

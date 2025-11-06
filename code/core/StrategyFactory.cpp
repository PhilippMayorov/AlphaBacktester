#include "StrategyFactory.h"
#include "Strategy.h"

namespace core {

std::unique_ptr<Strategy> StrategyFactory::createStrategy(const std::string& strategyName)
{
     // Match strategy name and create corresponding instance
    if (strategyName == "SMA" || strategyName == "SMA Crossover") {
        return std::make_unique<SMAStrategy>();
    }
    else if (strategyName == "BuyAndHold" || strategyName == "Buy and Hold") {
        return std::make_unique<BuyAndHoldStrategy>();
    }

    // Unknown strategy
    return nullptr;
}

std::vector<std::string> StrategyFactory::getAvailableStrategies()
{
    // Provide a list of all strategy names supported by the factory
    return {
        "SMA Crossover",
        "Buy and Hold"
    };
}

} // namespace core

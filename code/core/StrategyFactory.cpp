#include "StrategyFactory.h"
#include "Strategy.h"

namespace core {

std::unique_ptr<TradingStrategy> StrategyFactory::createStrategy(const std::string& strategyName)
{
     // Match strategy name and create corresponding instance
    if (strategyName == "MovingAverage" || strategyName == "Moving Average" || 
        strategyName == "SMA" || strategyName == "MA") {
        return std::make_unique<MovingAverageStrategy>();
    }
    else if (strategyName == "MeanReversion" || strategyName == "Mean Reversion") {
        return std::make_unique<MeanReversionStrategy>();
    }
    else if (strategyName == "Momentum") {
        return std::make_unique<MomentumStrategy>();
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
        "Moving Average",
        "Mean Reversion",
        "Momentum",
        "Buy and Hold"
    };
}

} // namespace core

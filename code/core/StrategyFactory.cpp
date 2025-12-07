#include "StrategyFactory.h"
#include "Strategy.h"

namespace core {

// ======================== Concrete Factory Implementations ========================

std::unique_ptr<TradingStrategy> MovingAverageFactory::createStrategy() const
{
    return std::make_unique<MovingAverageStrategy>();
}

std::string MovingAverageFactory::getStrategyName() const
{
    return "Moving Average";
}

std::unique_ptr<TradingStrategy> MeanReversionFactory::createStrategy() const
{
    return std::make_unique<MeanReversionStrategy>();
}

std::string MeanReversionFactory::getStrategyName() const
{
    return "Mean Reversion";
}

std::unique_ptr<TradingStrategy> MomentumFactory::createStrategy() const
{
    return std::make_unique<MomentumStrategy>();
}

std::string MomentumFactory::getStrategyName() const
{
    return "Momentum";
}

std::unique_ptr<TradingStrategy> BuyAndHoldFactory::createStrategy() const
{
    return std::make_unique<BuyAndHoldStrategy>();
}

std::string BuyAndHoldFactory::getStrategyName() const
{
    return "Buy and Hold";
}

// ======================== Strategy Factory Registry ========================

StrategyFactoryRegistry& StrategyFactoryRegistry::getInstance()
{
    static StrategyFactoryRegistry instance;
    return instance;
}

StrategyFactoryRegistry::StrategyFactoryRegistry()
{
    initializeFactories();
}

void StrategyFactoryRegistry::initializeFactories()
{
    // Register the primary strategy names
    registerFactory("Moving Average", std::make_unique<MovingAverageFactory>());
    registerFactory("Mean Reversion", std::make_unique<MeanReversionFactory>());
    registerFactory("Momentum", std::make_unique<MomentumFactory>());
    registerFactory("Buy and Hold", std::make_unique<BuyAndHoldFactory>());
}

void StrategyFactoryRegistry::registerFactory(const std::string& strategyName,
                                               std::unique_ptr<IStrategyFactory> factory)
{
    m_factories[strategyName] = std::move(factory);
}

std::unique_ptr<TradingStrategy> StrategyFactoryRegistry::createStrategy(
    const std::string& strategyName) const
{
    auto it = m_factories.find(strategyName);
    if (it != m_factories.end()) {
        return it->second->createStrategy();
    }
    return nullptr;
}

std::vector<std::string> StrategyFactoryRegistry::getAvailableStrategies() const
{
    // Return only the primary strategy names (not aliases)
    return {
        "Moving Average",
        "Mean Reversion",
        "Momentum",
        "Buy and Hold"
    };
}

// ======================== Backward-Compatible Static Facade ========================

std::unique_ptr<TradingStrategy> StrategyFactory::createStrategy(const std::string& strategyName)
{
    return StrategyFactoryRegistry::getInstance().createStrategy(strategyName);
}

std::vector<std::string> StrategyFactory::getAvailableStrategies()
{
    return StrategyFactoryRegistry::getInstance().getAvailableStrategies();
}

} // namespace core

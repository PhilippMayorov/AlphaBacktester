#pragma once

#include <memory>
#include <string>
#include <vector>
#include <map>

namespace core {

class TradingStrategy;

/**
 * @brief Abstract factory interface for creating trading strategies
 * 
 * This interface defines the Factory Method pattern. Each concrete
 * factory subclass knows how to create a specific strategy type.
 */
class IStrategyFactory {
public:
    virtual ~IStrategyFactory() = default;

    /**
     * @brief Create a strategy instance (Factory Method)
     * @return Unique pointer to the created strategy
     */
    virtual std::unique_ptr<TradingStrategy> createStrategy() const = 0;

    /**
     * @brief Get the strategy name this factory produces
     */
    virtual std::string getStrategyName() const = 0;
};

/**
 * @brief Factory for creating Moving Average strategies
 */
class MovingAverageFactory : public IStrategyFactory {
public:
    std::unique_ptr<TradingStrategy> createStrategy() const override;
    std::string getStrategyName() const override;
};

/**
 * @brief Factory for creating Mean Reversion strategies
 */
class MeanReversionFactory : public IStrategyFactory {
public:
    std::unique_ptr<TradingStrategy> createStrategy() const override;
    std::string getStrategyName() const override;
};

/**
 * @brief Factory for creating Momentum strategies
 */
class MomentumFactory : public IStrategyFactory {
public:
    std::unique_ptr<TradingStrategy> createStrategy() const override;
    std::string getStrategyName() const override;
};

/**
 * @brief Factory for creating Buy and Hold strategies
 */
class BuyAndHoldFactory : public IStrategyFactory {
public:
    std::unique_ptr<TradingStrategy> createStrategy() const override;
    std::string getStrategyName() const override;
};

/**
 * @brief Strategy factory registry (Singleton pattern)
 * 
 * Manages registration of strategy factories and provides a unified
 * interface for strategy creation. This supports the Open-Closed
 * Principle by allowing new strategies to be registered without
 * modifying existing code.
 */
class StrategyFactoryRegistry {
public:
    /**
     * @brief Get the singleton instance
     */
    static StrategyFactoryRegistry& getInstance();

    /**
     * @brief Register a factory for a strategy type
     * @param strategyName Name of the strategy
     * @param factory Unique pointer to the factory
     */
    void registerFactory(const std::string& strategyName, 
                        std::unique_ptr<IStrategyFactory> factory);

    /**
     * @brief Create a strategy by name
     * @param strategyName Name of the strategy
     * @return Unique pointer to the created strategy, or nullptr if not found
     */
    std::unique_ptr<TradingStrategy> createStrategy(const std::string& strategyName) const;

    /**
     * @brief Get list of all registered strategy names
     */
    std::vector<std::string> getAvailableStrategies() const;

private:
    StrategyFactoryRegistry();
    ~StrategyFactoryRegistry() = default;
    StrategyFactoryRegistry(const StrategyFactoryRegistry&) = delete;
    StrategyFactoryRegistry& operator=(const StrategyFactoryRegistry&) = delete;

    void initializeFactories();

    std::map<std::string, std::unique_ptr<IStrategyFactory>> m_factories;
};

/**
 * @brief Backward-compatible static facade for StrategyFactoryRegistry
 * 
 * Provides the same interface as the original StrategyFactory class
 * to minimize changes in existing code.
 */
class StrategyFactory {
public:
    /**
     * @brief Create a strategy instance by name
     * @param strategyName Name of the strategy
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

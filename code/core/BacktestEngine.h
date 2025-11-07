#pragma once

#include <memory>
#include <vector>
#include <string>

namespace core {

class HistoricalData;
class TradingStrategy;
class Portfolio;
class ExecutionSimulator;

/**
 * @brief Core orchestrator that runs the backtest simulation loop
 * 
 * Coordinates strategy signals, execution simulation, portfolio updates,
 * and progress reporting throughout the backtest period.
 */
class BacktestEngine {
public:
    BacktestEngine();
    ~BacktestEngine();

    /**
     * @brief Initialize the backtest with data and strategy
     * @param dataPath Path to historical CSV data
     * @param strategyName Name of the strategy to use
     * @param initialCash Starting portfolio cash
     */


    void initialize(const std::string& dataPath, 
                   const std::string& strategyName,
                   double initialCash = 10000.0);

    /**
     * @brief Execute the backtest simulation
     * @return True if backtest completed successfully
     */
    bool run();

    /**
     * @brief Get current backtest progress (0.0 to 1.0)
     */
    double getProgress() const;

    /**
     * @brief Check if backtest is currently running
     */
    bool isRunning() const;

    /**
     * @brief Stop the backtest prematurely
     */
    void stop();

private:
    std::unique_ptr<HistoricalData> m_historicalData;
    std::unique_ptr<TradingStrategy> m_strategy;
    std::unique_ptr<Portfolio> m_portfolio;
    std::unique_ptr<ExecutionSimulator> m_executionSimulator;
                       
    bool m_isRunning;
    double m_progress;
};

} // namespace core

#pragma once

#include <memory>
#include <vector>
#include <string>
#include <ctime>

namespace core {

class HistoricalData;
class TradingStrategy;
class Portfolio;
class ExecutionSimulator;

/**
 * @brief Represents a single executed trade
 */
struct Trade {
    std::time_t timestamp;
    std::string action;  // "BUY" or "SELL"
    int quantity;
    double price;
    double cash;
    double equity;
    double pnl;

    Trade() : timestamp(0), quantity(0), price(0.0), cash(0.0), equity(0.0), pnl(0.0) {}
};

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
     * @brief Initialize the backtest with data and pre-configured strategy
     * @param dataPath Path to historical CSV data
     * @param strategy Pre-configured strategy instance (ownership transferred)
     * @param initialCash Starting portfolio cash
     */
    void initialize(const std::string& dataPath,
                   std::unique_ptr<TradingStrategy> strategy,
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

    /**
     * @brief Get all executed trades
     */
    const std::vector<Trade>& getTrades() const;

    /**
     * @brief Get starting equity
     */
    double getStartingEquity() const;

    /**
     * @brief Get ending equity
     */
    double getEndingEquity() const;

    /**
     * @brief Get total return percentage
     */
    double getTotalReturn() const;

    /**
     * @brief Get equity curve data with timestamps (in milliseconds)
     */
    std::vector<std::pair<long long, double>> getEquityCurveData() const;

private:
    std::unique_ptr<HistoricalData> m_historicalData;
    std::unique_ptr<TradingStrategy> m_strategy;
    std::unique_ptr<Portfolio> m_portfolio;
    std::unique_ptr<ExecutionSimulator> m_executionSimulator;
                       
    bool m_isRunning;
    double m_progress;
    std::vector<Trade> m_trades;
    double m_startingEquity;
    double m_endingEquity;
};

} // namespace core

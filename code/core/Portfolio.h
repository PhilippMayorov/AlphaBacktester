#pragma once

#include <vector>
#include <string>

namespace core {

/**
 * @brief Represents a single position in the portfolio
 */
struct Position {
    std::string symbol;
    int shares;
    double entryPrice;
    double currentPrice;

    Position() : shares(0), entryPrice(0.0), currentPrice(0.0) {}
};

/**
 * @brief Manages portfolio state: cash, positions, and equity
 * 
 * Tracks all trades, calculates profit/loss, and maintains
 * an equity curve throughout the backtest.
 */
class Portfolio {
public:
    explicit Portfolio(double initialCash = 10000.0);
    ~Portfolio();

    /**
     * @brief Execute a buy order
     * @param symbol Asset symbol
     * @param shares Number of shares to buy
     * @param price Execution price per share
     * @return True if order executed successfully
     */
    bool buy(const std::string& symbol, int shares, double price);

    /**
     * @brief Execute a sell order
     * @param symbol Asset symbol
     * @param shares Number of shares to sell
     * @param price Execution price per share
     * @return True if order executed successfully
     */
    bool sell(const std::string& symbol, int shares, double price);

    /**
     * @brief Update current market prices for all positions
     */
    void updatePrices(const std::string& symbol, double currentPrice);

    /**
     * @brief Get current cash balance
     */
    double getCash() const;

    /**
     * @brief Get current equity (cash + position values)
     */
    double getEquity() const;

    /**
     * @brief Get all current positions
     */
    const std::vector<Position>& getPositions() const;

    /**
     * @brief Get equity curve history
     */
    const std::vector<double>& getEquityCurve() const;

    /**
     * @brief Get equity curve with timestamps
     */
    const std::vector<std::pair<std::time_t, double>>& getEquityCurveWithTime() const;

    /**
     * @brief Record current equity in the curve
     */
    void recordEquity();

    /**
     * @brief Record current equity with timestamp
     */
    void recordEquity(std::time_t timestamp);

    /**
     * @brief Get total profit/loss
     */
    double getTotalPnL() const;

private:
    double m_cash;
    double m_initialCash;
    std::vector<Position> m_positions;
    std::vector<double> m_equityCurve;
    std::vector<std::pair<std::time_t, double>> m_equityCurveWithTime;

    Position* findPosition(const std::string& symbol);
};

} // namespace core

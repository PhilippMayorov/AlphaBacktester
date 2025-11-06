#pragma once

namespace core {

/**
 * @brief Simulates realistic trade execution with slippage and costs
 * 
 * Applies transaction costs and market impact to make backtesting
 * more realistic and avoid overfitting to historical data.
 */
class ExecutionSimulator {
public:
    ExecutionSimulator(double slippagePercent = 0.0, double commissionPerTrade = 0.0);
    ~ExecutionSimulator();

    /**
     * @brief Calculate actual execution price after slippage
     * @param idealPrice The theoretical execution price
     * @param isBuy True for buy orders, false for sell orders
     * @return Actual execution price
     */
    double applySlippage(double idealPrice, bool isBuy) const;

    /**
     * @brief Calculate total transaction cost
     * @param shares Number of shares traded
     * @param price Price per share
     * @return Total commission/fees
     */
    double calculateCommission(int shares, double price) const;

    /**
     * @brief Set slippage percentage (e.g., 0.1 = 0.1%)
     */
    void setSlippage(double slippagePercent);

    /**
     * @brief Set fixed commission per trade
     */
    void setCommission(double commissionPerTrade);

    /**
     * @brief Get current slippage setting
     */
    double getSlippage() const;

    /**
     * @brief Get current commission setting
     */
    double getCommission() const;

private:
    double m_slippagePercent;
    double m_commissionPerTrade;
};

} // namespace core

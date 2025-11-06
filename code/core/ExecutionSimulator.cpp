#include "ExecutionSimulator.h"

namespace core {

ExecutionSimulator::ExecutionSimulator(double slippagePercent, double commissionPerTrade)
    : m_slippagePercent(slippagePercent)
    , m_commissionPerTrade(commissionPerTrade)
{
    // Constructor initializes slippage and commission values
}

ExecutionSimulator::~ExecutionSimulator() = default;

double ExecutionSimulator::applySlippage(double idealPrice, bool isBuy) const
{
    // Convert slippage percentage to multiplier
    double slippageFactor = 1.0 + (m_slippagePercent / 100.0);

    if (isBuy) {
        // When buying, assume execution happens at a slightly higher price
        return idealPrice * slippageFactor;
    } else {
        // When selling, assume execution happens at a slightly lower price
        return idealPrice / slippageFactor;
    }
}

double ExecutionSimulator::calculateCommission(int shares, double price) const
{
    // Simple fixed commission per trade
    // Could be extended to percentage-based or tiered commissions
    (void)shares;
    (void)price;
    return m_commissionPerTrade;
}

void ExecutionSimulator::setSlippage(double slippagePercent)
{
    // Update slippage value (in percent)
    m_slippagePercent = slippagePercent;
}

void ExecutionSimulator::setCommission(double commissionPerTrade)
{
    // Update fixed commission cost per trade
    m_commissionPerTrade = commissionPerTrade;
}

double ExecutionSimulator::getSlippage() const
{
    // Return current slippage setting
    return m_slippagePercent;
}

double ExecutionSimulator::getCommission() const
{
    // Return current commission setting
    return m_commissionPerTrade;
}

} // namespace core

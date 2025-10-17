#include "ExecutionSimulator.h"

namespace core {

ExecutionSimulator::ExecutionSimulator(double slippagePercent, double commissionPerTrade)
    : m_slippagePercent(slippagePercent)
    , m_commissionPerTrade(commissionPerTrade)
{
}

ExecutionSimulator::~ExecutionSimulator() = default;

double ExecutionSimulator::applySlippage(double idealPrice, bool isBuy) const
{
    double slippageFactor = 1.0 + (m_slippagePercent / 100.0);

    if (isBuy) {
        // Buy at slightly higher price (unfavorable)
        return idealPrice * slippageFactor;
    } else {
        // Sell at slightly lower price (unfavorable)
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
    m_slippagePercent = slippagePercent;
}

void ExecutionSimulator::setCommission(double commissionPerTrade)
{
    m_commissionPerTrade = commissionPerTrade;
}

double ExecutionSimulator::getSlippage() const
{
    return m_slippagePercent;
}

double ExecutionSimulator::getCommission() const
{
    return m_commissionPerTrade;
}

} // namespace core

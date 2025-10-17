#include "Portfolio.h"
#include <algorithm>

namespace core {

Portfolio::Portfolio(double initialCash)
    : m_cash(initialCash)
    , m_initialCash(initialCash)
{
    m_equityCurve.push_back(initialCash);
}

Portfolio::~Portfolio() = default;

bool Portfolio::buy(const std::string& symbol, int shares, double price)
{
    double cost = shares * price;

    if (cost > m_cash) {
        return false; // Insufficient funds
    }

    m_cash -= cost;

    // Find or create position
    Position* pos = findPosition(symbol);
    if (pos) {
        // Update existing position (weighted average entry price)
        double totalCost = (pos->shares * pos->entryPrice) + cost;
        pos->shares += shares;
        pos->entryPrice = totalCost / pos->shares;
        pos->currentPrice = price;
    } else {
        // Create new position
        Position newPos;
        newPos.symbol = symbol;
        newPos.shares = shares;
        newPos.entryPrice = price;
        newPos.currentPrice = price;
        m_positions.push_back(newPos);
    }

    return true;
}

bool Portfolio::sell(const std::string& symbol, int shares, double price)
{
    Position* pos = findPosition(symbol);

    if (!pos || pos->shares < shares) {
        return false; // Position not found or insufficient shares
    }

    m_cash += shares * price;
    pos->shares -= shares;

    // Remove position if fully closed
    if (pos->shares == 0) {
        m_positions.erase(std::remove_if(m_positions.begin(), m_positions.end(),
                                        [&symbol](const Position& p) { return p.symbol == symbol; }),
                         m_positions.end());
    }

    return true;
}

void Portfolio::updatePrices(const std::string& symbol, double currentPrice)
{
    Position* pos = findPosition(symbol);
    if (pos) {
        pos->currentPrice = currentPrice;
    }
}

double Portfolio::getCash() const
{
    return m_cash;
}

double Portfolio::getEquity() const
{
    double equity = m_cash;

    for (const auto& pos : m_positions) {
        equity += pos.shares * pos.currentPrice;
    }

    return equity;
}

const std::vector<Position>& Portfolio::getPositions() const
{
    return m_positions;
}

const std::vector<double>& Portfolio::getEquityCurve() const
{
    return m_equityCurve;
}

void Portfolio::recordEquity()
{
    m_equityCurve.push_back(getEquity());
}

double Portfolio::getTotalPnL() const
{
    return getEquity() - m_initialCash;
}

Position* Portfolio::findPosition(const std::string& symbol)
{
    auto it = std::find_if(m_positions.begin(), m_positions.end(),
                          [&symbol](const Position& p) { return p.symbol == symbol; });

    return (it != m_positions.end()) ? &(*it) : nullptr;
}

} // namespace core

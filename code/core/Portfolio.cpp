#include "Portfolio.h"
#include <algorithm>

namespace core {

Portfolio::Portfolio(double initialCash)
    : m_cash(initialCash)
    , m_initialCash(initialCash)
{
    // Initialize the equity curve with the starting cash value
    m_equityCurve.push_back(initialCash);
}

Portfolio::~Portfolio() = default;

bool Portfolio::buy(const std::string& symbol, int shares, double price)
{
    // Validate inputs
    if (shares <= 0 || price <= 0.0) {
        return false; // Invalid shares or price
    }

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

     // Add cash from the sale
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
     // Update the current market price of an existing position
    Position* pos = findPosition(symbol);
    if (pos) {
        pos->currentPrice = currentPrice;
    }
}

double Portfolio::getCash() const
{
    // Return available cash balance
    return m_cash;
}

double Portfolio::getEquity() const
{
     // Calculate total equity = cash + value of all open positions
    double equity = m_cash;

    for (const auto& pos : m_positions) {
        equity += pos.shares * pos.currentPrice;
    }

    return equity;
}

const std::vector<Position>& Portfolio::getPositions() const
{
     // Return the list of all current positions
    return m_positions;
}

const std::vector<double>& Portfolio::getEquityCurve() const
{
    // Return recorded equity values over time
    return m_equityCurve;
}

const std::vector<std::pair<std::time_t, double>>& Portfolio::getEquityCurveWithTime() const
{
    // Return recorded equity values with timestamps
    return m_equityCurveWithTime;
}

void Portfolio::recordEquity()
{
    // Save the current equity value to the equity curve
    m_equityCurve.push_back(getEquity());
}

void Portfolio::recordEquity(std::time_t timestamp)
{
    // Save the current equity value with timestamp
    double currentEquity = getEquity();
    m_equityCurve.push_back(currentEquity);
    m_equityCurveWithTime.push_back(std::make_pair(timestamp, currentEquity));
}

double Portfolio::getTotalPnL() const
{
    // Compute profit or loss relative to the initial investment
    return getEquity() - m_initialCash;
}

Position* Portfolio::findPosition(const std::string& symbol)
{
    // Search for an existing position by symbol name
    auto it = std::find_if(m_positions.begin(), m_positions.end(),
                          [&symbol](const Position& p) { return p.symbol == symbol; });

    // Return pointer to position if found, otherwise nullptr                      
    return (it != m_positions.end()) ? &(*it) : nullptr;
}

} // namespace core

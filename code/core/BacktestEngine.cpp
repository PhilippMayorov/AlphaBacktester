#include "BacktestEngine.h"
#include "HistoricalData.h"
#include "Strategy.h"
#include "Portfolio.h"
#include "ExecutionSimulator.h"
#include "StrategyFactory.h"

namespace core {

// Constructor: sets initial engine state
BacktestEngine::BacktestEngine()
    : m_isRunning(false)
    , m_progress(0.0)
    , m_startingEquity(0.0)
    , m_endingEquity(0.0)
{
}

// Destructor: unique_ptr members clean up automatically
BacktestEngine::~BacktestEngine() = default;

/**
 * Initialize the backtest engine
 * Loads historical data, creates the chosen strategy, sets up portfolio and execution simulator.
 */
void BacktestEngine::initialize(const std::string& dataPath, 
                                const std::string& strategyName,
                                double initialCash)
{
    // Load historical market data from CSV
    m_historicalData = std::make_unique<HistoricalData>();
    m_historicalData->loadFromCSV(dataPath);

    // Create strategy instance via factory pattern
    m_strategy = StrategyFactory::createStrategy(strategyName);

    // Initialize portfolio with starting cash
    m_portfolio = std::make_unique<Portfolio>(initialCash);

    // Prepare execution simulator
    m_executionSimulator = std::make_unique<ExecutionSimulator>();

    // Reset progress and trade history
    m_progress = 0.0;
    m_trades.clear();
    m_startingEquity = initialCash;
    m_endingEquity = initialCash;
}

/**
 * Initialize the backtest engine with a pre-configured strategy
 * Use this when you want to pass a strategy with custom parameters already set.
 */
void BacktestEngine::initialize(const std::string& dataPath,
                                std::unique_ptr<TradingStrategy> strategy,
                                double initialCash)
{
    // Load historical market data from CSV
    m_historicalData = std::make_unique<HistoricalData>();
    m_historicalData->loadFromCSV(dataPath);

    // Use the provided strategy (with its configured parameters)
    m_strategy = std::move(strategy);

    // Initialize portfolio with starting cash
    m_portfolio = std::make_unique<Portfolio>(initialCash);

    // Prepare execution simulator
    m_executionSimulator = std::make_unique<ExecutionSimulator>();

    // Reset progress and trade history
    m_progress = 0.0;
    m_trades.clear();
    m_startingEquity = initialCash;
    m_endingEquity = initialCash;
}

/**
 * Run the backtest simulation
 * Iterates through historical data, generates signals, executes trades, and tracks portfolio.
 */
bool BacktestEngine::run()
{
    // Ensure engine is initialized
    if (!m_historicalData || !m_strategy || !m_portfolio) {
        return false;
    }

    if (!m_historicalData->isValid() || m_historicalData->size() == 0) {
        return false;
    }

    m_isRunning = true;
    m_progress = 0.0;
    m_trades.clear();

    const size_t totalBars = m_historicalData->size();
    const std::string symbol = "STOCK";  // Generic symbol for now
    const auto& allBars = m_historicalData->getAllBars();  // Get reference to all bars
    
    // Iterate through each price bar
    for (size_t i = 0; i < totalBars && m_isRunning; ++i) {
        const PriceBar& bar = m_historicalData->getBar(i);
        
        // Update portfolio with current prices
        m_portfolio->updatePrices(symbol, bar.close);
        
        // Generate trading signal from strategy
        Signal signal = m_strategy->generateSignal(allBars, i);
        
        // Execute trades based on signal
        if (signal == Signal::BUY) {
            // Calculate how many shares we can buy with available cash
            double availableCash = m_portfolio->getCash();
            int sharesToBuy = static_cast<int>(availableCash / bar.close);
            
            if (sharesToBuy > 0) {
                bool success = m_portfolio->buy(symbol, sharesToBuy, bar.close);
                
                if (success) {
                    // Record the trade
                    Trade trade;
                    trade.timestamp = bar.timestamp;
                    trade.action = "BUY";
                    trade.quantity = sharesToBuy;
                    trade.price = bar.close;
                    trade.cash = m_portfolio->getCash();
                    trade.equity = m_portfolio->getEquity();
                    trade.pnl = m_portfolio->getTotalPnL();
                    
                    m_trades.push_back(trade);
                }
            }
        }
        else if (signal == Signal::SELL) {
            // Find current position and sell all shares
            const auto& positions = m_portfolio->getPositions();
            
            for (const auto& pos : positions) {
                if (pos.symbol == symbol && pos.shares > 0) {
                    // Capture the quantity BEFORE selling (portfolio modifies position)
                    int sharesToSell = pos.shares;
                    
                    bool success = m_portfolio->sell(symbol, sharesToSell, bar.close);
                    
                    if (success) {
                        // Record the trade with the correct quantity
                        Trade trade;
                        trade.timestamp = bar.timestamp;
                        trade.action = "SELL";
                        trade.quantity = sharesToSell;  // Use captured value, not pos.shares
                        trade.price = bar.close;
                        trade.cash = m_portfolio->getCash();
                        trade.equity = m_portfolio->getEquity();
                        trade.pnl = m_portfolio->getTotalPnL();
                        
                        m_trades.push_back(trade);
                    }
                    break;  // Only one position per symbol for now
                }
            }
        }
        
        // Record equity for equity curve with timestamp
        m_portfolio->recordEquity(bar.timestamp);
        
        // Update progress
        m_progress = static_cast<double>(i + 1) / totalBars;
    }

    m_isRunning = false;
    m_progress = 1.0;
    
    // Store final equity
    m_endingEquity = m_portfolio->getEquity();

    return true;
}

double BacktestEngine::getProgress() const
{
    return m_progress;
}

// Return whether the backtest is currently running
bool BacktestEngine::isRunning() const
{
    return m_isRunning;
}

// Stop the backtest prematurely
void BacktestEngine::stop()
{
    m_isRunning = false;
}

const std::vector<Trade>& BacktestEngine::getTrades() const
{
    return m_trades;
}

double BacktestEngine::getStartingEquity() const
{
    return m_startingEquity;
}

double BacktestEngine::getEndingEquity() const
{
    return m_endingEquity;
}

double BacktestEngine::getTotalReturn() const
{
    if (m_startingEquity == 0.0) {
        return 0.0;
    }
    return ((m_endingEquity - m_startingEquity) / m_startingEquity) * 100.0;
}

std::vector<std::pair<long long, double>> BacktestEngine::getEquityCurveData() const
{
    if (!m_portfolio) {
        return {};
    }

    // Get equity curve with timestamps from portfolio
    const auto& equityWithTime = m_portfolio->getEquityCurveWithTime();
    
    // Convert to milliseconds for Qt charts
    std::vector<std::pair<long long, double>> result;
    result.reserve(equityWithTime.size());
    
    for (const auto& [timestamp, equity] : equityWithTime) {
        long long msTimestamp = static_cast<long long>(timestamp) * 1000;
        result.push_back(std::make_pair(msTimestamp, equity));
    }
    
    return result;
}

} // namespace core

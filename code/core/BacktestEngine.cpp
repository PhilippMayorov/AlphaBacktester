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

    // Reset progress
    m_progress = 0.0;
}

/**
 * Run the backtest simulation
 * Returns true if the backtest can run.
 * Currently, the simulation loop is a placeholder (TODO).
 */
bool BacktestEngine::run()
{
    // Ensure engine is initialized
    if (!m_historicalData || !m_strategy || !m_portfolio) {
        return false;
    }

    m_isRunning = true;
    m_progress = 0.0;

    // TODO: Implement simulation loop
    // 1. Iterate through historical data
    // 2. Generate strategy signals
    // 3. Simulate execution with slippage/costs
    // 4. Update portfolio
    // 5. Record equity curve

    m_isRunning = false;
    m_progress = 1.0;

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

} // namespace core

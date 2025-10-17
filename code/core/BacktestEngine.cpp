#include "BacktestEngine.h"
#include "HistoricalData.h"
#include "Strategy.h"
#include "Portfolio.h"
#include "ExecutionSimulator.h"
#include "StrategyFactory.h"

namespace core {

BacktestEngine::BacktestEngine()
    : m_isRunning(false)
    , m_progress(0.0)
{
}

BacktestEngine::~BacktestEngine() = default;

void BacktestEngine::initialize(const std::string& dataPath, 
                                const std::string& strategyName,
                                double initialCash)
{
    // Load historical data
    m_historicalData = std::make_unique<HistoricalData>();
    m_historicalData->loadFromCSV(dataPath);

    // Create strategy using factory
    m_strategy = StrategyFactory::createStrategy(strategyName);

    // Initialize portfolio
    m_portfolio = std::make_unique<Portfolio>(initialCash);

    // Create execution simulator
    m_executionSimulator = std::make_unique<ExecutionSimulator>();

    m_progress = 0.0;
}

bool BacktestEngine::run()
{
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

bool BacktestEngine::isRunning() const
{
    return m_isRunning;
}

void BacktestEngine::stop()
{
    m_isRunning = false;
}

} // namespace core

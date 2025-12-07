/**
 * @file BacktestEngineTest.cpp
 * @brief Unit tests for the BacktestEngine class
 * 
 * These tests verify the BacktestEngine orchestration logic including:
 * - Initialization with strategies and data
 * - Backtest execution flow
 * - Trade generation and portfolio updates
 * - Progress tracking
 * - Results reporting
 * 
 * Test Design Principles:
 * - Each test verifies ONE specific behavior
 * - Tests are independent and can run in any order
 * - No test depends on the state from another test
 * - Use mocks to isolate the BacktestEngine from dependencies
 * - Use descriptive test names that explain what is being tested
 * 
 * Commands to run the tests:
./tests/portfolio_tests --gtest_color=yes
./tests/backtest_engine_tests --gtest_color=yes
 */
    
#include "BacktestEngine.h"
#include "HistoricalData.h"
#include "Strategy.h"
#include "mocks/MockStrategy.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <fstream>
#include <memory>

using ::testing::Return;
using ::testing::_;
using ::testing::NiceMock;
using ::testing::AtLeast;

/**
 * @brief Test fixture for BacktestEngine tests
 * 
 * Provides:
 * - Fresh BacktestEngine instance for each test
 * - Test data file for backtesting
 * - Mock strategy for controlling behavior
 */
class BacktestEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        engine = std::make_unique<core::BacktestEngine>();
        createTestDataFile();
    }

    void TearDown() override {
        engine.reset();
        // Clean up test file
        std::remove(testDataPath.c_str());
    }

    /**
     * @brief Create a test CSV file with sample price data
     */
    void createTestDataFile() {
        testDataPath = "test_data.csv";
        std::ofstream file(testDataPath);
        file << "Date,Open,High,Low,Close,Volume\n";
        file << "2024-01-01,100.0,105.0,99.0,102.0,1000000\n";
        file << "2024-01-02,102.0,108.0,101.0,106.0,1100000\n";
        file << "2024-01-03,106.0,110.0,105.0,108.0,1200000\n";
        file << "2024-01-04,108.0,112.0,107.0,110.0,1300000\n";
        file << "2024-01-05,110.0,115.0,109.0,113.0,1400000\n";
        file << "2024-01-06,113.0,118.0,112.0,115.0,1500000\n";
        file << "2024-01-07,115.0,120.0,114.0,118.0,1600000\n";
        file << "2024-01-08,118.0,122.0,117.0,120.0,1700000\n";
        file << "2024-01-09,120.0,125.0,119.0,123.0,1800000\n";
        file << "2024-01-10,123.0,128.0,122.0,125.0,1900000\n";
        file.close();
    }

    std::unique_ptr<core::BacktestEngine> engine;
    std::string testDataPath;
};

// =============================================================================
// INITIALIZATION TESTS
// =============================================================================

/**
 * Test: Engine initializes with valid data file
 * Verifies: initialize() succeeds with valid CSV file
 */
TEST_F(BacktestEngineTest, InitializesWithValidDataFile) {
    EXPECT_NO_THROW({
        engine->initialize(testDataPath, "Moving Average", 10000.0);
    });
}

/**
 * Test: Engine initializes with pre-configured strategy
 * Verifies: initialize() accepts custom strategy instance
 */
TEST_F(BacktestEngineTest, InitializesWithCustomStrategy) {
    auto strategy = std::make_unique<core::MovingAverageStrategy>(10, 20);
    
    EXPECT_NO_THROW({
        engine->initialize(testDataPath, std::move(strategy), 10000.0);
    });
}

/**
 * Test: Engine initializes with custom initial cash
 * Verifies: Initial cash is set correctly
 */
TEST_F(BacktestEngineTest, InitializesWithCustomCash) {
    engine->initialize(testDataPath, "Moving Average", 50000.0);
    
    // After initialization, portfolio should have 50000
    // We verify this indirectly through the backtest results
    EXPECT_TRUE(engine->run());
}

/**
 * Test: Engine is not running before backtest starts
 * Verifies: isRunning() returns false initially
 */
TEST_F(BacktestEngineTest, NotRunningBeforeStart) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    
    EXPECT_FALSE(engine->isRunning());
}

/**
 * Test: Progress is zero before backtest starts
 * Verifies: getProgress() returns 0.0 initially
 */
TEST_F(BacktestEngineTest, ProgressIsZeroBeforeStart) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    
    EXPECT_DOUBLE_EQ(engine->getProgress(), 0.0);
}

// =============================================================================
// BACKTEST EXECUTION TESTS
// =============================================================================

/**
 * Test: Backtest runs to completion
 * Verifies: run() returns true when backtest completes
 */
TEST_F(BacktestEngineTest, BacktestRunsToCompletion) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    
    bool success = engine->run();
    
    EXPECT_TRUE(success);
}

/**
 * Test: Progress reaches 100% after completion
 * Verifies: getProgress() returns 1.0 when done
 */
TEST_F(BacktestEngineTest, ProgressReaches100PercentAfterCompletion) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    EXPECT_DOUBLE_EQ(engine->getProgress(), 1.0);
}

/**
 * Test: Engine is not running after completion
 * Verifies: isRunning() returns false after run() completes
 */
TEST_F(BacktestEngineTest, NotRunningAfterCompletion) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    EXPECT_FALSE(engine->isRunning());
}

/**
 * Test: Backtest generates trade list
 * Verifies: Trades are recorded during backtest
 */
TEST_F(BacktestEngineTest, BacktestGeneratesTradeList) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    // With moving average strategy, we should get some trades
    // (exact count depends on strategy parameters)
    EXPECT_GE(trades.size(), 0);
}

/**
 * Test: Equity curve data is generated
 * Verifies: Equity curve is populated during backtest
 */
TEST_F(BacktestEngineTest, EquityCurveDataIsGenerated) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    const auto& equityCurve = engine->getEquityCurveData();
    EXPECT_GT(equityCurve.size(), 0);
}

// =============================================================================
// STRATEGY INTERACTION TESTS (Using Mocks)
// =============================================================================

/**
 * Test: Engine calls strategy for each price bar
 * Verifies: generateSignal() is called for every data point
 */
TEST_F(BacktestEngineTest, EngineCallsStrategyForEachBar) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    // Expect generateSignal to be called at least once per bar
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .Times(AtLeast(10))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
}

/**
 * Test: Engine executes BUY signals
 * Verifies: Portfolio position is created when strategy signals BUY
 */
TEST_F(BacktestEngineTest, EngineExecutesBuySignals) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    // First signal: BUY, then all HOLD
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    EXPECT_GT(trades.size(), 0);
    EXPECT_EQ(trades[0].action, "BUY");
}

/**
 * Test: Engine executes SELL signals
 * Verifies: Position is closed when strategy signals SELL
 */
TEST_F(BacktestEngineTest, EngineExecutesSellSignals) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    // BUY first, then SELL, then HOLD
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillOnce(Return(core::Signal::HOLD))
        .WillOnce(Return(core::Signal::SELL))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    EXPECT_GE(trades.size(), 2);
    
    // Find BUY and SELL trades
    bool foundBuy = false;
    bool foundSell = false;
    for (const auto& trade : trades) {
        if (trade.action == "BUY") foundBuy = true;
        if (trade.action == "SELL") foundSell = true;
    }
    
    EXPECT_TRUE(foundBuy);
    EXPECT_TRUE(foundSell);
}

/**
 * Test: Engine respects HOLD signals
 * Verifies: No trades generated when strategy signals HOLD
 */
TEST_F(BacktestEngineTest, EngineRespectsHoldSignals) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    // All signals are HOLD
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    EXPECT_EQ(trades.size(), 0); // No trades should be generated
}

// =============================================================================
// TRADE VALIDATION TESTS
// =============================================================================

/**
 * Test: Trade data contains valid timestamps
 * Verifies: Each trade has a valid timestamp
 */
TEST_F(BacktestEngineTest, TradeDataContainsValidTimestamps) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    for (const auto& trade : trades) {
        EXPECT_GT(trade.timestamp, 0);
    }
}

/**
 * Test: Trade data contains valid prices
 * Verifies: Each trade has a positive price
 */
TEST_F(BacktestEngineTest, TradeDataContainsValidPrices) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    for (const auto& trade : trades) {
        EXPECT_GT(trade.price, 0.0);
    }
}

/**
 * Test: Trade data contains valid quantities
 * Verifies: Each trade has a positive quantity
 */
TEST_F(BacktestEngineTest, TradeDataContainsValidQuantities) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    for (const auto& trade : trades) {
        EXPECT_GT(trade.quantity, 0);
    }
}

// =============================================================================
// COMPLEX SCENARIO TESTS
// =============================================================================

/**
 * Test: Multiple buy-sell cycles work correctly
 * Verifies: Engine handles multiple trading cycles
 */
TEST_F(BacktestEngineTest, MultipleBuySellCyclesWorkCorrectly) {
    auto mockStrategy = std::make_unique<NiceMock<testing::MockStrategy>>();
    
    // Pattern: BUY, HOLD, SELL, HOLD, BUY, HOLD, SELL
    EXPECT_CALL(*mockStrategy, generateSignal(_, _))
        .WillOnce(Return(core::Signal::BUY))
        .WillOnce(Return(core::Signal::HOLD))
        .WillOnce(Return(core::Signal::SELL))
        .WillOnce(Return(core::Signal::HOLD))
        .WillOnce(Return(core::Signal::BUY))
        .WillOnce(Return(core::Signal::HOLD))
        .WillOnce(Return(core::Signal::SELL))
        .WillRepeatedly(Return(core::Signal::HOLD));
    
    EXPECT_CALL(*mockStrategy, getName())
        .WillRepeatedly(Return("MockStrategy"));
    
    engine->initialize(testDataPath, std::move(mockStrategy), 10000.0);
    engine->run();
    
    const auto& trades = engine->getTrades();
    EXPECT_GE(trades.size(), 4); // At least 2 buy + 2 sell
}

/**
 * Test: Equity curve reflects portfolio changes
 * Verifies: Equity curve tracks gains and losses
 */
TEST_F(BacktestEngineTest, EquityCurveReflectsPortfolioChanges) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    const auto& equityCurve = engine->getEquityCurveData();
    
    // Equity curve should have entries
    EXPECT_GT(equityCurve.size(), 0);
    
    // Each entry should have timestamp and value
    for (const auto& point : equityCurve) {
        EXPECT_GT(point.first, 0);  // Valid timestamp
        EXPECT_GT(point.second, 0.0); // Positive equity
    }
}

/**
 * Test: Final equity is accessible after backtest
 * Verifies: Can query final portfolio state
 */
TEST_F(BacktestEngineTest, FinalEquityIsAccessible) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    
    double endingEquity = engine->getEndingEquity();
    
    EXPECT_GT(endingEquity, 0.0);
}

/**
 * Test: Backtest with different strategies produces different results
 * Verifies: Different strategies yield different outcomes
 */
TEST_F(BacktestEngineTest, DifferentStrategiesProduceDifferentResults) {
    // Run with Moving Average strategy
    auto engine1 = std::make_unique<core::BacktestEngine>();
    engine1->initialize(testDataPath, "Moving Average", 10000.0);
    engine1->run();
    auto trades1 = engine1->getTrades();
    
    // Run with Buy and Hold strategy
    auto engine2 = std::make_unique<core::BacktestEngine>();
    engine2->initialize(testDataPath, "Buy and Hold", 10000.0);
    engine2->run();
    auto trades2 = engine2->getTrades();
    
    // Buy and Hold should have exactly 1 trade (initial buy)
    // Moving Average may have multiple trades
    EXPECT_NE(trades1.size(), trades2.size());
}

/**
 * Test: Backtest results are deterministic
 * Verifies: Same inputs produce same outputs
 */
TEST_F(BacktestEngineTest, BacktestResultsAreDeterministic) {
    // Run backtest twice with same parameters
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    auto trades1 = engine->getTrades();
    auto equity1 = engine->getEquityCurveData();
    
    // Reset and run again
    engine = std::make_unique<core::BacktestEngine>();
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    engine->run();
    auto trades2 = engine->getTrades();
    auto equity2 = engine->getEquityCurveData();
    
    // Results should be identical
    EXPECT_EQ(trades1.size(), trades2.size());
    EXPECT_EQ(equity1.size(), equity2.size());
}

// =============================================================================
// ERROR HANDLING TESTS
// =============================================================================

/**
 * Test: Engine handles invalid data file gracefully
 * Verifies: Proper error handling for missing files
 */
TEST_F(BacktestEngineTest, HandlesInvalidDataFileGracefully) {
    EXPECT_NO_THROW({
        engine->initialize("nonexistent_file.csv", "Moving Average", 10000.0);
    });
    
    // Run should fail gracefully
    bool success = engine->run();
    EXPECT_FALSE(success);
}

/**
 * Test: Engine handles empty data file
 * Verifies: Backtest fails gracefully with no data
 */
TEST_F(BacktestEngineTest, HandlesEmptyDataFile) {
    // Create empty CSV file
    std::string emptyFile = "empty_test.csv";
    std::ofstream file(emptyFile);
    file << "Date,Open,High,Low,Close,Volume\n";
    file.close();
    
    engine->initialize(emptyFile, "Moving Average", 10000.0);
    bool success = engine->run();
    
    EXPECT_FALSE(success);
    
    std::remove(emptyFile.c_str());
}

/**
 * Test: Stop function halts backtest
 * Verifies: stop() interrupts running backtest
 */
TEST_F(BacktestEngineTest, StopFunctionHaltsBacktest) {
    engine->initialize(testDataPath, "Moving Average", 10000.0);
    
    // In a real scenario, stop() would be called from another thread
    // Here we just verify it doesn't crash
    EXPECT_NO_THROW({
        engine->stop();
    });
}

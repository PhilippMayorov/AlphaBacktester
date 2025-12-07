/**
 * @file PortfolioTest.cpp
 * @brief Unit tests for the Portfolio class
 * 
 * These tests verify the Portfolio class functionality including:
 * - Position management (buy/sell operations)
 * - Cash and equity calculations
 * - Trade execution validation
 * - Equity curve tracking
 * 
 * Test Design Principles:
 * - Each test verifies one specific behavior
 * - Tests are independent and can run in any order
 * - No test depends on the state from another test
 * - Use descriptive test names that explain what is being tested
 */

#include "Portfolio.h"
#include <gtest/gtest.h>
#include <ctime>

/**
 * @brief Test fixture for Portfolio tests
 * 
 * Provides fresh Portfolio instances for each test.
 * Tests do not share state - each gets its own fixture.
 */
class PortfolioTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Each test gets a fresh portfolio with $10,000
        portfolio = std::make_unique<core::Portfolio>(10000.0);
    }

    void TearDown() override {
        // Clean up after each test
        portfolio.reset();
    }

    std::unique_ptr<core::Portfolio> portfolio;
};

// =============================================================================
// INITIALIZATION TESTS
// =============================================================================

/**
 * Test: Portfolio starts with correct initial cash
 * Verifies: Constructor sets initial cash correctly
 */
TEST_F(PortfolioTest, InitialCashIsSetCorrectly) {
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10000.0);
}

/**
 * Test: Portfolio starts with equity equal to initial cash
 * Verifies: When no positions exist, equity = cash
 */
TEST_F(PortfolioTest, InitialEquityEqualsCash) {
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), 10000.0);
}

/**
 * Test: Portfolio starts with no positions
 * Verifies: Positions vector is empty on initialization
 */
TEST_F(PortfolioTest, InitiallyHasNoPositions) {
    EXPECT_TRUE(portfolio->getPositions().empty());
}

/**
 * Test: Equity curve starts with one entry
 * Verifies: Initial equity is recorded in the curve
 */
TEST_F(PortfolioTest, EquityCurveHasInitialEntry) {
    EXPECT_EQ(portfolio->getEquityCurve().size(), 1);
    EXPECT_DOUBLE_EQ(portfolio->getEquityCurve()[0], 10000.0);
}

// =============================================================================
// BUY OPERATION TESTS
// =============================================================================

/**
 * Test: Successful buy reduces cash by correct amount
 * Verifies: buy() deducts (shares * price) from cash
 */
TEST_F(PortfolioTest, BuyOperationReducesCash) {
    bool success = portfolio->buy("AAPL", 10, 150.0);
    
    EXPECT_TRUE(success);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10000.0 - (10 * 150.0));
}

/**
 * Test: Successful buy creates a position
 * Verifies: Position is added to portfolio after buy
 */
TEST_F(PortfolioTest, BuyOperationCreatesPosition) {
    portfolio->buy("AAPL", 10, 150.0);
    
    const auto& positions = portfolio->getPositions();
    EXPECT_EQ(positions.size(), 1);
    EXPECT_EQ(positions[0].symbol, "AAPL");
    EXPECT_EQ(positions[0].shares, 10);
}

/**
 * Test: Buy fails when insufficient cash
 * Verifies: Cannot buy if cost exceeds available cash
 */
TEST_F(PortfolioTest, BuyFailsWithInsufficientCash) {
    bool success = portfolio->buy("AAPL", 100, 150.0); // Costs $15,000
    
    EXPECT_FALSE(success);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10000.0); // Cash unchanged
    EXPECT_TRUE(portfolio->getPositions().empty()); // No position created
}

/**
 * Test: Buy with zero shares fails
 * Verifies: Cannot buy zero or negative shares
 */
TEST_F(PortfolioTest, BuyFailsWithZeroShares) {
    bool success = portfolio->buy("AAPL", 0, 150.0);
    
    EXPECT_FALSE(success);
    EXPECT_TRUE(portfolio->getPositions().empty());
}

/**
 * Test: Buy with negative price fails
 * Verifies: Price must be positive
 */
TEST_F(PortfolioTest, BuyFailsWithNegativePrice) {
    bool success = portfolio->buy("AAPL", 10, -150.0);
    
    EXPECT_FALSE(success);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10000.0);
}

/**
 * Test: Multiple buys of same symbol accumulate shares
 * Verifies: Buying same symbol adds to existing position
 */
TEST_F(PortfolioTest, MultipleBuysAccumulateShares) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->buy("AAPL", 5, 160.0);
    
    const auto& positions = portfolio->getPositions();
    EXPECT_EQ(positions.size(), 1);
    EXPECT_EQ(positions[0].shares, 15); // 10 + 5
}

// =============================================================================
// SELL OPERATION TESTS
// =============================================================================

/**
 * Test: Successful sell increases cash
 * Verifies: sell() adds (shares * price) to cash
 */
TEST_F(PortfolioTest, SellOperationIncreasesCash) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->sell("AAPL", 10, 160.0);
    
    // Started with 10000, spent 1500, received 1600
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10100.0);
}

/**
 * Test: Sell fails when no position exists
 * Verifies: Cannot sell what you don't own
 */
TEST_F(PortfolioTest, SellFailsWhenNoPosition) {
    bool success = portfolio->sell("AAPL", 10, 150.0);
    
    EXPECT_FALSE(success);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10000.0); // Cash unchanged
}

/**
 * Test: Sell fails when insufficient shares
 * Verifies: Cannot sell more shares than owned
 */
TEST_F(PortfolioTest, SellFailsWithInsufficientShares) {
    portfolio->buy("AAPL", 10, 150.0);
    bool success = portfolio->sell("AAPL", 20, 160.0);
    
    EXPECT_FALSE(success);
    EXPECT_EQ(portfolio->getPositions()[0].shares, 10); // Shares unchanged
}

/**
 * Test: Partial sell reduces position
 * Verifies: Selling some shares reduces position size
 */
TEST_F(PortfolioTest, PartialSellReducesPosition) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->sell("AAPL", 5, 160.0);
    
    const auto& positions = portfolio->getPositions();
    EXPECT_EQ(positions.size(), 1);
    EXPECT_EQ(positions[0].shares, 5); // 10 - 5
}

/**
 * Test: Selling all shares removes position
 * Verifies: Position is removed when all shares are sold
 */
TEST_F(PortfolioTest, SellAllSharesRemovesPosition) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->sell("AAPL", 10, 160.0);
    
    EXPECT_TRUE(portfolio->getPositions().empty());
}

// =============================================================================
// EQUITY CALCULATION TESTS
// =============================================================================

/**
 * Test: Equity includes position value
 * Verifies: Equity = cash + (shares * current_price)
 */
TEST_F(PortfolioTest, EquityIncludesPositionValue) {
    portfolio->buy("AAPL", 10, 150.0); // Costs $1,500
    portfolio->updatePrices("AAPL", 160.0); // Position now worth $1,600
    
    // Cash: 10000 - 1500 = 8500
    // Position: 10 * 160 = 1600
    // Total equity: 10100
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), 10100.0);
}

/**
 * Test: Equity reflects unrealized gains
 * Verifies: Position value increases with price
 */
TEST_F(PortfolioTest, EquityReflectsUnrealizedGains) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->updatePrices("AAPL", 200.0); // Price increased by $50/share
    
    double expectedEquity = 10000.0 - 1500.0 + (10 * 200.0);
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), expectedEquity);
}

/**
 * Test: Equity reflects unrealized losses
 * Verifies: Position value decreases with price
 */
TEST_F(PortfolioTest, EquityReflectsUnrealizedLosses) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->updatePrices("AAPL", 100.0); // Price decreased by $50/share
    
    double expectedEquity = 10000.0 - 1500.0 + (10 * 100.0);
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), expectedEquity);
}

/**
 * Test: Equity with multiple positions
 * Verifies: Equity calculation works with multiple holdings
 */
TEST_F(PortfolioTest, EquityWithMultiplePositions) {
    portfolio->buy("AAPL", 10, 150.0);  // Costs $1,500
    portfolio->buy("GOOGL", 5, 100.0);  // Costs $500
    
    portfolio->updatePrices("AAPL", 160.0);
    portfolio->updatePrices("GOOGL", 110.0);
    
    // Cash: 10000 - 1500 - 500 = 8000
    // AAPL: 10 * 160 = 1600
    // GOOGL: 5 * 110 = 550
    // Total: 10150
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), 10150.0);
}

// =============================================================================
// EQUITY CURVE TESTS
// =============================================================================

/**
 * Test: Equity curve records values correctly
 * Verifies: recordEquity() adds current equity to curve
 */
TEST_F(PortfolioTest, EquityCurveRecordsValues) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->recordEquity(std::time(nullptr));
    
    const auto& curve = portfolio->getEquityCurve();
    EXPECT_EQ(curve.size(), 2); // Initial + one recording
}

/**
 * Test: Equity curve with timestamps
 * Verifies: Timestamped equity curve tracks time
 */
TEST_F(PortfolioTest, EquityCurveWithTimestampsWorks) {
    std::time_t now = std::time(nullptr);
    
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->recordEquity(now);
    
    const auto& curveWithTime = portfolio->getEquityCurveWithTime();
    EXPECT_EQ(curveWithTime.size(), 1);
    EXPECT_EQ(curveWithTime[0].first, now);
}

/**
 * Test: Equity curve grows with each recording
 * Verifies: Multiple recordings create multiple entries
 */
TEST_F(PortfolioTest, EquityCurveGrowsWithRecordings) {
    std::time_t t1 = std::time(nullptr);
    std::time_t t2 = t1 + 3600; // 1 hour later
    std::time_t t3 = t2 + 3600; // 2 hours later
    
    portfolio->recordEquity(t1);
    portfolio->recordEquity(t2);
    portfolio->recordEquity(t3);
    
    EXPECT_EQ(portfolio->getEquityCurveWithTime().size(), 3);
}

// =============================================================================
// COMPLEX SCENARIO TESTS
// =============================================================================

/**
 * Test: Complete buy-sell cycle maintains correct state
 * Verifies: Complex trading scenario works correctly
 */
TEST_F(PortfolioTest, CompleteBuySellCycleMaintainsState) {
    // Buy phase
    portfolio->buy("AAPL", 10, 150.0);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 8500.0);
    
    // Price increases
    portfolio->updatePrices("AAPL", 180.0);
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), 10300.0);
    
    // Sell phase
    portfolio->sell("AAPL", 10, 180.0);
    EXPECT_DOUBLE_EQ(portfolio->getCash(), 10300.0);
    EXPECT_TRUE(portfolio->getPositions().empty());
    EXPECT_DOUBLE_EQ(portfolio->getEquity(), 10300.0);
}

/**
 * Test: Multiple symbols trade independently
 * Verifies: Different symbols don't interfere with each other
 */
TEST_F(PortfolioTest, MultipleSymbolsTradeIndependently) {
    portfolio->buy("AAPL", 10, 150.0);
    portfolio->buy("GOOGL", 5, 100.0);
    
    portfolio->sell("AAPL", 5, 160.0);
    
    // AAPL position reduced, GOOGL untouched
    const auto& positions = portfolio->getPositions();
    EXPECT_EQ(positions.size(), 2);
    
    // Find each position (order may vary)
    bool foundAAPL = false;
    bool foundGOOGL = false;
    
    for (const auto& pos : positions) {
        if (pos.symbol == "AAPL") {
            EXPECT_EQ(pos.shares, 5);
            foundAAPL = true;
        } else if (pos.symbol == "GOOGL") {
            EXPECT_EQ(pos.shares, 5);
            foundGOOGL = true;
        }
    }
    
    EXPECT_TRUE(foundAAPL);
    EXPECT_TRUE(foundGOOGL);
}

/**
 * Test: Profit calculation is accurate
 * Verifies: Realized profit = (sell_price - buy_price) * shares
 */
TEST_F(PortfolioTest, ProfitCalculationIsAccurate) {
    double initialCash = portfolio->getCash();
    
    portfolio->buy("AAPL", 10, 150.0);  // Cost: $1,500
    portfolio->sell("AAPL", 10, 175.0); // Revenue: $1,750
    
    double finalCash = portfolio->getCash();
    double profit = finalCash - initialCash;
    
    EXPECT_DOUBLE_EQ(profit, 250.0); // $25 profit per share * 10 shares
}

#pragma once

#include "Strategy.h"
#include <gmock/gmock.h>

namespace testing {

using ParameterVector = std::vector<std::pair<std::string, double>>;
using PriceBarVector = std::vector<core::PriceBar>;

/**
 * @brief Mock implementation of TradingStrategy for testing
 * 
 * Uses Google Mock to create a test double that can:
 * - Set expectations on method calls
 * - Specify return values
 * - Verify interactions with the BacktestEngine
 */
class MockStrategy : public core::TradingStrategy {
public:
    MOCK_METHOD(core::Signal, generateSignal, 
                (const PriceBarVector& bars, size_t currentIndex), 
                (const, override));
    
    MOCK_METHOD(std::string, getName, (), (const, override));
    
    MOCK_METHOD(void, setParameters, 
                (const ParameterVector& params), 
                (override));
};

} // namespace testing

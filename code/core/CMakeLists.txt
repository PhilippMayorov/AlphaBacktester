# Core layer library
add_library(BTS_Core STATIC
    BacktestEngine.h
    BacktestEngine.cpp
    HistoricalData.h
    HistoricalData.cpp
    Strategy.h
    Strategy.cpp
    StrategyFactory.h
    StrategyFactory.cpp
    Portfolio.h
    Portfolio.cpp
    ExecutionSimulator.h
    ExecutionSimulator.cpp
)

target_include_directories(BTS_Core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# No Qt dependencies for core layer (pure C++)

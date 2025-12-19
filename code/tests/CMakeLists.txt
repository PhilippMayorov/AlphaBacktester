# Google Test Configuration for Backtest Trading Simulator
cmake_minimum_required(VERSION 3.19)

# Enable testing
enable_testing()

# Fetch Google Test from GitHub
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../core
    ${CMAKE_CURRENT_SOURCE_DIR}/../report
)

# Portfolio Tests
add_executable(portfolio_tests
    PortfolioTest.cpp
)

target_link_libraries(portfolio_tests
    PRIVATE
        GTest::gtest_main
        GTest::gmock
        BTS_Core
)

# BacktestEngine Tests (with mocks)
add_executable(backtest_engine_tests
    BacktestEngineTest.cpp
    mocks/MockStrategy.h
)

target_link_libraries(backtest_engine_tests
    PRIVATE
        GTest::gtest_main
        GTest::gmock
        BTS_Core
)

# Add tests to CTest
include(GoogleTest)
gtest_discover_tests(portfolio_tests)
gtest_discover_tests(backtest_engine_tests)

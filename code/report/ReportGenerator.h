#pragma once

#include <string>
#include <vector>
#include <ctime>

namespace core {
    class Portfolio;
    struct Trade;
}

namespace report {

/**
 * @brief Performance metrics for backtest results
 */
struct PerformanceMetrics {
    double totalReturn;
    double annualizedReturn;
    double sharpeRatio;
    double maxDrawdown;
    double winRate;
    int totalTrades;
    double finalEquity;

    PerformanceMetrics()
        : totalReturn(0.0)
        , annualizedReturn(0.0)
        , sharpeRatio(0.0)
        , maxDrawdown(0.0)
        , winRate(0.0)
        , totalTrades(0)
        , finalEquity(0.0)
    {}
};

/**
 * @brief Generates performance reports and exports data
 * 
 * Independent of UI layer - produces CSV files and calculates
 * performance metrics from Portfolio and BacktestEngine results.
 */
class ReportGenerator {
public:
    ReportGenerator();
    ~ReportGenerator();

    /**
     * @brief Generate performance metrics from portfolio
     * @param portfolio The portfolio to analyze
     * @return Calculated performance metrics
     */
    PerformanceMetrics generateMetrics(const core::Portfolio& portfolio) const;

    /**
     * @brief Export equity curve to CSV
     * @param equityCurve Vector of equity values over time
     * @param filePath Output CSV file path
     * @return True if export succeeded
     */
    bool exportEquityCurve(const std::vector<double>& equityCurve, 
                          const std::string& filePath) const;

    /**
     * @brief Export performance summary to text file
     * @param metrics Performance metrics to export
     * @param filePath Output text file path
     * @return True if export succeeded
     */
    bool exportSummary(const PerformanceMetrics& metrics, 
                      const std::string& filePath) const;

    /**
     * @brief Export all trades to CSV
     * @param trades Vector of trade history
     * @param filePath Output CSV file path
     * @return True if export succeeded
     */
    bool exportTrades(const std::vector<core::Trade>& trades, 
                     const std::string& filePath) const;

    /**
     * @brief Export equity curve with timestamps to CSV
     * @param equityData Vector of (timestamp, equity) pairs
     * @param filePath Output CSV file path
     * @return True if export succeeded
     */
    bool exportEquityCurveWithTime(const std::vector<std::pair<std::time_t, double>>& equityData,
                                   const std::string& filePath) const;

    /**
     * @brief Export performance summary with trade details
     * @param trades Vector of trade history
     * @param startingEquity Initial equity value
     * @param endingEquity Final equity value
     * @param filePath Output text file path
     * @return True if export succeeded
     */
    bool exportDetailedSummary(const std::vector<core::Trade>& trades,
                              double startingEquity,
                              double endingEquity,
                              const std::string& filePath) const;

private:
    /**
     * @brief Calculate maximum drawdown from equity curve
     */
    double calculateMaxDrawdown(const std::vector<double>& equityCurve) const;

    /**
     * @brief Calculate Sharpe ratio
     */
    double calculateSharpeRatio(const std::vector<double>& returns) const;
};

} // namespace report

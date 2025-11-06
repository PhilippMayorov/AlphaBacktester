#include "ReportGenerator.h"
#include "../core/Portfolio.h"
#include <fstream>
#include <cmath>
#include <algorithm>
#include <numeric>

namespace report {

ReportGenerator::ReportGenerator() = default;

ReportGenerator::~ReportGenerator() = default;

PerformanceMetrics ReportGenerator::generateMetrics(const core::Portfolio& portfolio) const
{
    PerformanceMetrics metrics;

    const auto& equityCurve = portfolio.getEquityCurve();
    
    // Ensure there is enough data to calculate metrics
    if (equityCurve.size() < 2) {
        return metrics; 
    }

    double initialEquity = equityCurve.front();
    double finalEquity = equityCurve.back();

    metrics.finalEquity = finalEquity;
    metrics.totalReturn = ((finalEquity - initialEquity) / initialEquity) * 100.0;

    // Calculate returns for Sharpe ratio
    std::vector<double> returns;
    for (size_t i = 1; i < equityCurve.size(); ++i) {
        double dailyReturn = (equityCurve[i] - equityCurve[i-1]) / equityCurve[i-1];
        returns.push_back(dailyReturn);
    }

    metrics.sharpeRatio = calculateSharpeRatio(returns);
    metrics.maxDrawdown = calculateMaxDrawdown(equityCurve);

    // TODO: Calculate annualized return, win rate, total trades
    // These require trade history and time period information

    return metrics;
}

bool ReportGenerator::exportEquityCurve(const std::vector<double>& equityCurve, 
                                       const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

     // Write equity data to CSV file
    file << "Period,Equity\n";
    for (size_t i = 0; i < equityCurve.size(); ++i) {
        file << i << "," << equityCurve[i] << "\n";
    }

    file.close();
    return true;
}

bool ReportGenerator::exportSummary(const PerformanceMetrics& metrics, 
                                   const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    // Write performance summary report
    file << "=== Backtest Performance Summary ===\n\n";
    file << "Final Equity: $" << metrics.finalEquity << "\n";
    file << "Total Return: " << metrics.totalReturn << "%\n";
    file << "Annualized Return: " << metrics.annualizedReturn << "%\n";
    file << "Sharpe Ratio: " << metrics.sharpeRatio << "\n";
    file << "Max Drawdown: " << metrics.maxDrawdown << "%\n";
    file << "Win Rate: " << metrics.winRate << "%\n";
    file << "Total Trades: " << metrics.totalTrades << "\n";

    file.close();
    return true;
}

bool ReportGenerator::exportTrades(const core::Portfolio& portfolio, 
                                   const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

     // Write position details and P&L to CSV
    file << "Symbol,Shares,Entry Price,Current Price,P&L\n";
    for (const auto& pos : portfolio.getPositions()) {
        double pnl = (pos.currentPrice - pos.entryPrice) * pos.shares;
        file << pos.symbol << ","
             << pos.shares << ","
             << pos.entryPrice << ","
             << pos.currentPrice << ","
             << pnl << "\n";
    }

    file.close();
    return true;
}

double ReportGenerator::calculateMaxDrawdown(const std::vector<double>& equityCurve) const
{
    if (equityCurve.empty()) {
        return 0.0;
    }

    double maxDrawdown = 0.0;
    double peak = equityCurve[0];

    // Track the largest decline from any historical peak
    for (double equity : equityCurve) {
        if (equity > peak) {
            peak = equity;
        }

        double drawdown = ((peak - equity) / peak) * 100.0;
        if (drawdown > maxDrawdown) {
            maxDrawdown = drawdown;
        }
    }

    return maxDrawdown;
}

double ReportGenerator::calculateSharpeRatio(const std::vector<double>& returns) const
{
    if (returns.empty()) {
        return 0.0;
    }

    // Calculate mean return
    double meanReturn = std::accumulate(returns.begin(), returns.end(), 0.0) / returns.size();

    // Calculate standard deviation
    double variance = 0.0;
    for (double ret : returns) {
        variance += std::pow(ret - meanReturn, 2);
    }
    variance /= returns.size();
    double stdDev = std::sqrt(variance);

    if (stdDev == 0.0) {
        return 0.0;
    }

    // Sharpe ratio (assuming risk-free rate = 0 for simplicity)
    // Annualized: multiply by sqrt(252) for daily returns
    return (meanReturn / stdDev) * std::sqrt(252.0);
}

} // namespace report

#include "ReportGenerator.h"
#include "../core/Portfolio.h"
#include "../core/BacktestEngine.h"
#include <fstream>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <sstream>
#include <ctime>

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

bool ReportGenerator::exportTrades(const std::vector<core::Trade>& trades, 
                                   const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    // Write CSV header
    file << "Date,Time,Action,Quantity,Price,Cash After,Equity After,Cumulative PnL\n";
    
    // Write each trade
    for (const auto& trade : trades) {
        // Convert timestamp to readable date/time
        std::tm* tm_info = std::localtime(&trade.timestamp);
        char date_buffer[20];
        char time_buffer[20];
        std::strftime(date_buffer, 20, "%Y-%m-%d", tm_info);
        std::strftime(time_buffer, 20, "%H:%M:%S", tm_info);
        
        file << date_buffer << ","
             << time_buffer << ","
             << trade.action << ","
             << trade.quantity << ","
             << std::fixed << std::setprecision(2) << trade.price << ","
             << trade.cash << ","
             << trade.equity << ","
             << trade.pnl << "\n";
    }

    file.close();
    return true;
}

bool ReportGenerator::exportEquityCurveWithTime(const std::vector<std::pair<std::time_t, double>>& equityData,
                                                const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    // Write CSV header
    file << "Date,Time,Equity\n";
    
    // Write equity data with timestamps
    for (const auto& [timestamp, equity] : equityData) {
        std::tm* tm_info = std::localtime(&timestamp);
        char date_buffer[20];
        char time_buffer[20];
        std::strftime(date_buffer, 20, "%Y-%m-%d", tm_info);
        std::strftime(time_buffer, 20, "%H:%M:%S", tm_info);
        
        file << date_buffer << ","
             << time_buffer << ","
             << std::fixed << std::setprecision(2) << equity << "\n";
    }

    file.close();
    return true;
}

bool ReportGenerator::exportDetailedSummary(const std::vector<core::Trade>& trades,
                                            double startingEquity,
                                            double endingEquity,
                                            const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    // Calculate summary statistics
    int totalTrades = trades.size();
    int buyTrades = 0;
    int sellTrades = 0;
    double totalPnL = endingEquity - startingEquity;
    double totalReturn = (totalPnL / startingEquity) * 100.0;

    for (const auto& trade : trades) {
        if (trade.action == "BUY") {
            buyTrades++;
        } else if (trade.action == "SELL") {
            sellTrades++;
        }
    }

    // Write summary report
    file << "========================================\n";
    file << "   BACKTEST PERFORMANCE SUMMARY\n";
    file << "========================================\n\n";
    
    file << "EQUITY SUMMARY:\n";
    file << "  Starting Equity: $" << std::fixed << std::setprecision(2) << startingEquity << "\n";
    file << "  Ending Equity:   $" << endingEquity << "\n";
    file << "  Total P&L:       $" << totalPnL << "\n";
    file << "  Total Return:    " << totalReturn << "%\n\n";
    
    file << "TRADE SUMMARY:\n";
    file << "  Total Trades:    " << totalTrades << "\n";
    file << "  Buy Orders:      " << buyTrades << "\n";
    file << "  Sell Orders:     " << sellTrades << "\n\n";

    if (totalTrades > 0) {
        file << "TRADE DETAILS:\n";
        file << "  " << std::left << std::setw(20) << "Date/Time"
             << std::setw(8) << "Action"
             << std::setw(10) << "Quantity"
             << std::setw(12) << "Price"
             << std::setw(15) << "Equity After"
             << std::setw(15) << "Cumul. P&L" << "\n";
        file << "  " << std::string(80, '-') << "\n";

        for (const auto& trade : trades) {
            std::tm* tm_info = std::localtime(&trade.timestamp);
            char datetime_buffer[30];
            std::strftime(datetime_buffer, 30, "%Y-%m-%d %H:%M", tm_info);

            file << "  " << std::left << std::setw(20) << datetime_buffer
                 << std::setw(8) << trade.action
                 << std::setw(10) << trade.quantity
                 << "$" << std::setw(11) << std::fixed << std::setprecision(2) << trade.price
                 << "$" << std::setw(14) << trade.equity
                 << "$" << std::setw(14) << trade.pnl << "\n";
        }
    } else {
        file << "No trades were executed during this backtest.\n";
    }

    file << "\n========================================\n";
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

#pragma once

#include <vector>
#include <string>
#include <ctime>

namespace core {

/**
 * @brief Represents a single price bar (OHLCV data)
 */
struct PriceBar {
    std::time_t timestamp;
    double open;
    double high;
    double low;
    double close;
    double volume;

    PriceBar() : timestamp(0), open(0), high(0), low(0), close(0), volume(0) {}
};

/**
 * @brief Manages historical market data loaded from CSV files
 * 
 * Provides access to price bars for backtesting and ensures
 * data is properly sorted and validated.
 */
class HistoricalData {
public:
    HistoricalData();
    ~HistoricalData();

    /**
     * @brief Load OHLCV data from CSV file
     * @param filePath Path to CSV file (format: Date,Open,High,Low,Close,Volume)
     * @return True if data loaded successfully
     */
    bool loadFromCSV(const std::string& filePath);

    /**
     * @brief Get the number of price bars
     */
    size_t size() const;

    /**
     * @brief Get a specific price bar by index
     */
    const PriceBar& getBar(size_t index) const;

    /**
     * @brief Get all price bars
     */
    const std::vector<PriceBar>& getAllBars() const;

    /**
     * @brief Check if data is loaded and valid
     */
    bool isValid() const;

private:
    std::vector<PriceBar> m_bars;
    bool m_isValid;

    /**
     * @brief Parse a date string to time_t
     */
    std::time_t parseDate(const std::string& dateStr) const;
};

} // namespace core

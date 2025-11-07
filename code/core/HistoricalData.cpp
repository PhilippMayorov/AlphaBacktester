#include "HistoricalData.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace core {

HistoricalData::HistoricalData()
    : m_isValid(false)
{
}

HistoricalData::~HistoricalData() = default;

bool HistoricalData::loadFromCSV(const std::string& filePath)
{
    m_bars.clear();
    m_isValid = false;

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;  // Return false if the file can't be opened
    }

    std::string line;
    // Skip header line
    std::getline(file, line);

     // Read each line and parse the bar data
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string token;
        PriceBar bar;

        // Parse CSV fields in order: Date, Open, High, Low, Close, Volume
        if (std::getline(ss, token, ',')) {
            bar.timestamp = parseDate(token);
        }
        if (std::getline(ss, token, ',')) {
            bar.open = std::stod(token);
        }
        if (std::getline(ss, token, ',')) {
            bar.high = std::stod(token);
        }
        if (std::getline(ss, token, ',')) {
            bar.low = std::stod(token);
        }
        if (std::getline(ss, token, ',')) {
            bar.close = std::stod(token);
        }
        if (std::getline(ss, token, ',')) {
            bar.volume = std::stod(token);
        }

        m_bars.push_back(bar);
    }

    file.close();

    // Ensure bars are sorted by time before use
    std::sort(m_bars.begin(), m_bars.end(), 
              [](const PriceBar& a, const PriceBar& b) {
                  return a.timestamp < b.timestamp;
              });

    m_isValid = !m_bars.empty();
    return m_isValid;
}

size_t HistoricalData::size() const
{
    return m_bars.size();  // Return total number of bars loaded
}

const PriceBar& HistoricalData::getBar(size_t index) const
{
    return m_bars.at(index);
}

const std::vector<PriceBar>& HistoricalData::getAllBars() const
{
    return m_bars;  // Access a single bar by index
}

bool HistoricalData::isValid() const
{
    return m_isValid;  // Check if data was successfully loaded
}

std::time_t HistoricalData::parseDate(const std::string& dateStr) const
{
    // Parse date in format: YYYY-MM-DD
    std::tm tm = {};
    std::istringstream ss(dateStr);
    
    // Parse year, month, day
    char delimiter;
    ss >> tm.tm_year >> delimiter >> tm.tm_mon >> delimiter >> tm.tm_mday;
    
    // Adjust for tm structure expectations
    tm.tm_year -= 1900;  // tm_year is years since 1900
    tm.tm_mon -= 1;       // tm_mon is 0-11 (January = 0)
    tm.tm_hour = 12;      // Set to noon to avoid timezone issues
    tm.tm_min = 0;
    tm.tm_sec = 0;
    tm.tm_isdst = -1;     // Let mktime determine DST
    
    // Convert to time_t
    return std::mktime(&tm);
}

} // namespace core

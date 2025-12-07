#pragma once

#include <QWidget>
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QScatterSeries>
#include <QDateTimeAxis>
#include <QValueAxis>
#include <vector>
#include <string>

QT_BEGIN_NAMESPACE
namespace Ui { class ChartWidget; }
QT_END_NAMESPACE

// Forward declarations
namespace core {
    struct PriceBar;
    struct Trade;
}

/**
 * @brief Reusable chart widget for displaying financial time-series data
 * 
 * Supports displaying price data, equity curves, volume, and technical indicators.
 * The chart automatically scales to fit the data and provides interactive features.
 */
class ChartWidget : public QChartView {
    Q_OBJECT

public:
    enum class ChartType {
        Price,
        Equity,
        Volume,
        Indicator
    };

    explicit ChartWidget(QWidget *parent = nullptr);
    ~ChartWidget();

    /**
     * @brief Display price data (Close prices over time)
     * @param bars Vector of price bars with timestamp and OHLCV data
     * @param title Chart title to display
     */
    void displayPriceData(const std::vector<core::PriceBar>& bars, const QString& title = "Price History");

    /**
     * @brief Display equity curve (portfolio value over time)
     * @param equityData Vector of (timestamp, equity) pairs
     * @param title Chart title to display
     */
    void displayEquityCurve(const std::vector<std::pair<qint64, double>>& equityData, const QString& title = "Equity Curve");

    /**
     * @brief Display equity curve with buy/sell trade markers
     * @param equityData Vector of (timestamp, equity) pairs
     * @param trades Vector of trade data with timestamps and actions
     * @param title Chart title to display
     */
    void displayEquityCurveWithTrades(const std::vector<std::pair<qint64, double>>& equityData,
                                      const std::vector<core::Trade>& trades,
                                      const QString& title = "Equity Curve");

    /**
     * @brief Display generic time-series data
     * @param timeSeries Vector of (timestamp, value) pairs
     * @param title Chart title to display
     * @param seriesName Name for the data series in legend
     */
    void displayTimeSeries(const std::vector<std::pair<qint64, double>>& timeSeries, 
                          const QString& title = "Time Series", 
                          const QString& seriesName = "Value");

    /**
     * @brief Clear all data from the chart
     */
    void clearChart();

private:
    /**
     * @brief Configure axes based on data range
     */
    void configureAxes(qint64 minTimestamp, qint64 maxTimestamp, double minValue, double maxValue);

    /**
     * @brief Apply consistent styling to the chart
     */
    void applyChartStyling();

    QChart *m_chart;
    QDateTimeAxis *m_xAxis;
    QValueAxis *m_yAxis;
};

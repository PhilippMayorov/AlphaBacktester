#include "ChartWidget.h"
#include "../core/HistoricalData.h"
#include <QDateTime>
#include <QVBoxLayout>
#include <algorithm>
#include <limits>
#include <cmath>

ChartWidget::ChartWidget(QWidget *parent)
    : QChartView(parent)
    , m_chart(new QChart())
    , m_xAxis(new QDateTimeAxis())
    , m_yAxis(new QValueAxis())
{
    // Set up the chart
    setChart(m_chart);
    setRenderHint(QPainter::Antialiasing);

    // Add axes to the chart
    m_chart->addAxis(m_xAxis, Qt::AlignBottom);
    m_chart->addAxis(m_yAxis, Qt::AlignLeft);

    // Apply initial styling
    applyChartStyling();
}

ChartWidget::~ChartWidget()
{
    // Qt parent-child ownership handles cleanup
}

void ChartWidget::displayPriceData(const std::vector<core::PriceBar>& bars, const QString& title)
{
    clearChart();

    if (bars.empty()) {
        return;
    }

    // Create a line series for close prices
    QLineSeries *series = new QLineSeries();
    series->setName("Close Price");

    // Find min/max values for axis scaling
    double minPrice = std::numeric_limits<double>::max();
    double maxPrice = std::numeric_limits<double>::lowest();
    qint64 minTime = std::numeric_limits<qint64>::max();
    qint64 maxTime = std::numeric_limits<qint64>::lowest();

    // Add data points to the series
    for (const auto& bar : bars) {
        qint64 timestamp = static_cast<qint64>(bar.timestamp) * 1000; // Convert to milliseconds
        series->append(timestamp, bar.close);

        // Update min/max
        minPrice = std::min(minPrice, bar.close);
        maxPrice = std::max(maxPrice, bar.close);
        minTime = std::min(minTime, timestamp);
        maxTime = std::max(maxTime, timestamp);
    }

    // Add series to chart
    m_chart->addSeries(series);
    series->attachAxis(m_xAxis);
    series->attachAxis(m_yAxis);

    // Configure axes
    configureAxes(minTime, maxTime, minPrice, maxPrice);

    // Set title
    m_chart->setTitle(title);
}

void ChartWidget::displayEquityCurve(const std::vector<std::pair<qint64, double>>& equityData, const QString& title)
{
    displayTimeSeries(equityData, title, "Equity");
}

void ChartWidget::displayTimeSeries(const std::vector<std::pair<qint64, double>>& timeSeries, 
                                   const QString& title, 
                                   const QString& seriesName)
{
    clearChart();

    if (timeSeries.empty()) {
        return;
    }

    // Create a line series
    QLineSeries *series = new QLineSeries();
    series->setName(seriesName);

    // Find min/max values for axis scaling
    double minValue = std::numeric_limits<double>::max();
    double maxValue = std::numeric_limits<double>::lowest();
    qint64 minTime = std::numeric_limits<qint64>::max();
    qint64 maxTime = std::numeric_limits<qint64>::lowest();

    // Add data points to the series
    for (const auto& [timestamp, value] : timeSeries) {
        series->append(timestamp, value);

        // Update min/max
        minValue = std::min(minValue, value);
        maxValue = std::max(maxValue, value);
        minTime = std::min(minTime, timestamp);
        maxTime = std::max(maxTime, timestamp);
    }

    // Add series to chart
    m_chart->addSeries(series);
    series->attachAxis(m_xAxis);
    series->attachAxis(m_yAxis);

    // Configure axes
    configureAxes(minTime, maxTime, minValue, maxValue);

    // Set title
    m_chart->setTitle(title);
}

void ChartWidget::clearChart()
{
    // Remove all series from the chart
    m_chart->removeAllSeries();
}

void ChartWidget::configureAxes(qint64 minTimestamp, qint64 maxTimestamp, double minValue, double maxValue)
{
    // Configure X-axis (time)
    QDateTime minDate = QDateTime::fromMSecsSinceEpoch(minTimestamp);
    QDateTime maxDate = QDateTime::fromMSecsSinceEpoch(maxTimestamp);

    m_xAxis->setRange(minDate, maxDate);
    m_xAxis->setTitleText("Date");

    // Adaptive date format based on data range
    qint64 daysDiff = minDate.daysTo(maxDate);
    if (daysDiff > 365) {
        m_xAxis->setFormat("MMM yyyy");
    } else {
        m_xAxis->setFormat("MMM dd");
    }

    // Configure Y-axis (value) with 5% padding
    double range = maxValue - minValue;
    double padding = range * 0.05;
    m_yAxis->setRange(minValue - padding, maxValue + padding);
    m_yAxis->setTitleText("Value");
    m_yAxis->setLabelFormat("%.2f");
}

void ChartWidget::applyChartStyling()
{
    // Set chart theme
    m_chart->setTheme(QChart::ChartThemeLight);

    // Enable animations
    m_chart->setAnimationOptions(QChart::SeriesAnimations);

    // Legend at the bottom
    m_chart->legend()->setVisible(true);
    m_chart->legend()->setAlignment(Qt::AlignBottom);
}

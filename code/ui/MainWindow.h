#pragma once

#include <QMainWindow>
#include <memory>
#include <vector>
#include <utility>

class ChartWidget;

namespace core {
    class BacktestEngine;
    class TradingStrategy;
    class HistoricalData;
}

namespace report {
    class ReportGenerator;
}

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief Main application window for Backtest Trading Simulator
 * 
 * Qt-based GUI that interacts with core layer through signals/slots.
 * Contains controls for data loading, strategy selection, and backtest execution.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief Handle Load Data button click
     */
    void onLoadDataClicked();

    /**
     * @brief Handle Select Strategy button click
     */
    void onSelectStrategyClicked();

    /**
     * @brief Handle Run Backtest button click
     */
    void onRunBacktestClicked();

    /**
     * @brief Handle Export Results button click
     */
    void onExportResultsClicked();

    /**
     * @brief Update progress bar during backtest
     */
    void updateProgress();

private:
    Ui::MainWindow *ui;
    
    std::unique_ptr<core::BacktestEngine> m_backtestEngine;
    std::unique_ptr<report::ReportGenerator> m_reportGenerator;
    std::unique_ptr<core::TradingStrategy> m_selectedStrategy;
    std::unique_ptr<core::HistoricalData> m_historicalData;

    ChartWidget *m_priceChart;
    ChartWidget *m_equityChart;

    QString m_currentDataPath;
    QString m_currentStrategy;
    std::vector<std::pair<std::string, double>> m_strategyParameters;

    /**
     * @brief Initialize UI components and connections
     */
    void setupUI();

    /**
     * @brief Display backtest results in charts
     */
    void displayResults();

    /**
     * @brief Update status bar message
     */
    void setStatus(const QString& message);
    
    /**
     * @brief Display price chart from loaded data
     */
    void displayPriceChart();

    /**
     * @brief Display equity curve chart from backtest results
     */
    void displayEquityCurve();

private:
};

#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "StrategyParameterDialog.h"
#include "ChartWidget.h"
#include "../core/BacktestEngine.h"
#include "../core/Strategy.h"
#include "../core/StrategyFactory.h"
#include "../core/HistoricalData.h"
#include "../report/ReportGenerator.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QTimer>
#include <QDir>
#include <QFileInfo>
#include <QDateTime>
#include <QDebug>

// MainWindow Implementation
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_backtestEngine(std::make_unique<core::BacktestEngine>())
    , m_reportGenerator(std::make_unique<report::ReportGenerator>())
    , m_historicalData(std::make_unique<core::HistoricalData>())
    , m_priceChart(nullptr)
    , m_equityChart(nullptr)
{
    ui->setupUi(this);
    setupUI();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    // Set window title
    setWindowTitle("Backtest Trading Simulator");

    // Create chart widgets and embed them in the tab widget
    m_priceChart = new ChartWidget(this);
    m_equityChart = new ChartWidget(this);

    // Replace placeholder labels with actual chart widgets
    QVBoxLayout *priceLayout = qobject_cast<QVBoxLayout*>(ui->tabPriceChart->layout());
    if (priceLayout) {
        // Remove the placeholder label
        QLayoutItem *item = priceLayout->takeAt(0);
        if (item && item->widget()) {
            delete item->widget();
        }
        delete item;
        
        // Add the chart widget
        priceLayout->addWidget(m_priceChart);
    }

    QVBoxLayout *equityLayout = qobject_cast<QVBoxLayout*>(ui->tabEquityCurve->layout());
    if (equityLayout) {
        // Remove the placeholder label
        QLayoutItem *item = equityLayout->takeAt(0);
        if (item && item->widget()) {
            delete item->widget();
        }
        delete item;
        
        // Add the chart widget
        equityLayout->addWidget(m_equityChart);
    }

    // Connect button signals to slots
    connect(ui->btnLoadData, &QPushButton::clicked, this, &MainWindow::onLoadDataClicked);
    connect(ui->btnSelectStrategy, &QPushButton::clicked, this, &MainWindow::onSelectStrategyClicked);
    connect(ui->btnRunBacktest, &QPushButton::clicked, this, &MainWindow::onRunBacktestClicked);
    connect(ui->btnExportResults, &QPushButton::clicked, this, &MainWindow::onExportResultsClicked);

    // Initialize status bar
    setStatus("Ready");

    // Disable buttons until data is loaded
    ui->btnSelectStrategy->setEnabled(false);
    ui->btnRunBacktest->setEnabled(false);
    ui->btnExportResults->setEnabled(false);
}

// Slot Implementations
void MainWindow::onLoadDataClicked()
{
    // Construct path to project's data directory
    // Assumes executable is run from build directory, so go up one level to code/, then into data/
    QString projectDataPath = QDir::currentPath() + "/data";
    
    // Normalize the path (resolve ".." and make it clean)
    QDir dataDir(projectDataPath);
    QString normalizedPath = dataDir.absolutePath();
    
    // Debug: Print the path being used
    qDebug() << "Opening file dialog in directory:" << normalizedPath;
    
    // Open file dialog specifically for CSV files in the data directory
    QString filePath = QFileDialog::getOpenFileName(
        this,                                    // parent widget
        tr("Select Historical Data CSV File"),   // dialog title
        normalizedPath,                          // starting directory (project's data folder)
        tr("CSV Files (*.csv);;All Files (*.*)")  // file filters
    );

    if (!filePath.isEmpty()) {
        m_currentDataPath = filePath;
        
        // Extract just the filename for display
        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.fileName();
        
        // Debug: Print selected file
        qDebug() << "Selected file:" << fileName;
        qDebug() << "Full path:" << filePath;
        
        // Load historical data
        bool success = m_historicalData->loadFromCSV(filePath.toStdString());
        
        if (success && m_historicalData->isValid()) {
            setStatus("Data loaded: " + fileName);
            ui->btnSelectStrategy->setEnabled(true);
            
            // Automatically display price chart
            displayPriceChart();
            
            // Switch to the Price Chart tab
            ui->tabWidget->setCurrentIndex(0);
            
            QMessageBox::information(this, "Success", 
                QString("Historical data loaded successfully!\n\n"
                       "File: %1\n"
                       "Bars: %2\n\n"
                       "Price chart is now displayed in the 'Price Chart' tab.")
                       .arg(fileName)
                       .arg(m_historicalData->size()));
        } else {
            setStatus("Error loading data!");
            QMessageBox::critical(this, "Error", 
                "Failed to load or parse CSV file!\n\n"
                "Please ensure the file format is:\n"
                "Date,Open,High,Low,Close,Volume");
        }
    }
}

void MainWindow::onSelectStrategyClicked()
{
    // Get available strategies
    auto strategies = core::StrategyFactory::getAvailableStrategies();
    
    QStringList strategyList;
    for (const auto& strategy : strategies) {
        strategyList << QString::fromStdString(strategy);
    }

    bool ok;
    QString strategy = QInputDialog::getItem(
        this,
        "Select Strategy",
        "Choose a trading strategy:",
        strategyList,
        0,
        false,
        &ok
    );

    if (ok && !strategy.isEmpty()) {
        // Open parameter dialog for the selected strategy
        StrategyParameterDialog paramDialog(strategy, this);
        
        if (paramDialog.exec() == QDialog::Accepted) {
            // Get parameters from dialog
            m_strategyParameters = paramDialog.getParameters();
            
            // Create strategy instance with parameters
            m_selectedStrategy = core::StrategyFactory::createStrategy(strategy.toStdString());
            
            if (m_selectedStrategy) {
                // Apply user-configured parameters
                m_selectedStrategy->setParameters(m_strategyParameters);
                
                // Store strategy name
                m_currentStrategy = strategy;
                
                // Update UI state
                setStatus(QString("Strategy configured: %1").arg(QString::fromStdString(m_selectedStrategy->getName())));
                ui->btnRunBacktest->setEnabled(true);
                
                // Build parameter summary for user feedback
                QString paramSummary = "Strategy: " + strategy + "\n\nParameters:\n";
                for (const auto& [name, value] : m_strategyParameters) {
                    paramSummary += QString::fromStdString(name) + ": " + QString::number(value) + "\n";
                }
                
                if (m_strategyParameters.empty()) {
                    paramSummary += "(No configurable parameters)";
                }
                
                QMessageBox::information(this, "Strategy Configured", paramSummary);
            } else {
                QMessageBox::critical(this, "Error", 
                    "Failed to create strategy instance!");
            }
        }
    }
}

void MainWindow::onRunBacktestClicked()
{
    if (m_currentDataPath.isEmpty() || m_currentStrategy.isEmpty()) {
        QMessageBox::warning(this, "Error", 
            "Please load data and select a strategy first!");
        return;
    }

    if (!m_selectedStrategy) {
        QMessageBox::warning(this, "Error", 
            "Strategy not properly configured!");
        return;
    }

    // Read starting equity from UI (with validation)
    double startingEquity = ui->spinStartingEquity->value();
    
    // Additional validation: ensure positive value (spinbox should handle this, but double-check)
    if (startingEquity <= 0.0) {
        QMessageBox::warning(this, "Invalid Input",
            "Starting equity must be greater than zero.\n"
            "Using default value of $10,000.");
        startingEquity = 10000.0;
        ui->spinStartingEquity->setValue(startingEquity);
    }

    setStatus("Running backtest...");
    ui->btnRunBacktest->setEnabled(false);

    // Initialize backtest engine with pre-configured strategy
    // Transfer ownership of the strategy to the engine
    m_backtestEngine->initialize(
        m_currentDataPath.toStdString(),
        std::move(m_selectedStrategy),  // ← Transfer ownership of configured strategy
        startingEquity
    );

    // Note: m_selectedStrategy is now nullptr after move
    // The strategy with user parameters is now owned by the engine
    
    // Run backtest
    bool success = m_backtestEngine->run();

    if (success) {
        setStatus("Backtest completed successfully!");
        displayResults();
        ui->btnExportResults->setEnabled(true);
        
        QMessageBox::information(this, "Success", 
            QString("Backtest completed with starting equity: $%1")
                .arg(startingEquity, 0, 'f', 2));
    } else {
        setStatus("Backtest failed!");
        QMessageBox::critical(this, "Error", "Backtest failed to complete!");
    }

    ui->btnRunBacktest->setEnabled(true);
}

void MainWindow::onExportResultsClicked()
{
    if (!m_backtestEngine) {
        QMessageBox::warning(this, "Error", 
            "No backtest results to export. Please run a backtest first!");
        return;
    }

    const auto& trades = m_backtestEngine->getTrades();
    if (trades.empty()) {
        QMessageBox::warning(this, "No Trades", 
            "No trades were executed during the backtest. Nothing to export.");
        return;
    }

    // Let user choose export directory
    QString dirPath = QFileDialog::getExistingDirectory(
        this,
        "Select Export Directory",
        QDir::homePath() + "/Desktop",
        QFileDialog::ShowDirsOnly
    );

    if (dirPath.isEmpty()) {
        return;  // User cancelled
    }

    // Create timestamp for folder name
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString strategyName = m_currentStrategy.replace(" ", "_");
    
    // Create strategy-specific folder
    QString strategyFolder = dirPath + "/" + strategyName + "_" + timestamp;
    QDir dir;
    if (!dir.mkpath(strategyFolder)) {
        QMessageBox::critical(this, "Error", 
            "Failed to create export folder. Please check directory permissions.");
        return;
    }

    // Export trades to CSV inside the strategy folder
    QString tradesPath = strategyFolder + "/trades.csv";
    bool tradesExported = m_reportGenerator->exportTrades(
        trades, 
        tradesPath.toStdString()
    );

    // Export equity curve to CSV inside the strategy folder
    QString equityPath = strategyFolder + "/equity_curve.csv";
    auto equityData = m_backtestEngine->getEquityCurveData();
    
    // Convert to time_t format for export
    std::vector<std::pair<std::time_t, double>> equityWithTime;
    for (const auto& [msTimestamp, equity] : equityData) {
        std::time_t timestamp = static_cast<std::time_t>(msTimestamp / 1000);
        equityWithTime.push_back({timestamp, equity});
    }
    
    bool equityExported = m_reportGenerator->exportEquityCurveWithTime(
        equityWithTime,
        equityPath.toStdString()
    );

    // Export detailed summary inside the strategy folder
    QString summaryPath = strategyFolder + "/summary.txt";
    bool summaryExported = m_reportGenerator->exportDetailedSummary(
        trades,
        m_backtestEngine->getStartingEquity(),
        m_backtestEngine->getEndingEquity(),
        summaryPath.toStdString()
    );

    // Report results to user
    if (tradesExported && equityExported && summaryExported) {
        setStatus("Results exported to: " + strategyFolder);
        
        QString message = "Successfully exported to folder:\n\n";
        message += QFileInfo(strategyFolder).fileName() + "/\n\n";
        message += "Files created:\n";
        message += "• trades.csv\n";
        message += "• equity_curve.csv\n";
        message += "• summary.txt\n\n";
        message += "Location: " + dirPath;
        
        QMessageBox::information(this, "Export Successful", message);
    } else {
        setStatus("Export failed!");
        QMessageBox::critical(this, "Export Error", 
            "Failed to export some files. Please check directory permissions.");
    }
}

void MainWindow::updateProgress()
{
    // Update progress bar based on engine progress
    double progress = m_backtestEngine->getProgress();
    ui->progressBar->setValue(static_cast<int>(progress * 100));
}

void MainWindow::displayResults()
{
    if (!m_backtestEngine) {
        return;
    }
    
    setStatus("Displaying backtest results...");
    
    // Get results from backtest engine
    const auto& trades = m_backtestEngine->getTrades();
    double startingEquity = m_backtestEngine->getStartingEquity();
    double endingEquity = m_backtestEngine->getEndingEquity();
    double totalReturn = m_backtestEngine->getTotalReturn();
    int tradeCount = static_cast<int>(trades.size());
    
    // Build HTML report for performance metrics
    QString html;
    html += "<!DOCTYPE HTML>";
    html += "<html><head><style>";
    html += "body { font-family: Arial, sans-serif; margin: 10px; }";
    html += "h2 { color: white; border-bottom: 2px solid #3498db; padding-bottom: 5px; }";
    html += "h3 { color: white; margin-top: 20px; }";
    html += ".summary { background-color: #ecf0f1; padding: 15px; border-radius: 5px; margin: 10px 0; }";
    html += ".metric { margin: 8px 0; }";
    html += ".label { font-weight: bold; color: #2c3e50; }";
    html += ".value { color: #27ae60; font-weight: bold; }";
    html += ".negative { color: #e74c3c; }";
    html += "table { width: 100%; border-collapse: collapse; margin-top: 10px; }";
    html += "th { background-color: #3498db; color: white; padding: 10px; text-align: left; }";
    html += "td { padding: 8px; border-bottom: 1px solid #bdc3c7; }";
    html += "tr:nth-child(even) { background-color: #f9f9f9; }";
    html += ".buy { color: #27ae60; font-weight: bold; }";
    html += ".sell { color: #e74c3c; font-weight: bold; }";
    html += "</style></head><body>";
    
    // Summary Section
    html += "<h2>Backtest Performance Summary</h2>";
    html += "<div class='summary'>";
    html += QString("<div class='metric'><span class='label'>Starting Equity:</span> <span class='value'>$%1</span></div>")
                .arg(startingEquity, 0, 'f', 2);
    html += QString("<div class='metric'><span class='label'>Ending Equity:</span> <span class='value%1'>$%2</span></div>")
                .arg(endingEquity < startingEquity ? " negative" : "")
                .arg(endingEquity, 0, 'f', 2);
    html += QString("<div class='metric'><span class='label'>Total Return:</span> <span class='value%1'>%2%</span></div>")
                .arg(totalReturn < 0 ? " negative" : "")
                .arg(totalReturn, 0, 'f', 2);
    html += QString("<div class='metric'><span class='label'>Number of Trades:</span> <span class='value'>%1</span></div>")
                .arg(tradeCount);
    html += "</div>";
    
    // Trade History Section
    if (tradeCount > 0) {
        html += "<h3>Trade History</h3>";
        html += "<table>";
        html += "<tr><th>Timestamp</th><th>Action</th><th>Quantity</th><th>Price</th><th>Cash</th><th>Equity</th><th>Cumulative P&L</th><th>Trade P&L</th></tr>";
        
        double previousPnL = 0.0;  // Track P&L from previous trade
        
        for (size_t i = 0; i < trades.size(); ++i) {
            const auto& trade = trades[i];
            
            // Format timestamp
            QDateTime dt = QDateTime::fromSecsSinceEpoch(trade.timestamp);
            QString timeStr = dt.toString("yyyy-MM-dd hh:mm");
            
            // Format action with color
            QString actionClass = (trade.action == "BUY") ? "buy" : "sell";
            
            // Calculate individual trade P&L (change from previous trade)
            double tradePnL = trade.pnl - previousPnL;
            previousPnL = trade.pnl;
            
            html += "<tr>";
            html += QString("<td>%1</td>").arg(timeStr);
            html += QString("<td class='%1'>%2</td>").arg(actionClass).arg(QString::fromStdString(trade.action));
            html += QString("<td>%1</td>").arg(trade.quantity);
            html += QString("<td>$%1</td>").arg(trade.price, 0, 'f', 2);
            html += QString("<td>$%1</td>").arg(trade.cash, 0, 'f', 2);
            html += QString("<td>$%1</td>").arg(trade.equity, 0, 'f', 2);
            html += QString("<td class='%1'>$%2</td>")
                        .arg(trade.pnl < 0 ? "negative" : "")
                        .arg(trade.pnl, 0, 'f', 2);
            html += QString("<td class='%1'>$%2</td>")
                        .arg(tradePnL < 0 ? "negative" : "")
                        .arg(tradePnL, 0, 'f', 2);
            html += "</tr>";
        }
        
        html += "</table>";
        
        // Overall P&L Summary at the bottom
        double overallPnL = endingEquity - startingEquity;
        html += "<div style='margin-top: 20px; padding: 15px; background-color: #ecf0f1; border-radius: 5px;'>";
        html += "<h3 style='margin-top: 0;' class='label'>Overall Summary</h3>";
        html += QString("<div class='metric'><span class='label'>Total Profit/Loss:</span> <span class='value%1'>$%2</span></div>")
                    .arg(overallPnL < 0 ? " negative" : "")
                    .arg(overallPnL, 0, 'f', 2);
        html += QString("<div class='metric'><span class='label'>Return on Investment:</span> <span class='value%1'>%2%</span></div>")
                    .arg(totalReturn < 0 ? " negative" : "")
                    .arg(totalReturn, 0, 'f', 2);
        html += "</div>";
    } else {
        html += "<h3>Trade History</h3>";
        html += "<p><i>No trades were executed during this backtest period.</i></p>";
        html += "<p>This could mean:</p>";
        html += "<ul>";
        html += "<li>The strategy did not generate any buy/sell signals</li>";
        html += "<li>Insufficient data for the strategy's parameters (e.g., moving average windows too large)</li>";
        html += "<li>Insufficient capital to execute trades</li>";
        html += "</ul>";
    }
    
    html += "</body></html>";
    
    // Display in the Performance Metrics tab
    ui->txtPerformanceMetrics->setHtml(html);
    
    // Display equity curve chart
    displayEquityCurve();
    
    // Switch to Performance Metrics tab
    ui->tabWidget->setCurrentIndex(2);  // Index 2 is Performance Metrics tab
}

void MainWindow::displayPriceChart()
{
    if (!m_historicalData || !m_historicalData->isValid()) {
        return;
    }

    // Get the filename for chart title
    QFileInfo fileInfo(m_currentDataPath);
    QString title = QString("Price History - %1").arg(fileInfo.baseName());

    // Display the price data in the chart
    m_priceChart->displayPriceData(m_historicalData->getAllBars(), title);
}

void MainWindow::displayEquityCurve()
{
    if (!m_backtestEngine) {
        return;
    }

    // Get equity curve data from backtest engine
    auto equityDataRaw = m_backtestEngine->getEquityCurveData();
    
    if (equityDataRaw.empty()) {
        return;
    }

    // Convert to Qt types
    std::vector<std::pair<qint64, double>> equityData;
    equityData.reserve(equityDataRaw.size());
    for (const auto& [timestamp, equity] : equityDataRaw) {
        equityData.push_back(std::make_pair(static_cast<qint64>(timestamp), equity));
    }

    // Get trade data for buy/sell markers
    const auto& trades = m_backtestEngine->getTrades();

    // Build chart title with strategy info
    QString title = QString("Equity Curve - %1").arg(m_currentStrategy);
    
    // Display the equity curve with trade markers
    m_equityChart->displayEquityCurveWithTrades(equityData, trades, title);
}

void MainWindow::setStatus(const QString& message)
{
    // Update the status bar text
    statusBar()->showMessage(message);
}

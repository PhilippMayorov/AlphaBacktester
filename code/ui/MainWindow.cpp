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

    setStatus("Running backtest...");
    ui->btnRunBacktest->setEnabled(false);

    // Initialize backtest engine
    m_backtestEngine->initialize(
        m_currentDataPath.toStdString(),
        m_currentStrategy.toStdString(),
        10000.0 // Initial cash
    );

    // Note: The strategy in the engine should use the parameters
    // that were configured via the dialog (stored in m_selectedStrategy)
    
    // Run backtest
    bool success = m_backtestEngine->run();

    if (success) {
        setStatus("Backtest completed successfully!");
        displayResults();
        ui->btnExportResults->setEnabled(true);
        
        QMessageBox::information(this, "Success", "Backtest completed!");
    } else {
        setStatus("Backtest failed!");
        QMessageBox::critical(this, "Error", "Backtest failed to complete!");
    }

    ui->btnRunBacktest->setEnabled(true);
}

void MainWindow::onExportResultsClicked()
{
     // Let user choose export directory
    QString dirPath = QFileDialog::getExistingDirectory(
        this,
        "Select Export Directory",
        "",
        QFileDialog::ShowDirsOnly
    );

    if (!dirPath.isEmpty()) {
        // TODO: Export equity curve and performance summary
        setStatus("Results exported to: " + dirPath);
        QMessageBox::information(this, "Success", 
            "Results exported successfully!");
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
    // TODO: Display equity curve in chartView
    // TODO: Display performance metrics in results panel
    
    setStatus("Displaying backtest results...");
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

void MainWindow::setStatus(const QString& message)
{
    // Update the status bar text
    statusBar()->showMessage(message);
}

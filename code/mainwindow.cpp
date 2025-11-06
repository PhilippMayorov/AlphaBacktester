#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "./core/BacktestEngine.h"
#include "./core/StrategyFactory.h"
#include "./report/ReportGenerator.h"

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
    QString projectDataPath = QDir::currentPath() + "/../data";
    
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
        
        setStatus("Data loaded: " + fileName);
        ui->btnSelectStrategy->setEnabled(true);
        
        QMessageBox::information(this, "Success", 
            "Historical data loaded successfully!\n\nFile: " + fileName);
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
        m_currentStrategy = strategy;
        setStatus("Strategy selected: " + strategy);
        ui->btnRunBacktest->setEnabled(true);
        
        QMessageBox::information(this, "Success", 
            "Strategy '" + strategy + "' selected!");
    }
}

void MainWindow::onRunBacktestClicked()
{
    if (m_currentDataPath.isEmpty() || m_currentStrategy.isEmpty()) {
        QMessageBox::warning(this, "Error", 
            "Please load data and select a strategy first!");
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

void MainWindow::setStatus(const QString& message)
{
    // Update the status bar text
    statusBar()->showMessage(message);
}

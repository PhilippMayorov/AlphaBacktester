# Backtest Trading Simulator (C++/Qt)

A desktop backtesting platform built for quant-style workflow: load historical OHLCV data, run systematic strategies, simulate execution/portfolio accounting, and review results via charts and trade history. The project is structured with a clean core/report/UI split so strategies and analytics can evolve without UI rewrites.

## Front UI

![Equity Curve View](../cs3307%20Demo%20pics/Screenshot%202025-12-18%20at%207.17.11%E2%80%AFPM.png)

Equity curve from the Moving Average strategy, with BUY (green) and SELL (red) markers plotted against portfolio value over time.

## Goals (Quant-Facing)

- Provide a repeatable backtest loop from signal generation to portfolio PnL.
- Visualize price and equity dynamics to inspect regime behavior and drawdowns.
- Export audit-friendly outputs (trades, equity curve, summary).
- Keep strategy research extensible via a Strategy + Factory pattern.

## What It Does

- **Load historical data** from CSV (Date, Open, High, Low, Close, Volume).
- **Run a strategy** through a full backtest loop (signal -> execution -> portfolio).
- **Track trades and equity** and compute basic performance metrics.
- **Visualize results** via price chart, equity curve, and trade history table.
- **Export results**: equity curve CSV, trade list CSV, and summary reports.

## Strategy & Research Layer

- **TradingStrategy interface** with pluggable implementations.
- **Moving Average Strategy** (implemented): crossover-based BUY/SELL signals.
- **Buy and Hold** baseline.
- **Mean Reversion** and **Momentum** placeholders for future research.
- **Factory + Registry pattern** for clean extensibility without `if/else` chains.
- **Parameter presets** via a singleton `ParameterManager` (save/load presets).

## Results & Metrics

The UI displays a performance summary and trade history table. The report layer computes:

- Total return
- Sharpe ratio (risk-free = 0, annualized with $\sqrt{252}$)
- Max drawdown
- Final equity

Exports include:

- Equity curve (CSV)
- Trade history (CSV)
- Summary text report
- Detailed summary with per-trade lines

## How To Run (macOS)

### Prerequisites

- CMake 3.19+
- C++17 toolchain (Apple Clang)
- Qt 6 (Core, Widgets, Charts)

### Build

```bash
cd code
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
```

### Launch

```bash
open build/BacktestTradingSimulator.app
```

If you prefer the CLI binary:

```bash
./build/BacktestTradingSimulator.app/Contents/MacOS/BacktestTradingSimulator
```

### Run a Backtest (UI)

1. Click **Load Data** and choose a CSV (try `code/data/sample_data_Up.csv` or `code/data/sample_data_Down.csv`).
2. Click **Select Strategy** and set parameters (e.g., short/long windows for Moving Average).
3. Click **Run Backtest** to generate trades + equity curve.
4. Click **Export Results** to save CSV/TXT outputs.

## Tests

Tests are built with GoogleTest and cover core components (`Portfolio`, `BacktestEngine`).

```bash
cd code/build
./tests/portfolio_tests
./tests/backtest_engine_tests
```

The current suite reports **48/50 passing** with two validation edge cases in `Portfolio::buy()` (zero shares and negative price) noted by tests.

## Demo Screenshots

![Equity Curve View](cs3307%20Demo%20pics/Screenshot%202025-12-18%20at%207.17.11%E2%80%AFPM.png)

Equity curve from the Moving Average strategy, with BUY (green) and SELL (red) markers plotted against portfolio value over time.

![Performance Metrics View](cs3307%20Demo%20pics/Screenshot%202025-12-18%20at%207.17.22%E2%80%AFPM.png)

Performance summary and trade history table, showing starting/ending equity, total return, and per-trade PnL.

![Price Chart View](cs3307%20Demo%20pics/Screenshot%202025-12-18%20at%207.17.53%E2%80%AFPM.png)

Raw close-price time series for the loaded dataset, used as the input to strategy signals.

## Repository Structure

- `code/` - C++ source, UI, core, report, and tests
- `code/core/` - Backtest engine, portfolio, strategies, execution simulator
- `code/ui/` - Qt UI, charts, dialogs
- `code/report/` - Metrics and export logic
- `code/data/` - Sample CSV datasets
- `report/` - Design/report assets (if applicable)

## Demo Video

https://youtu.be/OxLGlAWSnPQ

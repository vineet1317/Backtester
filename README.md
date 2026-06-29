# Algorithmic Trading Backtester

> A C++ engine that reads historical OHLCV stock data, runs mathematical trading strategies, and outputs production-grade performance metrics.

Built to demonstrate **object-oriented C++**, **financial mathematics**, and **large-dataset processing** — targeting fintech and quantitative finance roles.

---

## Features

- **Multiple Strategies** — SMA Crossover and RSI Mean-Reversion, extensible via abstract `Strategy` base class
- **Technical Indicators** — SMA (sliding-window O(n)), EMA, RSI (Wilder's smoothing)
- **Full Performance Report** — Total Return, Buy & Hold baseline, Alpha, Max Drawdown, Sharpe Ratio, Win Rate
- **Trade Export** — All completed trades written to CSV for post-analysis
- **Real Data Support** — Compatible with Yahoo Finance CSV format
- **Synthetic Data Generator** — Python script using Geometric Brownian Motion

---

## Project Structure

```
trading-backtester/
├── include/
│   ├── DataTypes.h      # OHLCV and Trade structs
│   ├── DataLoader.h     # CSV parser interface
│   ├── Indicators.h     # SMA, EMA, RSI
│   ├── Strategy.h       # Abstract Strategy + SMA/RSI implementations
│   ├── Portfolio.h      # Capital management + all metric calculations
│   └── Backtester.h     # Simulation orchestration
├── src/                 # .cpp implementations
├── data/
│   └── generate_data.py # Synthetic OHLCV generator (GBM model)
├── results/             # Trade CSVs written here at runtime
├── CMakeLists.txt
├── Makefile
└── COMPLETE_GUIDE.md    # Full theory, code walkthrough, interview Q&A
```

---

## Quick Start

### 1. Generate Synthetic Data

```bash
python3 data/generate_data.py            # 500 days, ~$150 start price
# or: python3 data/generate_data.py data/stock_data.csv 700 200
```

### 2. Build

```bash
# Option A — Makefile (simple)
make

# Option B — CMake (professional)
mkdir build && cd build
cmake ..
make
cd ..
cp build/backtester .
```

### 3. Run

```bash
./backtester                            # default: data/stock_data.csv, $10,000
./backtester data/AAPL.csv 50000       # custom file and capital
```

---

## Sample Output

```
  ════════════════════════════════════════════════════
    SMA Crossover (10/30)
  ════════════════════════════════════════════════════
  BUY on Golden Cross (SMA10 crosses above SMA30). SELL on Death Cross.
  Period : 2022-01-03  →  2024-01-12  (500 trading days)

  [BUY]  2022-02-14  |  Price: $148.23  |  Qty: 67  |  Cost: $9931.41
  [SELL] 2022-03-30  |  Price: $155.60  |  Qty: 67  |  P&L: +$494.29 (+3.33%)

  ┌──────────────────────────────────────────────────┐
  │              BACKTEST RESULTS SUMMARY             │
  ├──────────────────────────────────────────────────┤
  │  Strategy    : SMA Crossover (10/30)              │
  ├──────────────────────────────────────────────────┤
  │  Initial Capital   :                  $10000.00  │
  │  Final Value       :                  $12456.78  │
  ├──────────────────────────────────────────────────┤
  │  Total Return    :                      +24.57%  │
  │  Buy & Hold      :                      +18.32%  │
  │  Outperformance  :                       +6.25%  │
  ├──────────────────────────────────────────────────┤
  │  Max Drawdown    :                       -8.23%  │
  │  Sharpe Ratio    :                          1.45 │
  │  Total Trades    :                            12 │
  │  Win Rate        :                       58.33%  │
  └──────────────────────────────────────────────────┘
```

---

## Using Real Data (Yahoo Finance)

1. Go to [finance.yahoo.com](https://finance.yahoo.com)
2. Search for any ticker (AAPL, RELIANCE.NS, etc.)
3. Click **Historical Data** → **Download**
4. Run: `./backtester ~/Downloads/AAPL.csv`

---

## Adding a New Strategy

Inherit from `Strategy`, implement 3 methods, add to `main.cpp`:

```cpp
// include/Strategy.h
class MyStrategy : public Strategy {
public:
    std::vector<Signal> generateSignals(const std::vector<OHLCV>& data) override;
    std::string getName()        const override { return "My Strategy"; }
    std::string getDescription() const override { return "..."; }
};
```

---

## Metrics Explained

| Metric | Formula | What It Tells You |
|---|---|---|
| Total Return | (Final - Initial) / Initial × 100 | Absolute performance |
| Buy & Hold | (Last Close - First Close) / First Close × 100 | Passive benchmark |
| Outperformance | Strategy Return - Buy & Hold | Added value over passive |
| Max Drawdown | Max peak-to-trough decline | Worst-case loss experienced |
| Sharpe Ratio | (μ / σ) × √252 | Return per unit of risk |
| Win Rate | Winning Trades / Total Trades × 100 | Trade success rate |

---

## Tech Stack

- **C++17** — `unique_ptr`, `filesystem`, structured bindings
- **Pure STL** — no external dependencies
- **Python 3** — data generation only
- **Build** — CMake (primary) + Makefile (convenience)

---

## Potential Improvements

- [ ] Transaction costs (commission per trade)
- [ ] Stop-loss and take-profit orders
- [ ] MACD and Bollinger Bands indicators
- [ ] Walk-forward validation (avoid overfitting)
- [ ] Multi-asset portfolio support
- [ ] Kelly criterion position sizing
- [ ] Live paper trading via Alpaca Markets API

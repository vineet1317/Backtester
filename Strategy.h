#pragma once
#include "DataTypes.h"
#include <vector>
#include <string>

enum class Signal { BUY, SELL, HOLD };

// ─────────────────────────────────────────────────────────────────────────────
// Abstract base — every strategy must implement these three methods.
// To add a new strategy: inherit from Strategy, implement generateSignals(),
// getName(), and getDescription(), then register it in main.cpp.
// ─────────────────────────────────────────────────────────────────────────────
class Strategy {
public:
    virtual ~Strategy() = default;

    // Given the full price history, return one Signal per day.
    virtual std::vector<Signal> generateSignals(const std::vector<OHLCV>& data) = 0;

    virtual std::string getName()        const = 0;
    virtual std::string getDescription() const = 0;
};

// ─────────────────────────────────────────────────────────────────────────────
// SMA Crossover (Golden Cross / Death Cross)
//   BUY  when short SMA crosses *above* long SMA  → Golden Cross
//   SELL when short SMA crosses *below* long SMA  → Death Cross
// ─────────────────────────────────────────────────────────────────────────────
class SMACrossover : public Strategy {
    int shortP, longP;
public:
    explicit SMACrossover(int shortPeriod = 10, int longPeriod = 30);

    std::vector<Signal> generateSignals(const std::vector<OHLCV>& data) override;
    std::string getName()        const override;
    std::string getDescription() const override;
};

// ─────────────────────────────────────────────────────────────────────────────
// RSI Mean-Reversion
//   BUY  when RSI exits oversold  zone (rises back above `oversold`)
//   SELL when RSI exits overbought zone (drops back below `overbought`)
// ─────────────────────────────────────────────────────────────────────────────
class RSIStrategy : public Strategy {
    int    period;
    double oversold;
    double overbought;
public:
    explicit RSIStrategy(int period = 14, double oversold = 30.0, double overbought = 70.0);

    std::vector<Signal> generateSignals(const std::vector<OHLCV>& data) override;
    std::string getName()        const override;
    std::string getDescription() const override;
};

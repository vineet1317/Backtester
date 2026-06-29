#pragma once
#include "DataTypes.h"
#include <vector>

// Tracks capital, open positions, and computes all performance metrics.
// The Backtester calls executeBuy/Sell each day and recordDailyValue
// to build the equity curve that the metric functions use.
class Portfolio {
    double      initialCash;
    double      cash;
    int         position;       // shares currently held
    double      avgBuyPrice;    // price per share of the open position
    std::string lastBuyDate;

    std::vector<Trade>  trades;       // every completed (buy→sell) pair
    std::vector<double> equityCurve;  // portfolio value at close of each day

public:
    explicit Portfolio(double initialCash);

    // Returns false and does nothing if the action is not possible
    // (e.g. BUY when already in a position, SELL when flat)
    bool executeBuy (const OHLCV& bar);
    bool executeSell(const OHLCV& bar);

    // Force-sell any open position at end of backtest
    void closePosition(const OHLCV& lastBar);

    // Snapshot current portfolio value; call once per day after trade execution
    void   recordDailyValue(double closePrice);
    double currentValue    (double closePrice) const;

    // ── Performance Metrics ──────────────────────────────────────────────────
    double getInitialCash() const;
    double getFinalValue()  const;

    // (Final - Initial) / Initial × 100
    double getTotalReturn() const;

    // Largest peak-to-trough decline in the equity curve (%)
    double getMaxDrawdown() const;

    // Annualised Sharpe ratio (risk-free rate assumed = 0)
    // = (mean daily return / std-dev daily return) × √252
    double getSharpeRatio() const;

    // % of completed trades with positive P&L
    double getWinRate() const;

    int getTotalTrades() const;
    const std::vector<Trade>& getTrades() const;
};

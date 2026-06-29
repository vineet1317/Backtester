#include "Portfolio.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <numeric>
#include <algorithm>

Portfolio::Portfolio(double cash)
    : initialCash(cash), cash(cash), position(0), avgBuyPrice(0.0) {}

// ─── Trade Execution ─────────────────────────────────────────────────────────

bool Portfolio::executeBuy(const OHLCV& bar) {
    if (position > 0 || cash < bar.close) return false; // already long, or broke

    int qty = static_cast<int>(cash / bar.close);  // buy as many shares as cash allows
    if (qty == 0) return false;

    double cost = qty * bar.close;
    cash        -= cost;
    position    = qty;
    avgBuyPrice = bar.close;
    lastBuyDate = bar.date;

    std::cout << std::fixed << std::setprecision(2)
              << "  [BUY]  " << bar.date
              << "  |  Price: $" << bar.close
              << "  |  Qty: "    << qty
              << "  |  Cost: $"  << cost << "\n";
    return true;
}

bool Portfolio::executeSell(const OHLCV& bar) {
    if (position <= 0) return false; // nothing to sell

    double proceeds = position * bar.close;
    double costBasis = position * avgBuyPrice;
    double pnl      = proceeds - costBasis;
    double retPct   = (pnl / costBasis) * 100.0;

    trades.push_back({lastBuyDate, bar.date,
                      avgBuyPrice, bar.close,
                      position, pnl, retPct});
    cash += proceeds;

    std::cout << std::fixed << std::setprecision(2)
              << "  [SELL] " << bar.date
              << "  |  Price: $" << bar.close
              << "  |  Qty: "    << position
              << "  |  P&L: "   << (pnl >= 0 ? "+" : "") << "$" << pnl
              << " ("           << (retPct >= 0 ? "+" : "") << retPct << "%)\n";

    position    = 0;
    avgBuyPrice = 0.0;
    return true;
}

void Portfolio::closePosition(const OHLCV& lastBar) {
    if (position > 0) {
        std::cout << "  [INFO] Closing open position at backtest end.\n";
        executeSell(lastBar);
    }
}

// ─── Equity Curve ────────────────────────────────────────────────────────────

void Portfolio::recordDailyValue(double closePrice) {
    equityCurve.push_back(currentValue(closePrice));
}

double Portfolio::currentValue(double closePrice) const {
    return cash + position * closePrice;
}

// ─── Metrics ─────────────────────────────────────────────────────────────────

double Portfolio::getInitialCash() const { return initialCash; }

double Portfolio::getFinalValue() const {
    return equityCurve.empty() ? cash : equityCurve.back();
}

double Portfolio::getTotalReturn() const {
    return (getFinalValue() - initialCash) / initialCash * 100.0;
}

double Portfolio::getMaxDrawdown() const {
    if (equityCurve.empty()) return 0.0;
    double peak = equityCurve[0], maxDD = 0.0;
    for (double v : equityCurve) {
        if (v > peak) peak = v;
        double dd = (peak - v) / peak * 100.0;
        if (dd > maxDD) maxDD = dd;
    }
    return maxDD;
}

// Annualised Sharpe = (mean daily return / std-dev daily return) × √252
double Portfolio::getSharpeRatio() const {
    if (equityCurve.size() < 2) return 0.0;

    std::vector<double> dailyRet;
    dailyRet.reserve(equityCurve.size() - 1);
    for (size_t i = 1; i < equityCurve.size(); ++i)
        dailyRet.push_back((equityCurve[i] - equityCurve[i-1]) / equityCurve[i-1]);

    double mean = std::accumulate(dailyRet.begin(), dailyRet.end(), 0.0) / dailyRet.size();

    double var = 0.0;
    for (double r : dailyRet) var += (r - mean) * (r - mean);
    var /= dailyRet.size();

    double stddev = std::sqrt(var);
    if (stddev < 1e-10) return 0.0;

    return (mean / stddev) * std::sqrt(252.0);
}

double Portfolio::getWinRate() const {
    if (trades.empty()) return 0.0;
    int wins = 0;
    for (const auto& t : trades) if (t.pnl > 0) ++wins;
    return 100.0 * wins / trades.size();
}

int Portfolio::getTotalTrades() const { return (int)trades.size(); }

const std::vector<Trade>& Portfolio::getTrades() const { return trades; }

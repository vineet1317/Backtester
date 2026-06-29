#include "Backtester.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

Backtester::Backtester(const std::vector<OHLCV>& data,
                       std::unique_ptr<Strategy>  strat,
                       double                     capital)
    : data(data), strategy(std::move(strat)), portfolio(capital) {}

// ─── Simulation loop ─────────────────────────────────────────────────────────

void Backtester::run() {
    auto signals = strategy->generateSignals(data);

    std::cout << "\n  ════════════════════════════════════════════════════\n";
    std::cout << "    " << strategy->getName() << "\n";
    std::cout << "  ════════════════════════════════════════════════════\n";
    std::cout << "  " << strategy->getDescription() << "\n";
    std::cout << "  Period : " << data.front().date
              << "  to  "     << data.back().date
              << "  (" << data.size() << " trading days)\n\n";

    for (int i = 0; i < (int)data.size(); ++i) {
        const OHLCV& bar = data[i];
        if      (signals[i] == Signal::BUY)  portfolio.executeBuy(bar);
        else if (signals[i] == Signal::SELL) portfolio.executeSell(bar);
        portfolio.recordDailyValue(bar.close);
    }

    portfolio.closePosition(data.back());
}

// ─── Results reporting ───────────────────────────────────────────────────────

void Backtester::printResults() const {
    double bnh   = (data.back().close - data.front().close) / data.front().close * 100.0;
    double alpha = portfolio.getTotalReturn() - bnh;

    // Build each value as a complete string first, then align with setw.
    // This avoids the sign character or '$' breaking column width.
    auto money = [](double v) {
        std::ostringstream o;
        o << std::fixed << std::setprecision(2) << "$" << v;
        return o.str();
    };
    auto pct = [](double v) {
        std::ostringstream o;
        o << std::fixed << std::setprecision(2)
          << (v >= 0 ? "+" : "") << v << "%";
        return o.str();
    };
    auto flt = [](double v) {
        std::ostringstream o;
        o << std::fixed << std::setprecision(2) << v;
        return o.str();
    };

    const int LW = 20, VW = 22;
    const std::string HR(LW + VW + 6, '-');

    auto row = [&](const std::string& lbl, const std::string& val) {
        std::cout << "  |  " << std::left  << std::setw(LW) << lbl << ": "
                  << std::right << std::setw(VW) << val << "  |\n";
    };

    std::cout << "\n  +" << HR << "+\n";
    std::cout << "  |" << std::left << std::setw(LW+VW+6)
              << "        BACKTEST RESULTS SUMMARY" << "|\n";
    std::cout << "  +" << HR << "+\n";
    row("Strategy",       strategy->getName());
    std::cout << "  +" << HR << "+\n";
    row("Initial Capital",  money(portfolio.getInitialCash()));
    row("Final Value",      money(portfolio.getFinalValue()));
    std::cout << "  +" << HR << "+\n";
    row("Total Return",     pct(portfolio.getTotalReturn()));
    row("Buy & Hold",       pct(bnh));
    row("Outperformance",   pct(alpha));
    std::cout << "  +" << HR << "+\n";
    row("Max Drawdown",     pct(-portfolio.getMaxDrawdown()));
    row("Sharpe Ratio",     flt(portfolio.getSharpeRatio()));
    row("Total Trades",     std::to_string(portfolio.getTotalTrades()));
    row("Win Rate",         pct(portfolio.getWinRate()));
    std::cout << "  +" << HR << "+\n";
}

// ─── CSV Export ──────────────────────────────────────────────────────────────

void Backtester::exportTrades(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "  [Warning] Cannot write to " << filename << "\n";
        return;
    }

    file << "Buy Date,Sell Date,Buy Price,Sell Price,Quantity,P&L ($),Return (%)\n";
    for (const auto& t : portfolio.getTrades()) {
        file << t.buyDate  << ","
             << t.sellDate << ","
             << std::fixed << std::setprecision(2)
             << t.buyPrice   << ","
             << t.sellPrice  << ","
             << t.quantity   << ","
             << t.pnl        << ","
             << t.returnPct  << "\n";
    }
    std::cout << "  [Export] Trades saved to " << filename << "\n";
}

// ─── Accessors ───────────────────────────────────────────────────────────────

double      Backtester::getTotalReturn()  const { return portfolio.getTotalReturn(); }
std::string Backtester::getStrategyName() const { return strategy->getName(); }

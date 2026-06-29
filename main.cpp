#include <iostream>
#include <iomanip>
#include <memory>
#include <vector>
#include <string>
#include <filesystem>

#include "DataLoader.h"
#include "Strategy.h"
#include "Backtester.h"

int main(int argc, char* argv[]) {
    // ── Configuration ─────────────────────────────────────────────────────────
    std::string dataFile   = "data/stock_data.csv";
    double      capital    = 10'000.0;

    if (argc > 1) dataFile = argv[1];
    if (argc > 2) capital  = std::stod(argv[2]);

    std::cout << "\n  ████████████████████████████████████████████████████\n";
    std::cout << "        Algorithmic Trading Backtester  v1.0\n";
    std::cout << "  ████████████████████████████████████████████████████\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Data File       : " << dataFile << "\n";
    std::cout << "  Initial Capital : $" << capital << "\n";

    // ── Load Data ─────────────────────────────────────────────────────────────
    std::vector<OHLCV> data;
    try {
        data = DataLoader::loadCSV(dataFile);
    } catch (const std::exception& e) {
        std::cerr << "\n  [Error] " << e.what() << "\n";
        std::cerr << "  Generate sample data with:\n";
        std::cerr << "    python3 data/generate_data.py\n\n";
        return 1;
    }

    if ((int)data.size() < 50) {
        std::cerr << "  [Error] Need at least 50 data points (got "
                  << data.size() << ")\n";
        return 1;
    }

    DataLoader::printSample(data);  // preview first 5 rows

    // ── Create output directory ───────────────────────────────────────────────
    std::filesystem::create_directories("results");

    // ── Track results for final comparison ───────────────────────────────────
    struct Result { std::string name; double ret; };
    std::vector<Result> comparison;

    // ── Strategy 1: SMA Crossover (10-day / 30-day) ───────────────────────────
    {
        auto strat = std::make_unique<SMACrossover>(10, 30);
        std::string name = strat->getName();
        Backtester bt(data, std::move(strat), capital);
        bt.run();
        bt.printResults();
        bt.exportTrades("results/sma_trades.csv");
        comparison.push_back({name, bt.getTotalReturn()});
    }

    // ── Strategy 2: RSI Mean-Reversion (14-day, 30/70 thresholds) ────────────
    {
        auto strat = std::make_unique<RSIStrategy>(14, 30.0, 70.0);
        std::string name = strat->getName();
        Backtester bt(data, std::move(strat), capital);
        bt.run();
        bt.printResults();
        bt.exportTrades("results/rsi_trades.csv");
        comparison.push_back({name, bt.getTotalReturn()});
    }

    // ── Baseline: Buy & Hold ──────────────────────────────────────────────────
    double bnh = (data.back().close - data.front().close) / data.front().close * 100.0;
    comparison.push_back({"Buy & Hold (Baseline)", bnh});

    // ── Final Comparison Table ────────────────────────────────────────────────
    std::cout << "\n\n  ════════════════════════════════════════════\n";
    std::cout << "           FINAL STRATEGY COMPARISON\n";
    std::cout << "  ════════════════════════════════════════════\n";
    for (const auto& r : comparison) {
        std::cout << "  " << std::left  << std::setw(28) << r.name
                  << std::right << std::setw(8)
                  << (r.ret >= 0 ? "+" : "")
                  << std::fixed << std::setprecision(2) << r.ret << "%\n";
    }
    std::cout << "  ════════════════════════════════════════════\n\n";

    return 0;
}

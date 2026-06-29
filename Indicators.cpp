#include "Indicators.h"
#include <cmath>

// ─── SMA ────────────────────────────────────────────────────────────────────
// Uses a sliding-window sum so each new value is O(1) instead of O(period).
std::vector<double> Indicators::SMA(const std::vector<double>& prices, int period) {
    int n = (int)prices.size();
    std::vector<double> sma(n, 0.0);
    if (period > n) return sma;

    double sum = 0.0;
    for (int i = 0; i < period; ++i) sum += prices[i];
    sma[period - 1] = sum / period;

    for (int i = period; i < n; ++i) {
        sum += prices[i] - prices[i - period]; // add new, drop oldest
        sma[i] = sum / period;
    }
    return sma;
}

// ─── EMA ────────────────────────────────────────────────────────────────────
// Seeds with the SMA of the first `period` values, then applies
// the standard multiplier: k = 2 / (period + 1)
std::vector<double> Indicators::EMA(const std::vector<double>& prices, int period) {
    int n = (int)prices.size();
    std::vector<double> ema(n, 0.0);
    if (n < period) return ema;

    double k = 2.0 / (period + 1);
    double sum = 0.0;
    for (int i = 0; i < period; ++i) sum += prices[i];
    ema[period - 1] = sum / period; // seed

    for (int i = period; i < n; ++i)
        ema[i] = prices[i] * k + ema[i - 1] * (1.0 - k);

    return ema;
}

// ─── RSI (Wilder's Smoothing) ────────────────────────────────────────────────
// 1. Compute average gain / average loss over first `period` days
// 2. Apply Wilder's smoothing: avgGain = (prevAvgGain*(period-1) + gain) / period
// 3. RSI = 100 - 100 / (1 + RS)  where RS = avgGain / avgLoss
std::vector<double> Indicators::RSI(const std::vector<double>& prices, int period) {
    int n = (int)prices.size();
    std::vector<double> rsi(n, 50.0); // 50 = neutral default
    if (n < period + 1) return rsi;

    // Seed: average gain and loss for the first `period` changes
    double avgGain = 0.0, avgLoss = 0.0;
    for (int i = 1; i <= period; ++i) {
        double change = prices[i] - prices[i - 1];
        if (change > 0) avgGain += change;
        else            avgLoss -= change; // make positive
    }
    avgGain /= period;
    avgLoss /= period;

    auto calcRSI = [](double g, double l) -> double {
        if (l < 1e-10) return 100.0;
        return 100.0 - (100.0 / (1.0 + g / l));
    };

    rsi[period] = calcRSI(avgGain, avgLoss);

    // Wilder's smoothing for day period+1 onward
    for (int i = period + 1; i < n; ++i) {
        double change = prices[i] - prices[i - 1];
        double gain   = (change > 0) ?  change : 0.0;
        double loss   = (change < 0) ? -change : 0.0;

        avgGain = (avgGain * (period - 1) + gain) / period;
        avgLoss = (avgLoss * (period - 1) + loss) / period;

        rsi[i] = calcRSI(avgGain, avgLoss);
    }
    return rsi;
}

#include "Strategy.h"
#include "Indicators.h"

// ─── SMACrossover ────────────────────────────────────────────────────────────

SMACrossover::SMACrossover(int shortPeriod, int longPeriod)
    : shortP(shortPeriod), longP(longPeriod) {}

std::vector<Signal> SMACrossover::generateSignals(const std::vector<OHLCV>& data) {
    int n = (int)data.size();
    std::vector<Signal> signals(n, Signal::HOLD);

    // Extract closing prices into a plain vector for indicator functions
    std::vector<double> closes(n);
    for (int i = 0; i < n; ++i) closes[i] = data[i].close;

    auto smaShort = Indicators::SMA(closes, shortP);
    auto smaLong  = Indicators::SMA(closes, longP);

    // We need at least longP days before both SMAs are valid
    for (int i = longP; i < n; ++i) {
        bool wasAbove = smaShort[i - 1] >  smaLong[i - 1];
        bool isAbove  = smaShort[i]     >  smaLong[i];

        if (!wasAbove && isAbove)   signals[i] = Signal::BUY;   // Golden Cross
        else if (wasAbove && !isAbove) signals[i] = Signal::SELL; // Death Cross
    }
    return signals;
}

std::string SMACrossover::getName() const {
    return "SMA Crossover (" + std::to_string(shortP) + "/" + std::to_string(longP) + ")";
}

std::string SMACrossover::getDescription() const {
    return "BUY on Golden Cross (SMA" + std::to_string(shortP) +
           " crosses above SMA" + std::to_string(longP) + "). SELL on Death Cross.";
}

// ─── RSIStrategy ─────────────────────────────────────────────────────────────

RSIStrategy::RSIStrategy(int period, double oversold, double overbought)
    : period(period), oversold(oversold), overbought(overbought) {}

std::vector<Signal> RSIStrategy::generateSignals(const std::vector<OHLCV>& data) {
    int n = (int)data.size();
    std::vector<Signal> signals(n, Signal::HOLD);

    std::vector<double> closes(n);
    for (int i = 0; i < n; ++i) closes[i] = data[i].close;

    auto rsi = Indicators::RSI(closes, period);

    for (int i = period + 1; i < n; ++i) {
        // BUY: RSI was below the oversold threshold and just crossed back above it
        if (rsi[i - 1] < oversold  && rsi[i] >= oversold)
            signals[i] = Signal::BUY;

        // SELL: RSI was above the overbought threshold and just crossed back below it
        else if (rsi[i - 1] > overbought && rsi[i] <= overbought)
            signals[i] = Signal::SELL;
    }
    return signals;
}

std::string RSIStrategy::getName() const {
    return "RSI Strategy (period=" + std::to_string(period) + ")";
}

std::string RSIStrategy::getDescription() const {
    return "BUY when RSI exits oversold (<" + std::to_string((int)oversold) +
           "). SELL when RSI exits overbought (>" + std::to_string((int)overbought) + ").";
}

#pragma once
#include <string>

// One trading day's market data: Open, High, Low, Close, Volume
struct OHLCV {
    std::string date;
    double open;
    double high;
    double low;
    double close;
    long long volume;
};

// A completed trade (buy + matching sell)
struct Trade {
    std::string buyDate;
    std::string sellDate;
    double buyPrice;
    double sellPrice;
    int    quantity;
    double pnl;        // Profit & Loss in dollars
    double returnPct;  // Return on this trade as a percentage
};

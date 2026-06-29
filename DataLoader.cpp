#include "DataLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

std::vector<OHLCV> DataLoader::loadCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file: " + filename);

    std::vector<OHLCV> data;
    std::string line;

    std::getline(file, line); // skip header row

    int lineNum = 1;
    while (std::getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string tok;
        OHLCV bar;

        try {
            std::getline(ss, bar.date, ',');
            std::getline(ss, tok, ','); bar.open   = std::stod(tok);
            std::getline(ss, tok, ','); bar.high   = std::stod(tok);
            std::getline(ss, tok, ','); bar.low    = std::stod(tok);
            std::getline(ss, tok, ','); bar.close  = std::stod(tok);
            std::getline(ss, tok, ','); bar.volume = std::stoll(tok);
            data.push_back(bar);
        } catch (const std::exception& e) {
            std::cerr << "  [Warning] Skipping malformed line " << lineNum
                      << ": " << e.what() << "\n";
        }
    }

    std::cout << "  [DataLoader] Loaded " << data.size()
              << " bars from '" << filename << "'\n";
    return data;
}

void DataLoader::printSample(const std::vector<OHLCV>& data, int n) {
    int count = std::min(n, (int)data.size());
    std::cout << "\n  --- Data Sample (first " << count << " rows) ---\n";
    std::cout << "  " << std::left  << std::setw(12) << "Date"
              << std::right << std::setw(9) << "Open"
                            << std::setw(9) << "High"
                            << std::setw(9) << "Low"
                            << std::setw(9) << "Close"
                            << std::setw(13) << "Volume" << "\n";
    std::cout << "  " << std::string(61, '-') << "\n";

    for (int i = 0; i < count; ++i) {
        const auto& b = data[i];
        std::cout << std::fixed << std::setprecision(2)
                  << "  " << std::left  << std::setw(12) << b.date
                  << std::right << std::setw(9)  << b.open
                               << std::setw(9)  << b.high
                               << std::setw(9)  << b.low
                               << std::setw(9)  << b.close
                               << std::setw(13) << b.volume << "\n";
    }
    std::cout << "\n";
}

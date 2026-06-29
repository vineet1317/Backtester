#!/usr/bin/env python3
"""
generate_data.py  —  Synthetic OHLCV stock data generator

Uses Geometric Brownian Motion (GBM), the same model that underlies
Black-Scholes options pricing, to simulate realistic price movements.

Model:  S(t+1) = S(t) * exp( (mu - sigma^2/2) + sigma * Z )
where Z ~ Normal(0, 1)

Usage:
  python3 generate_data.py                         # 500 days, start $150
  python3 generate_data.py data/tsla.csv 700 250  # custom file/days/price
"""

import csv
import math
import random
import sys
from datetime import date, timedelta


def next_weekday(d: date) -> date:
    """Advance d to Monday if it falls on a weekend."""
    while d.weekday() >= 5:   # 5 = Saturday, 6 = Sunday
        d += timedelta(days=1)
    return d


def generate_ohlcv(
    start_price: float = 150.0,
    num_days:    int   = 500,
    mu:          float = 0.0003,   # daily drift ≈ +7.6% annualised
    sigma:       float = 0.015,    # daily volatility ≈ 23.8% annualised
    seed:        int   = 42
):
    """
    Simulate num_days trading days of OHLCV data.

    GBM parameters:
      mu    — expected daily log-return (drift)
      sigma — standard deviation of daily log-return (volatility)
      seed  — random seed for reproducibility
    """
    random.seed(seed)
    records = []
    price = start_price
    d = next_weekday(date(2022, 1, 3))   # start on a weekday

    for _ in range(num_days):
        d = next_weekday(d)

        # GBM step:  log-return = (mu - sigma^2/2) + sigma * Z
        z = random.gauss(0.0, 1.0)
        log_return = (mu - 0.5 * sigma ** 2) + sigma * z

        open_price  = price
        close_price = price * math.exp(log_return)

        # Intraday High / Low — modelled as open/close extremes
        # plus a random fraction of the daily range
        half_range  = abs(close_price - open_price) * random.uniform(0.2, 0.8)
        intra_noise = random.uniform(0.003, 0.010) * price

        high_price = max(open_price, close_price) + half_range + intra_noise * 0.3
        low_price  = min(open_price, close_price) - half_range - intra_noise * 0.3
        low_price  = max(0.01, low_price)   # prices can't go negative

        # Volume — Gaussian around 10 million shares/day
        volume = max(100_000, int(random.gauss(10_000_000, 3_000_000)))

        records.append({
            "Date":   d.strftime("%Y-%m-%d"),
            "Open":   round(open_price, 2),
            "High":   round(high_price, 2),
            "Low":    round(low_price, 2),
            "Close":  round(close_price, 2),
            "Volume": volume
        })

        price = close_price
        d += timedelta(days=1)   # move to next calendar day (weekends skipped at loop start)

    return records


def main():
    output_file = sys.argv[1] if len(sys.argv) > 1 else "data/stock_data.csv"
    num_days    = int(sys.argv[2])   if len(sys.argv) > 2 else 500
    start_price = float(sys.argv[3]) if len(sys.argv) > 3 else 150.0

    records = generate_ohlcv(start_price=start_price, num_days=num_days)

    with open(output_file, "w", newline="") as f:
        writer = csv.DictWriter(
            f, fieldnames=["Date", "Open", "High", "Low", "Close", "Volume"]
        )
        writer.writeheader()
        writer.writerows(records)

    start_p  = records[0]["Close"]
    end_p    = records[-1]["Close"]
    total_ret = (end_p - start_p) / start_p * 100.0

    print(f"Generated {len(records)} trading days  →  {output_file}")
    print(f"Price     : ${start_p:.2f}  →  ${end_p:.2f}   ({total_ret:+.2f}% total)")
    print(f"Period    : {records[0]['Date']}  to  {records[-1]['Date']}")


if __name__ == "__main__":
    main()

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
TARGET   = backtester
SRCS     = src/main.cpp src/DataLoader.cpp src/Indicators.cpp \
           src/Strategy.cpp src/Portfolio.cpp src/Backtester.cpp

.PHONY: all run clean data

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

data:
	python3 data/generate_data.py

run: $(TARGET) data
	mkdir -p results
	./$(TARGET)

clean:
	rm -f $(TARGET)
	rm -rf results/ data/stock_data.csv

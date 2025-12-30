CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC = src/main.cpp src/LogParser.cpp src/LogStats.cpp src/CLI.cpp
INC = -Iinclude
OUT = loganalyzer

all:
	$(CXX) $(CXXFLAGS) $(SRC) $(INC) -o $(OUT)

clean:
	rm -f $(OUT)


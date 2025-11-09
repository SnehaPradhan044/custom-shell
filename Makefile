CXX = g++
CXXFLAGS = -std=c++17 -Wall
SRC = src/main.cpp
BIN = myshell

all:
	$(CXX) $(CXXFLAGS) -o $(BIN) $(SRC)

clean:
	rm -f $(BIN)


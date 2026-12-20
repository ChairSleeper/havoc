CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC = source/main.cpp source/board.cpp source/move.cpp
TARGET = havoc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC = source/main.cpp source/board.cpp source/move.cpp source/uci.cpp source/AI/search.cpp
NAME ?= havoc
TARGET = engines/$(NAME)

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p engines
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

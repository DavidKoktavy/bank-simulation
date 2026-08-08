CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
SRC := src/main.cpp src/BankAccount.cpp src/Bank.cpp
TARGET := bank_simulation

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean

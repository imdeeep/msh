CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

SRC = src/main.cpp src/shell.cpp src/input.cpp src/parser.cpp src/executor.cpp src/builtins.cpp 
OUT = build/msh

all:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -Iinclude -lreadline -lcurl -o $(OUT)

clean:
	rm -rf build
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g

all: main

build: all

main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

clean:
	rm -f main main.exe

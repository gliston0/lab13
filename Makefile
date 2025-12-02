CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: lab13

lab13: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o lab13

clean:
	rm -f lab13

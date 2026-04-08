CXX = g++
CXXFLAGS = -O3 -std=c++17 -Wall

all: code

code: solution.cpp
	$(CXX) $(CXXFLAGS) solution.cpp -o code

clean:
	rm -f code

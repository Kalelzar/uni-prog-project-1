.PHONY: run_perfect run_marsenne

CXX := g++
CXXFLAGS := -Wall -Wextra -std=c++20

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

perfect_main: perfect_main.o perfect.o common.o
	$(CXX) $^ -o $@

marsenne_main: marsenne_main.o marsenne.o common.o segmented_list.o
	$(CXX) $^ -o $@

run_perfect: perfect_main
	./$<

run_marsenne: marsenne_main
	./$<
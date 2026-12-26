CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
.PHONY: demo test clean
demo: dispatch
	./dispatch < example.txt
dispatch: dispatch.cpp dispatch.hpp
	$(CXX) $(CXXFLAGS) $< -o $@
tests: tests.cpp dispatch.hpp
	$(CXX) $(CXXFLAGS) $< -o $@
test: dispatch tests
	./tests
	./dispatch < example.txt | grep -Fx 'delivered=20 cost_paise=4500 min_cut=20'
	! printf 'depot A 1\ndepot A 2\n' | ./dispatch
	! printf 'depot A 1\nstore B 1 2\nlane A C 1 1 1 1\n' | ./dispatch
clean:
	rm -f dispatch tests

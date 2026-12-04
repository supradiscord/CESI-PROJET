CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pthread
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system
SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o main $(LDLIBS)

clean:
	rm -f main

.PHONY: clean
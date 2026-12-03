CXX = clang++
CXXFLAGS = -g -Wmost -Werror
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system
SRCS = $(wildcard src/*.cpp)

main: $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o main $(LDLIBS)

clean:
	rm -f main
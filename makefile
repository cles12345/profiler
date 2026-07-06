CXX = g++
CXXFLAGS = -Wall -Werror -O3
SRC = main.cpp profiler.cpp
OBJ = $(SRC:.cpp=.o)
SRCDIR = src
BUILDDIR = build

all: $(BUILDDIR)/exe

$(BUILDDIR)/exe: $(addprefix $(BUILDDIR)/, $(OBJ))
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(addprefix $(BUILDDIR)/, $(OBJ)) $(BUILDDIR)/exe
	$(BUILDDIR)/exe

clean:
	rm -rf $(BUILDDIR)
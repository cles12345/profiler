CXX = g++
CXXFLAGS = -Wall 
SRC = main.cpp profiler.cpp
OBJ = $(SRC:.cpp=.o)
SRCDIR = src
BUILDDIR = build

all: $(BUILDDIR)/exe

$(BUILDDIR)/exe: $(addprefix $(BUILDDIR)/, $(OBJ))
	$(CXX) $(CXXFLAGS) $^ -o $@ -static

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(addprefix $(BUILDDIR)/, $(OBJ)) $(BUILDDIR)/exe
	$(BUILDDIR)/exe

clean:
	rm -rf $(BUILDDIR)
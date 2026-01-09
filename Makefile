# Makefile for Dragon Zone

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

# SDL2 flags
SDL_FLAGS = $(shell sdl2-config --cflags --libs) -lSDL2_ttf

# Target executable
TARGET = dragon_zone

# Source files
SOURCES = dragon_zone.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) $(SDL_FLAGS)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the game
run: $(TARGET)
	./$(TARGET)

# Install dependencies (Ubuntu/Debian)
install-deps:
	sudo apt-get update
	sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev g++ make

# Install dependencies (Fedora/RHEL)
install-deps-fedora:
	sudo dnf install -y SDL2-devel SDL2_ttf-devel gcc-c++ make

# Install dependencies (Arch)
install-deps-arch:
	sudo pacman -S --needed sdl2 sdl2_ttf gcc make

.PHONY: all clean run install-deps install-deps-fedora install-deps-arch

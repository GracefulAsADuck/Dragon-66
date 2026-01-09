#!/bin/bash

# Dragon Zone Build and Run Script

set -e  # Exit on error

echo "╔═══════════════════════════════════════╗"
echo "║     🐉 Dragon Zone Build Script 🐉   ║"
echo "╚═══════════════════════════════════════╝"
echo ""

# Check if SDL2 is installed
check_dependencies() {
    echo "Checking dependencies..."
    
    if ! command -v sdl2-config &> /dev/null; then
        echo "❌ SDL2 not found!"
        echo ""
        echo "Please install SDL2 development libraries:"
        echo ""
        echo "Ubuntu/Debian:"
        echo "  sudo apt-get install libsdl2-dev libsdl2-ttf-dev"
        echo ""
        echo "Fedora/RHEL:"
        echo "  sudo dnf install SDL2-devel SDL2_ttf-devel"
        echo ""
        echo "Arch:"
        echo "  sudo pacman -S sdl2 sdl2_ttf"
        echo ""
        echo "macOS:"
        echo "  brew install sdl2 sdl2_ttf"
        echo ""
        exit 1
    fi
    
    echo "✓ SDL2 found: $(sdl2-config --version)"
    
    if ! command -v g++ &> /dev/null; then
        echo "❌ g++ compiler not found!"
        echo "Please install g++ (gcc-c++ or build-essential package)"
        exit 1
    fi
    
    echo "✓ g++ found: $(g++ --version | head -n1)"
    echo ""
}

# Build function
build_game() {
    echo "Building Dragon Zone..."
    
    if [ -f "Makefile" ]; then
        make clean
        make
    else
        echo "Compiling directly..."
        g++ -std=c++11 -Wall -Wextra -O2 -o dragon_zone dragon_zone.cpp \
            $(sdl2-config --cflags --libs) -lSDL2_ttf
    fi
    
    if [ $? -eq 0 ]; then
        echo ""
        echo "✓ Build successful!"
        echo ""
    else
        echo ""
        echo "❌ Build failed!"
        exit 1
    fi
}

# Run function
run_game() {
    echo "Starting Dragon Zone..."
    echo ""
    echo "Controls:"
    echo "  1-4: Select Dragon"
    echo "  ENTER: Start Game"
    echo "  WASD/Arrows: Move"
    echo "  SPACE: Fire"
    echo "  ESC: Menu/Quit"
    echo ""
    echo "═══════════════════════════════════════"
    echo ""
    
    ./dragon_zone
}

# Main script
case "${1:-}" in
    check)
        check_dependencies
        ;;
    build)
        check_dependencies
        build_game
        ;;
    run)
        if [ ! -f "dragon_zone" ]; then
            echo "Game not built yet. Building first..."
            check_dependencies
            build_game
        fi
        run_game
        ;;
    clean)
        echo "Cleaning build files..."
        rm -f dragon_zone *.o
        echo "✓ Clean complete"
        ;;
    *)
        check_dependencies
        build_game
        run_game
        ;;
esac

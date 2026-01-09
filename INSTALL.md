# Dragon Zone - Installation Guide

Complete guide for building and running Dragon Zone on different platforms.

## Table of Contents
1. [Linux Installation](#linux-installation)
2. [macOS Installation](#macos-installation)
3. [Windows Installation](#windows-installation)
4. [Quick Start](#quick-start)
5. [Troubleshooting](#troubleshooting)

---

## Linux Installation

### Ubuntu / Debian / Linux Mint

#### Step 1: Install Dependencies
```bash
sudo apt-get update
sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev g++ make
```

#### Step 2: Build the Game
```bash
# Using the build script (easiest)
chmod +x build.sh
./build.sh

# OR using Make
make

# OR compile directly
g++ -std=c++11 -o dragon_zone dragon_zone.cpp `sdl2-config --cflags --libs` -lSDL2_ttf
```

#### Step 3: Run the Game
```bash
./dragon_zone
```

### Fedora / RHEL / CentOS

#### Step 1: Install Dependencies
```bash
sudo dnf install -y SDL2-devel SDL2_ttf-devel gcc-c++ make
```

#### Step 2: Build and Run
```bash
chmod +x build.sh
./build.sh
```

### Arch Linux / Manjaro

#### Step 1: Install Dependencies
```bash
sudo pacman -S --needed sdl2 sdl2_ttf gcc make
```

#### Step 2: Build and Run
```bash
chmod +x build.sh
./build.sh
```

### openSUSE

#### Step 1: Install Dependencies
```bash
sudo zypper install libSDL2-devel libSDL2_ttf-devel gcc-c++ make
```

#### Step 2: Build and Run
```bash
make
./dragon_zone
```

---

## macOS Installation

### Prerequisites
Install Homebrew if you haven't already:
```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

### Step 1: Install Dependencies
```bash
brew install sdl2 sdl2_ttf
```

### Step 2: Install Xcode Command Line Tools
```bash
xcode-select --install
```

### Step 3: Build the Game
```bash
# Using the build script
chmod +x build.sh
./build.sh

# OR compile directly
g++ -std=c++11 -o dragon_zone dragon_zone.cpp \
    `sdl2-config --cflags --libs` -lSDL2_ttf
```

### Step 4: Run the Game
```bash
./dragon_zone
```

---

## Windows Installation

### Method 1: Using MSYS2 (Recommended)

#### Step 1: Install MSYS2
1. Download MSYS2 from [https://www.msys2.org/](https://www.msys2.org/)
2. Install it to `C:\msys64`
3. Open MSYS2 MINGW64 terminal

#### Step 2: Install Dependencies
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf mingw-w64-x86_64-gcc make
```

#### Step 3: Build and Run
```bash
make
./dragon_zone.exe
```

### Method 2: Manual SDL2 Setup with MinGW

#### Step 1: Install MinGW-w64
1. Download from [https://www.mingw-w64.org/](https://www.mingw-w64.org/)
2. Add MinGW bin directory to PATH

#### Step 2: Download SDL2
1. Download SDL2 development libraries (MinGW):
   - [SDL2](https://github.com/libsdl-org/SDL/releases) - Get `SDL2-devel-2.x.x-mingw.tar.gz`
   - [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf/releases) - Get `SDL2_ttf-devel-2.x.x-mingw.tar.gz`

2. Extract both archives

3. Copy files to MinGW:
   ```
   SDL2/include/* → C:/MinGW/include/SDL2/
   SDL2/lib/*     → C:/MinGW/lib/
   SDL2_ttf/include/* → C:/MinGW/include/SDL2/
   SDL2_ttf/lib/*     → C:/MinGW/lib/
   ```

#### Step 3: Build the Game
Edit `build.bat` to match your SDL2 installation path, then run:
```cmd
build.bat
```

Or compile manually:
```cmd
g++ -std=c++11 -o dragon_zone.exe dragon_zone.cpp ^
    -IC:/MinGW/include -LC:/MinGW/lib ^
    -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
```

### Method 3: Using Visual Studio

#### Step 1: Install Visual Studio
1. Download Visual Studio Community (free)
2. Install C++ development tools

#### Step 2: Download SDL2
Download Visual C++ versions of:
- SDL2 development libraries
- SDL2_ttf development libraries

#### Step 3: Create Project
1. Create new C++ Console Application
2. Add SDL2 include paths to project settings
3. Add SDL2 lib paths to linker settings
4. Add these libraries to linker input:
   - SDL2.lib
   - SDL2main.lib
   - SDL2_ttf.lib
5. Copy SDL2.dll and SDL2_ttf.dll to output directory

#### Step 4: Build and Run
Build the solution and run from Visual Studio.

---

## Quick Start

Once you have everything installed:

### Linux / macOS
```bash
# One-command build and run
./build.sh

# Or separately
make
./dragon_zone
```

### Windows (MSYS2)
```bash
make
./dragon_zone.exe
```

### Windows (MinGW)
```cmd
build.bat
```

---

## Troubleshooting

### "SDL2 not found" Error

**Linux:**
```bash
# Check if SDL2 is installed
sdl2-config --version

# If not found, install it
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

**macOS:**
```bash
brew install sdl2 sdl2_ttf
```

**Windows:**
- Verify SDL2 DLLs are in the same directory as the executable
- Check that SDL2 paths in build script are correct

### "Font not found" Warning

The game will still run, but text may not display correctly.

**Fix (Linux):**
```bash
sudo apt-get install fonts-dejavu
```

Or edit the code to use a different font path:
```cpp
font = TTF_OpenFont("/path/to/your/font.ttf", 24);
```

### "Undefined reference" Errors During Compilation

**Make sure you're linking all required libraries:**
```bash
g++ -o dragon_zone dragon_zone.cpp `sdl2-config --cflags --libs` -lSDL2_ttf
```

### Game Window Doesn't Appear

- Check if another window is covering it
- Try running from terminal to see error messages
- Verify graphics drivers are up to date

### Low Frame Rate / Lag

- Close other resource-intensive applications
- The game targets 60 FPS but will run slower on older hardware
- Reduce window size by modifying SCREEN_WIDTH and SCREEN_HEIGHT in code

### Permission Denied When Running build.sh

```bash
chmod +x build.sh
./build.sh
```

---

## Verifying Installation

After building, you should see:
1. An executable file: `dragon_zone` (Linux/Mac) or `dragon_zone.exe` (Windows)
2. No error messages during compilation
3. The game window opens when you run the executable

Test that it works:
```bash
./dragon_zone    # Linux/Mac
dragon_zone.exe  # Windows
```

You should see:
- Game window opens (1280x720)
- Title screen displays
- Menu with dragon selection
- Can start game with ENTER

---

## Additional Notes

### Font Files
The game looks for DejaVu Sans font at:
- Linux: `/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf`

If the font is not found, the game will still run but text may not display.

### Performance
- Target: 60 FPS
- Resolution: 1280x720
- Should run smoothly on any modern computer

### Development
To modify the game:
1. Edit `dragon_zone.cpp`
2. Recompile: `make` or `./build.sh`
3. Test your changes: `./dragon_zone`

---

## Getting Help

If you encounter issues:

1. Check this installation guide thoroughly
2. Verify all dependencies are installed
3. Check compiler and SDL2 versions
4. Look at error messages carefully
5. Make sure you're using C++11 or later

Common version requirements:
- GCC 4.8+ or Clang 3.3+
- SDL2 2.0+
- SDL2_ttf 2.0+

---

## Next Steps

Once the game is running:
1. Read the main README.md for gameplay tips
2. Try all four dragon types
3. See how many waves you can survive
4. Experiment with modifying the code

Happy dragon hunting! 🐉🔥

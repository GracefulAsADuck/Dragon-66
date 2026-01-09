# Dragon Zone - C++ Edition

A dragon-themed top-down shooter game inspired by classic arcade games, built with C++ and SDL2.

## Features

### 🐉 Four Unique Dragon Types
Each dragon has unique stats that affect gameplay:

1. **Fire Drake** 🔥
   - Speed: ★★★☆☆
   - Power: ★★★★★
   - Defense: ★★★☆☆
   - Best for: Aggressive players who like high damage

2. **Frost Wyrm** ❄️
   - Speed: ★★☆☆☆
   - Power: ★★★☆☆
   - Defense: ★★★★★
   - Best for: Tank players who can take hits

3. **Storm Dragon** ⚡
   - Speed: ★★★★★
   - Power: ★★★★☆
   - Defense: ★★☆☆☆
   - Best for: Fast-paced, dodge-focused gameplay

4. **Shadow Wing** 🌙
   - Speed: ★★★★☆
   - Power: ★★★☆☆
   - Defense: ★★★★☆
   - Best for: Balanced, tactical gameplay

### Game Mechanics
- **Wave-based combat** - Enemies get tougher with each wave
- **Dynamic projectile system** - Both player and enemies fire projectiles
- **Particle effects** - Visual feedback for hits and explosions
- **Health bars** - Track your dragon's and enemies' health
- **Score tracking** - Compete for high scores
- **Starfield background** - Atmospheric scrolling stars

## Prerequisites

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev g++ make
```

### Linux (Fedora/RHEL)
```bash
sudo dnf install -y SDL2-devel SDL2_ttf-devel gcc-c++ make
```

### Linux (Arch)
```bash
sudo pacman -S --needed sdl2 sdl2_ttf gcc make
```

### macOS
```bash
brew install sdl2 sdl2_ttf
```

### Windows
1. Download SDL2 development libraries from [libsdl.org](https://www.libsdl.org/)
2. Download SDL2_ttf from [SDL_ttf releases](https://github.com/libsdl-org/SDL_ttf/releases)
3. Install MinGW or Visual Studio for compilation

## Building the Game

### Method 1: Using Make (Recommended)
```bash
# Quick install dependencies (Ubuntu/Debian)
make install-deps

# Build the game
make

# Run the game
make run

# Or build and run in one command
make && ./dragon_zone
```

### Method 2: Using CMake
```bash
mkdir build
cd build
cmake ..
make
./dragon_zone
```

### Method 3: Direct Compilation
```bash
g++ -std=c++11 -o dragon_zone dragon_zone.cpp `sdl2-config --cflags --libs` -lSDL2_ttf
./dragon_zone
```

## Controls

### Menu
- **1-4** - Select dragon type
- **ENTER** - Start game
- **ESC** - Quit game

### In-Game
- **W/↑** - Move up
- **S/↓** - Move down  
- **A/←** - Move left
- **D/→** - Move right
- **SPACE** - Fire projectiles
- **ESC** - Return to menu / Quit

## Game Tips

1. **Choose your dragon wisely** - Each dragon type suits different playstyles
2. **Keep moving** - Staying in one place makes you an easy target
3. **Watch enemy patterns** - Enemies fire at your position, so keep moving
4. **Manage your fire rate** - Each dragon has different fire rates
5. **Survive the waves** - Each wave spawns more and tougher enemies

## Code Structure

```
dragon_zone.cpp     - Main game code
├── Vector2         - 2D vector math
├── Particle        - Visual effect particles
├── Projectile      - Bullets/projectiles
├── Enemy           - Enemy ships
├── Dragon          - Player dragon
├── Star            - Background stars
└── Game            - Main game engine
    ├── init()      - Initialize SDL
    ├── run()       - Main game loop
    ├── update()    - Update game state
    ├── render()    - Draw everything
    └── cleanup()   - Clean up resources
```

## Technical Details

- **Language**: C++11
- **Graphics Library**: SDL2
- **Font Rendering**: SDL2_ttf
- **Screen Resolution**: 1280x720
- **Target FPS**: 60
- **Architecture**: Object-oriented design with game state management

## Gameplay Details

### Wave System
- **Wave 1**: 3 enemies
- **Wave 2**: 5 enemies  
- **Wave 3**: 7 enemies
- And so on... (3 + wave * 2)

### Enemy Behavior
- Enemies move downward at varying speeds
- Enemies occasionally fire projectiles at the player
- Enemy health increases with each wave (20 + wave * 5)
- Different enemy types with unique colors

### Scoring
- **Enemy destroyed**: +100 points
- Final score displayed on game over

## Customization

You can easily modify the game by changing these constants in `dragon_zone.cpp`:

```cpp
const int SCREEN_WIDTH = 1280;     // Window width
const int SCREEN_HEIGHT = 720;     // Window height
const int FPS = 60;                // Target frame rate
```

Or modify dragon stats in the `dragonTypes` initialization:
```cpp
dragonTypes[0] = {"Fire Drake", 5.0f, 10, 8.0f, 100, ...};
//                 name         speed fire proj  health
//                                    rate speed
```

## Troubleshooting

### Font not loading
The game looks for fonts at `/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf`. If you get font warnings:
- Install the DejaVu fonts: `sudo apt-get install fonts-dejavu`
- Or modify the font path in the code to point to your system fonts

### SDL2 not found
Make sure SDL2 development libraries are installed:
```bash
sdl2-config --version  # Should show version if installed
```

### Compilation errors
Ensure you have C++11 support:
```bash
g++ --version  # Should be GCC 4.8+ or Clang 3.3+
```

## License

This game is inspired by classic arcade shooters and Zone 66. Feel free to modify and distribute as you see fit.

## Credits

- Game Design: Inspired by Zone 66 and classic arcade shooters
- Built with: SDL2, SDL2_ttf
- Font: DejaVu Sans (when available)

## Future Enhancements

Potential features to add:
- [ ] Power-ups and special abilities
- [ ] Boss battles every 5 waves
- [ ] Sound effects and music
- [ ] High score persistence
- [ ] Multiple difficulty levels
- [ ] Multiplayer mode
- [ ] More dragon types
- [ ] Level system with different environments

## Contributing

Feel free to fork, modify, and enhance this game! Some ideas:
- Add sound effects using SDL_mixer
- Create sprite sheets for better graphics
- Add particle effects for dragon breath
- Implement a shop system for upgrades
- Add achievements

Enjoy defending the dragon's nest! 🐉🔥

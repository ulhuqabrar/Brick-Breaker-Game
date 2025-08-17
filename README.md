# Brick Breaker Game

A classic arcade-style brick breaker game implemented in modern C++20 with SDL2. This project demonstrates object-oriented programming principles, game development concepts, and modern C++ features.

## Features

- **Modern C++20 Implementation**: Uses latest C++ features including concepts, ranges, chrono, and constexpr
- **Object-Oriented Design**: Clean separation of game objects (Ball, Paddle, Brick)
- **Smooth Gameplay**: 60 FPS with physics-based ball movement
- **Collision Detection**: AABB collision detection system
- **Game States**: Start screen, gameplay, win/lose conditions
- **Score System**: Points awarded for destroying bricks
- **Lives System**: Multiple attempts before game over
- **Cross-Platform**: Runs on Windows, Linux, and macOS

## Screenshots

*Add screenshots of your game here*

## Prerequisites

- **C++20 compatible compiler**:
  - GCC 10+ 
  - Clang 10+
  - MSVC 2019+
- **SDL2 Development Libraries**
- **CMake** (optional, for build system)

## Installation

### Linux (Ubuntu/Debian)
```bash
# Install dependencies
sudo apt update
sudo apt install build-essential libsdl2-dev

# Clone repository
git clone https://github.com/yourusername/brick-breaker-cpp20.git
cd brick-breaker-cpp20

# Compile
g++ -std=c++20 -O2 -o brickbreaker main.cpp -lSDL2
```

### Windows (MinGW)
```bash
# Install SDL2 development libraries
# Download from: https://www.libsdl.org/download-2.0.php

# Compile
g++ -std=c++20 -O2 -o brickbreaker.exe main.cpp -lmingw32 -lSDL2main -lSDL2
```

### macOS
```bash
# Install SDL2 using Homebrew
brew install sdl2

# Compile
g++ -std=c++20 -O2 -o brickbreaker main.cpp -lSDL2
```

## How to Play

1. **Start Game**: Press `SPACE` to begin
2. **Move Paddle**: Use `A/D` keys or `Arrow Keys`
3. **Objective**: Destroy all bricks by bouncing the ball
4. **Lives**: You have 3 lives - don't let the ball fall off screen
5. **Restart**: Press `SPACE` after game over or victory
6. **Quit**: Press `ESC` at any time

## Game Controls

| Key | Action |
|-----|--------|
| `SPACE` | Start game / Restart |
| `A` or `←` | Move paddle left |
| `D` or `→` | Move paddle right |
| `ESC` | Quit game |

## Code Structure

```
├── main.cpp              # Main game implementation
├── README.md            # This file
├── LICENSE              # MIT License
└── docs/
    ├── CONTRIBUTING.md  # Contribution guidelines
    └── CHANGELOG.md     # Version history
```

### Class Architecture

- **GameObject**: Base class for all game entities
- **Ball**: Handles ball physics and movement
- **Paddle**: Player-controlled paddle with smooth movement
- **Brick**: Destructible bricks with health system
- **Game**: Main game loop and state management

## Modern C++20 Features Used

- **Concepts**: Template constraints for type safety
- **Ranges**: Modern iteration with `std::ranges` and `std::views`
- **Chrono**: Precise timing with `std::chrono`
- **Constexpr**: Compile-time computations
- **Structured Bindings**: Clean tuple unpacking
- **RAII**: Automatic resource management

## Building with CMake (Optional)

```bash
mkdir build
cd build
cmake ..
make
```

## Performance

- Maintains steady 60 FPS
- Efficient collision detection
- Memory-safe with RAII principles
- Cross-platform compatibility

## Contributing

Contributions are welcome! Please read [CONTRIBUTING.md](docs/CONTRIBUTING.md) for guidelines.

## Future Enhancements

- [ ] Power-ups system
- [ ] Sound effects
- [ ] Multiple levels
- [ ] Better graphics/textures
- [ ] AI-controlled paddle mode
- [ ] High score system
- [ ] Particle effects

## Learning Resources

This project demonstrates:
- Game development fundamentals
- Object-oriented programming in C++
- Modern C++20 features
- SDL2 graphics programming
- Game state management
- Collision detection algorithms

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- SDL2 development team for the graphics library
- C++ standardization committee for C++20 features
- Classic arcade games for inspiration

## Author

[Your Name] - [your.email@example.com]

Project Link: [https://github.com/yourusername/brick-breaker-cpp20](https://github.com/yourusername/brick-breaker-cpp20)

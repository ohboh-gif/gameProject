# AI Coding Guidelines for Game Project

## Architecture Overview
This is a C++ game project using SDL2 for graphics and input handling. The core architecture consists of:
- **Game class** ([src/game.h](src/game.h)): Main game loop and SDL initialization
- **Management utilities** ([include/management.h](include/management.h), [src/management.cpp](src/management.cpp)): Helper functions like `2_string()` for formatting
- **Asset system**: SVG sources converted to multi-resolution PNGs (1x, 2x, 4x) for different window sizes

## Build System
- Use CMake for building: `mkdir build && cd build && cmake .. && cmake --build .`
- Debug builds: `cmake -DDEBUG=ON ..` (enables DEBUG_MODE define)
- Dependencies: SDL2 and SDL2_image required
- Source files auto-discovered from `src/*.cpp`

## Asset Workflow
- Place SVG assets in `assets/svg/` with subfolders for organization
- Run `./smart_export.sh` to convert SVGs to PNGs at 96/192/384 DPI using Inkscape
- Script only re-exports when SVG is newer than PNGs

## Coding Patterns
- **Texture loading**: Use `loadTexture()` function ([src/main.cpp](src/main.cpp#L22)) which automatically selects resolution based on window width:
  - <800px: 1x (96 DPI)
  - <1600px: 2x (192 DPI)
  - ≥1600px: 4x (384 DPI)
- **Header guards**: Use `#pragma once` consistently
- **File structure**: Headers in `include/`, implementations in `src/`
- **SDL cleanup**: Follow RAII pattern in Game destructor for SDL resources

## Common Tasks
- Adding new assets: Create SVG in `assets/svg/`, run export script, load with `loadTexture(renderer, "assets/png", "asset_name", "frame_name", windowWidth)`
- Adding game logic: Extend Game class or add utility functions in management module
- Debugging: Use DEBUG build for additional logging/mode detection

## Dependencies
- SDL2: Windowing, rendering, input
- SDL2_image: PNG texture loading
- Inkscape: Asset export (via smart_export.sh)
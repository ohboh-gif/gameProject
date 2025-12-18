#pragma once
#ifdef _WIN32
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#else
#include <SDL.h>
#include <SDL_image.h>
#endif
#include <iostream>
#include "window.h"

#include <vector>
#include <map>
#include <filesystem>

// Simple Animation Structure
struct Animation {
    std::vector<SDL_Texture*> frames;
    int speed = 100; // ms per frame (approx 10-12 FPS)
};

// Input Actions
enum class GameAction {
    None,
    WalkRight,
    WalkLeft,
    Jump,
    Quit
};

class Game {
public:
    Game();
    ~Game();

    void init(const char* title);
    void run();
    void clean();

private:
    void handleEvents();
    void update();
    void render();

    // Asset Helpers
    int pickResolutionScale();
    SDL_Texture* loadTexture(const std::string& type, const std::string& frameName);
    void loadAnimation(const std::string& name);

    // Input Helper
    GameAction getAction(SDL_Keycode key);

    bool isRunning = false;
    Window window;
    
    // Player State
    SDL_Rect playerRect = {100, 100, 64, 64}; // Initial pos and size
    std::string currentAnim = "walk";
    int currentFrame = 0;
    Uint32 lastFrameTime = 0;
    
    // Resources
    std::map<std::string, Animation> animations;
    std::map<SDL_Keycode, GameAction> keyBindings;

    // Camera & World
    SDL_Rect camera = {0, 0, 1280, 720};
    SDL_Rect worldBounds = {0, 0, 4000, 2000};
    
    // FPS Cap
    const int FPS = 60;
    const int FRAME_DELAY = 1000 / FPS;
};


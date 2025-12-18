#include "game.h"
#include "management.h"
#include <string>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

Game::Game() {}

Game::~Game() {
    clean();
}

void Game::init(const char* title) {
    if (window.init(title)) {
        isRunning = true;
        
        // Initialize PNG loading
        if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
            std::cerr << "SDL_image could not initialize! IMG_Error: " << IMG_GetError() << std::endl;
            isRunning = false;
        }

        // Initialize Input Mappings
        keyBindings[SDLK_d] = GameAction::WalkRight;
        keyBindings[SDLK_a] = GameAction::WalkLeft;
        keyBindings[SDLK_w] = GameAction::Jump;
        keyBindings[SDLK_ESCAPE] = GameAction::Quit;

        // Auto-load animations
        loadAnimation("walk");
        // Add more animations here as assets become available:
        // loadAnimation("idle"); 
        // loadAnimation("jump");

    } else {
        isRunning = false;
    }
}

void Game::loadAnimation(const std::string& name) {
    int scale = pickResolutionScale();
    std::string path = "assets/png/" + std::to_string(scale) + "/" + name;
    
    if (!fs::exists(path)) {
        std::cerr << "Animation path not found: " << path << std::endl;
        return;
    }

    Animation anim;
    anim.speed = 1000 / 12; // 12 FPS default

    // Collect all PNGs in folder
    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(path)) {
        if (entry.path().extension() == ".png") {
            files.push_back(entry.path().string());
        }
    }
    // Ensure 00, 01, 02... sort order
    std::sort(files.begin(), files.end());

    for (const auto& filePath : files) {
        SDL_Surface* surface = IMG_Load(filePath.c_str());
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(window.getRenderer(), surface);
            if (texture) {
                anim.frames.push_back(texture);
            }
            SDL_FreeSurface(surface);
        }
    }

    if (!anim.frames.empty()) {
        animations[name] = anim;
        std::cout << "Loaded animation '" << name << "' with " << anim.frames.size() << " frames." << std::endl;
    }
}

GameAction Game::getAction(SDL_Keycode key) {
    if (keyBindings.find(key) != keyBindings.end()) {
        return keyBindings[key];
    }
    return GameAction::None;
}

void Game::run() {
    Uint32 frameStart;
    int frameTime;

    while (isRunning) {
        frameStart = SDL_GetTicks();

        handleEvents();
        update();
        render();

        frameTime = SDL_GetTicks() - frameStart;
        if (FRAME_DELAY > frameTime) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            isRunning = false;
        }
        
        if (event.type == SDL_KEYDOWN) {
            GameAction action = getAction(event.key.keysym.sym);
            switch (action) {
                case GameAction::Quit:
                    isRunning = false;
                    break;
                case GameAction::WalkRight:
                    // Currently handled in update via keyboard state or events
                    break;
                default:
                    break;
            }
        }
    }
}

void Game::update() {
    // 1. Logic (Movement)
    const Uint8* state = SDL_GetKeyboardState(nullptr);
    int speed = 5;

    if (state[SDL_SCANCODE_D]) { // Direct check for smooth movement
        playerRect.x += speed;
        // Check world bounds
        if (playerRect.x + playerRect.w > worldBounds.w) playerRect.x = worldBounds.w - playerRect.w;
    }
    if (state[SDL_SCANCODE_A]) {
        playerRect.x -= speed;
        if (playerRect.x < 0) playerRect.x = 0;
    }

    // 2. Camera Update (Center on player)
    camera.x = playerRect.x + (playerRect.w / 2) - (window.getWidth() / 2);
    camera.y = playerRect.y + (playerRect.h / 2) - (window.getHeight() / 2);

    // Camera Clamping
    if (camera.x < 0) camera.x = 0;
    if (camera.y < 0) camera.y = 0;
    if (camera.x > worldBounds.w - camera.w) camera.x = worldBounds.w - camera.w;
    // (Assuming simple horizontal scrolling for now, keep Y fixed or clamped similarly)
    if (camera.y > worldBounds.h - camera.h) camera.y = worldBounds.h - camera.h;

    // 3. Animation Update
    if (animations.count(currentAnim)) {
        Animation& anim = animations[currentAnim];
        if (!anim.frames.empty()) {
            if (SDL_GetTicks() - lastFrameTime > anim.speed) {
                currentFrame = (currentFrame + 1) % anim.frames.size();
                lastFrameTime = SDL_GetTicks();
            }
        }
    }
}

void Game::render() {
    window.clear();

    // Render Player (Relative to Camera)
    if (animations.count(currentAnim) && !animations[currentAnim].frames.empty()) {
        SDL_Texture* tex = animations[currentAnim].frames[currentFrame];
        
        // Dest rect relative to screen
        SDL_Rect dst = { playerRect.x - camera.x, playerRect.y - camera.y, playerRect.w, playerRect.h };
        
        SDL_RenderCopy(window.getRenderer(), tex, nullptr, &dst);
    } else {
        // Fallback or "Loading" square if animation missing
        SDL_Rect dst = { playerRect.x - camera.x, playerRect.y - camera.y, playerRect.w, playerRect.h };
        SDL_SetRenderDrawColor(window.getRenderer(), 255, 0, 0, 255); // Red square
        SDL_RenderFillRect(window.getRenderer(), &dst);
    }

    // Debug: Draw World Bounds (simple line at end of world)
    SDL_SetRenderDrawColor(window.getRenderer(), 0, 255, 0, 255);
    int endLineX = worldBounds.w - camera.x;
    SDL_RenderDrawLine(window.getRenderer(), endLineX, 0, endLineX, window.getHeight());

    window.display();
}

void Game::clean() {
    for (auto& [name, anim] : animations) {
        for (SDL_Texture* tex : anim.frames) {
            SDL_DestroyTexture(tex);
        }
    }
    window.clean();
    IMG_Quit();
}

int Game::pickResolutionScale() {
    int w = window.getWidth();
    if (w < 800) return 1;
    if (w < 1600) return 2;
    return 4;
}

// loadTexture is now mostly a helper or deprecated in favor of loadAnimation
// but can keep it for single assets (like simple background)
SDL_Texture* Game::loadTexture(const std::string& type, const std::string& frameName) {
    // ... existing implementation if needed or remove ...
    return nullptr; 
}


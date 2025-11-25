#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include "mangement.h"
#include "game.h"

Game::Game(){
	eventloop();
}
Game::~Game(){
    SDL_DestroyTexture(playerFrame);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

}


// Pick PNG resolution based on window width
std::string pickResolution(int windowWidth) {
    if (windowWidth < 800) return "1x";
    if (windowWidth < 1600) return "2x";
    return "4x";
}

// Load texture from assets folder
SDL_Texture* loadTexture(SDL_Renderer* renderer, const std::string& basePath, 
                         const std::string& assetName, const std::string& frameName, int windowWidth) {
    std::string res = pickResolution(windowWidth);
    std::string fullPath = basePath + "/" + assetName + "/" + frameName + "_" + res + ".png";

    SDL_Surface* surface = IMG_Load(fullPath.c_str());
    if (!surface) return nullptr;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

int eventloop() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    int winW = 1280, winH = 720;
    SDL_Window* window = SDL_CreateWindow("MyGame",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        winW, winH, SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    // Load example player walk frame
    SDL_Texture* playerFrame = loadTexture(renderer, "assets/png", "player", "walk_000", winW);

    bool running = true;
    SDL_Event e;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (playerFrame) {
            SDL_Rect dst = {100, 100, 200, 200}; // manual scaling if needed
            SDL_RenderCopy(renderer, playerFrame, nullptr, &dst);
        }

        SDL_RenderPresent(renderer);
	}


    return 0;
}

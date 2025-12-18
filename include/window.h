#pragma once
#ifdef _WIN32
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <string>

class Window {
public:
    Window();
    ~Window();

    bool init(const char* title);
    void clean();

    void clear();
    void display();

    SDL_Renderer* getRenderer() const { return renderer; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int width = 0;
    int height = 0;
};

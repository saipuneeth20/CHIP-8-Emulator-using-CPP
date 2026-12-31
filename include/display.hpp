#pragma once
#include <SDL.h>
#include "../include/chip8.hpp"
class Display
{
    private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* texture = nullptr;
    public:
    Display ();
    ~Display ();
    void render(const Chip8& chip8);
};
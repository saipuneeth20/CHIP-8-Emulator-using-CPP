#pragma once
#include<atomic>
#include <array>
#include<cstdint>
#include <SDL.h>
#include "../include/chip8.hpp"
using RGBA = std::array<std::uint8_t, 4>;
class Display
{
    private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* texture = nullptr;
    RGBA foregroundColor = {255,255,255,255};
    RGBA backgroundColor = {0,0,0,255};
    SDL_AudioDeviceID audioDevice = 0;
    std::atomic<bool> soundActive{false};
    float audioPhase = 0.0f;
    static void audioCallback(
    void* userdata,
    Uint8* stream,
    int length);
    public:
    Display ();
    ~Display ();
    void render(const Chip8& chip8);
    void setForegroundColor(const RGBA& color);
    void setBackgroundColor(const RGBA& color);
    void setSoundActive(bool active);
};
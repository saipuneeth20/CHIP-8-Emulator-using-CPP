#include "../include/display.hpp"
#include <stdexcept>
#include <iostream>
//Constructor Initialisation.
Display::Display()
{
    if(SDL_Init(SDL_INIT_VIDEO)!=0)
    {
        throw std::runtime_error(SDL_GetError());
    }
    window = SDL_CreateWindow
    ("Chip-8 Emulator",
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    640,320,
    SDL_WINDOW_SHOWN);
    std::cout<<'\n'<<"SDL window created successfully!";
    if(window !=nullptr)
    {
    renderer = SDL_CreateRenderer
    (window,-1,SDL_RENDERER_SOFTWARE);
    std::cout<<'\n'<<"SDL renderer created successfully!";
    if(renderer!=nullptr)
    {
    texture = SDL_CreateTexture
    (renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_STREAMING,64,32);
    std::cout<<'\n'<<"SDL texture created successfully!";
    }
    }
    if(window == nullptr || renderer == nullptr||texture == nullptr)
    {
        std::string error = SDL_GetError();
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        throw std::runtime_error(error);
    }
}
Display::~Display()
{
    if(texture!=nullptr)
    {
    SDL_DestroyTexture(texture);
    texture = nullptr;
    }
    if (renderer != nullptr)
    {
    SDL_DestroyRenderer(renderer);
    renderer = nullptr;
    }
    if(window != nullptr)
    {
    SDL_DestroyWindow(window);
    window = nullptr;
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}
void Display::render(const Chip8& chip8)
{
    const auto& frameBuffer = chip8.getFrameBuffer();
    std::array<std::uint32_t, 64 * 32> pixelBuffer = {};
    SDL_PixelFormat* format = SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888);
    if (format == nullptr)
    {
        throw std::runtime_error(SDL_GetError());
    }
    for (std::size_t y = 0; y < 32; y++)
    {
        for (std::size_t x = 0; x < 64; x++)
        {
            std::uint8_t pixelValue = frameBuffer[y][x];
            std::size_t index = y * 64 + x;
            std::uint32_t pixel;
            if (pixelValue == 0)
            {
                pixel = SDL_MapRGBA(format, 0, 0, 0, 255);
            }
            else
            {
                pixel = SDL_MapRGBA(format, 255, 255, 255, 255);
            }
            pixelBuffer[index] = pixel;
        }
    }
    SDL_FreeFormat(format);
    if(SDL_UpdateTexture(texture,nullptr,pixelBuffer.data(),256)<0){throw std::runtime_error(SDL_GetError());}
    if(SDL_RenderClear(renderer)<0){throw std::runtime_error(SDL_GetError());}
    if(SDL_RenderCopy(renderer,texture,nullptr,nullptr)<0){throw std::runtime_error(SDL_GetError());}
    SDL_RenderPresent(renderer);
}
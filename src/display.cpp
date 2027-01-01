#include "../include/display.hpp"
#include <stdexcept>
#include <iostream>
#include <string>
void Display::audioCallback(
    void* userdata,
    Uint8* stream,
    int length)
{
    Display* display = static_cast<Display*>(userdata);

    float* samples = reinterpret_cast<float*>(stream);

    constexpr float frequency = 440.0f;
    constexpr float sampleRate = 44100.0f;
    constexpr float amplitude = 0.15f;

    int sampleCount = length / sizeof(float);

    for (int i = 0; i < sampleCount; i++)
    {
        if (display->soundActive.load())
        {
            samples[i] = (display->audioPhase < 0.5f)
                ? amplitude : -amplitude;

            display->audioPhase += frequency / sampleRate;

            if (display->audioPhase >= 1.0f)
            {
                display->audioPhase -= 1.0f;
            }
        }
        else
        {
            samples[i] = 0.0f;
            display->audioPhase = 0.0f;
        }
    }
}
//Constructor Initialisation.
Display::Display()
{
    // Initialise SDL video and audio.
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        throw std::runtime_error(SDL_GetError());
    }

    // Create window.
    window = SDL_CreateWindow(
        "Chip-8 Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640, 320,
        SDL_WINDOW_SHOWN
    );

    // Create renderer.
    if (window != nullptr)
    {
        renderer = SDL_CreateRenderer(
            window, -1, SDL_RENDERER_SOFTWARE
        );
    }

    // Create texture.
    if (renderer != nullptr)
    {
        texture = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_STREAMING,
            64, 32
        );
    }

    // Validate graphics resources.
    if (window == nullptr || renderer == nullptr || texture == nullptr)
    {
        std::string error = SDL_GetError();

        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        texture = nullptr;
        renderer = nullptr;
        window = nullptr;

        SDL_Quit();
        throw std::runtime_error(error);
    }

    std::cout << "\nSDL graphics initialized successfully!";

    // Configure audio.
    SDL_AudioSpec desired = {};
    desired.freq = 44100;
    desired.format = AUDIO_F32SYS;
    desired.channels = 1;
    desired.samples = 1024;
    desired.callback = audioCallback;
    desired.userdata = this;

    // Open audio device.
    audioDevice = SDL_OpenAudioDevice(
        nullptr, 0, &desired, nullptr, 0
    );

    if (audioDevice == 0)
    {
        std::string error = SDL_GetError();

        std::cerr << "\nSDL audio initialization failed: "
                << error << '\n';

        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        texture = nullptr;
        renderer = nullptr;
        window = nullptr;

        SDL_Quit();
        throw std::runtime_error(error);
    }

std::cout << "\nSDL audio initialized successfully!";
std::cout << "\nAudio device ID: " << audioDevice << '\n';

SDL_PauseAudioDevice(audioDevice, 0);
    // Start audio device.
    SDL_PauseAudioDevice(audioDevice, 0);

    std::cout << "\nSDL audio initialized successfully!";
}
Display::~Display()
{
    if (audioDevice != 0)
    {
        SDL_PauseAudioDevice(audioDevice, 1);
        SDL_CloseAudioDevice(audioDevice);
        audioDevice = 0;
    }
    if (texture != nullptr)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
    if (renderer != nullptr)
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}
void Display::setForegroundColor(const RGBA& color)
{
    foregroundColor = color;
}
void Display::setSoundActive(bool active)
{
    soundActive.store(active);
}
void Display::setBackgroundColor(const RGBA& color)
{
    backgroundColor = color;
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
                pixel = SDL_MapRGBA(format, backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]);
            }
            else
            {
                pixel = SDL_MapRGBA(format, foregroundColor[0], foregroundColor[1], foregroundColor[2], foregroundColor[3]);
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
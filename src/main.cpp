#include "../include/chip8.hpp" 
#include "../include/display.hpp"
#include<chrono>
#include<iostream>
#include<stdexcept>  //provides std::out_of_range
int mapSDLKey(SDL_Keycode key)
{
    switch(key)
    {
        case(SDLK_1):
        return 1;
        case(SDLK_2):
        return 2;
        case(SDLK_3):
        return 3;
        case(SDLK_4):
        return 12;
        case(SDLK_q):
        return 4;
        case(SDLK_w):
        return 5;
        case(SDLK_e):
        return 6;
        case(SDLK_r):
        return 13;
        case(SDLK_a):
        return 7;
        case(SDLK_s):
        return 8;
        case(SDLK_d):
        return 9;
        case(SDLK_f):
        return 14;
        case(SDLK_z):
        return 10;
        case(SDLK_x):
        return 0;
        case(SDLK_c):
        return 11;
        case(SDLK_v):
        return 15;
        default:
        return -1;
    }
}
int main(int argc, char* argv[]){
    Chip8 chip8;
    Display display;
    display.setForegroundColor({0, 0, 255, 255});
    display.setBackgroundColor({0, 0, 0, 255});
    std::string path = {"roms/Pong.ch8"};
    if(argc > 1){path = argv[1];}
    try
    {
        if(chip8.loadROM(path))
        {
            std::cout<<'\n'<<"ROM loading has executed!";
        }
        else
        {
            std::cerr<<"ROM loading has failed !!";
            return 2;
        }
    }
    catch(const std::exception& e)
    {
        std::cerr<<"Error: " << e.what() << '\n';
        return 1;
    }

    constexpr double cpuFrequency=555.0;
    constexpr double timerFrequency = 60.0;
    double cycleDuration = 1.0/cpuFrequency;
    double timerDuration = 1.0/timerFrequency;
    std::chrono::steady_clock::time_point previousTime = std::chrono::steady_clock::now();
    double accumulator = 0.0;
    double timerAccumulator = 0.0;
    bool running = true;
    SDL_Event event;
    while(running)
    {
        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsedTime = currentTime-previousTime; 
        accumulator+=elapsedTime.count();
        previousTime = currentTime;
        timerAccumulator += elapsedTime.count();
        while(timerAccumulator>=timerDuration)
        {
            chip8.updateTimers();
            timerAccumulator -= timerDuration;
        }
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_KEYDOWN)
            {
                SDL_Keycode key = event.key.keysym.sym;
                int chip8Key = mapSDLKey(key);
                if(chip8Key != -1)
                {
                    chip8.setKeyState(chip8Key , true);
                }
            }
            else if(event.type == SDL_KEYUP)
            {
                SDL_Keycode key = event.key.keysym.sym;
                int chip8Key = mapSDLKey(key);
                if(chip8Key != -1)
                {
                    chip8.setKeyState(chip8Key , false);
                }

            }
            else if(event.type == SDL_QUIT){running=false;}
        }
        while(accumulator>=cycleDuration)
        {
            chip8.cycle();
            accumulator -=cycleDuration;
        }
        display.setSoundActive(chip8.getSoundTimer() > 0);
        display.render(chip8);
    }
    std::cout<<'\n' <<"Successful excecution";
    return 0;
}
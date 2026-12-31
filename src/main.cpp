#include "../include/chip8.hpp" 
#include "../include/display.hpp"
#include<iostream>
#include <stdexcept>  //provides std::out_of_range
int main(int argc, char* argv[]){
    Chip8 chip8;
    Display display;
    std::string path = {"roms/Pong.ch8"};
    if(argc > 1){path = argv[1];}
    try
    {
        if(chip8.loadROM(path)){chip8.cycle();}else{std::cerr<<"ROM loading has failed !!";return 2;}
        display.render(chip8);
    }
    catch(const std::exception& e)
    {
        std::cerr<<"Error: " << e.what() << '\n';
        return 1;
    }
    bool running = true;
    SDL_Event event;
    while(running)
    {
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT){running=false;}
        }
    }
    std::cout <<"Successful excecution";
    return 0;
}
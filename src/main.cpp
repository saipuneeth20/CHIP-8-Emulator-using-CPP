#include "../include/chip8.hpp"
#include<iostream>
int main(){
    Chip8 chip8;
        if(chip8.loadROM("../roms/Pong.ch8")){
            std::cout<<"ROM file loaded successfully !!";
        }
        else {
            std::cout<<"ROM loading failed!!";
        }
    return 0;
}

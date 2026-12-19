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
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x050));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x051));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x055));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x200));
    chip8.reset();
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x050));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x051));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x055));
    std::cout<<'\n'<< std::hex << static_cast<unsigned int>(chip8.readMemory(0x200));
    return 0;
}

#include "../include/chip8.hpp"  //Access the chip8 class declaration.
#include <fstream>    //Read ROM files.
#include <vector>     //Temporarily store ROM bytes.
#include <string>     //Handle file paths.
#include <cstdint>    //Fixed-width integer types.
#include <algorithm>  //used for copying file contents.
#include <iostream>   //Used to print message on console.
#include <stdexcept>  //provides std::out_of_range

//Initialising 16 fontset data
constexpr std::array<std::uint8_t , 80>fontSet = 
{
    0xf0, 0x90, 0x90, 0x90, 0xf0, //0
    0x20, 0x60, 0x20, 0x20, 0x70, //1
    0xf0, 0x10, 0xf0, 0x80, 0xf0, //2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, //3
    0x90, 0x90, 0xF0, 0x10, 0x10, //4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, //5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, //6
    0xF0, 0x10, 0x20, 0x40, 0x40, //7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, //8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, //9
    0xF0, 0x90, 0xF0, 0x90, 0x90, //A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, //B
    0xF0, 0x80, 0x80, 0x80, 0xF0, //C
    0xE0, 0x90, 0x90, 0x90, 0xE0, //D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, //E
    0xF0, 0x80, 0xF0, 0x80, 0x80  //F
};
//Implimenting the constructor
Chip8::Chip8(): pc(0x200)
{
    loadFont();
    reset();
}
//loading the fontset to the memory at the address - 0x50
void Chip8::loadFont()
{
std::copy(fontSet.begin(),fontSet.end(),memory.begin()+0x50);
}

bool Chip8::loadROM(const std::string& path){
    // Open in binary mode and seek to the end immediately
    std::ifstream file(path, std::ios::binary|std::ios::ate);
    if(!file.is_open()){
        std::cout<<"failed at the opening!!";
        return false;
    }
    // check the postion of the file
    std::streampos pos = file.tellg();
    if(pos == std::streampos(-1)){
        std::cout<<"Failed to check the position of the file";
        return false;
    }
    // checks the size of the file
    std::streamsize size = pos;
    //Reject empty files and files exceeding 3584 bytes
    if(size<=0 || size>3584){
        std::cout<<"rejected invalid size files!!";
        return false;
    }
    // Return to the beggining and check whether seeking succeded
    file.seekg(0 , std::ios::beg);
    if(!file){
        std::cout<<"failed to return to beggining and to check seeking!!";
        return false;
    }
    // Temporary Buffer allocation and reading the ROM.
    std::vector<std::uint8_t> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()),size);
    if(!file || file.gcount() != size){
        std::cout<<"failed at temporary buffer alocation and reading the rom";
       return false;
    }
    //Copy the bufer into chip8 memory
    std::copy(buffer.begin(), buffer.end(),memory.begin()+0x200);
    pc = 0x200;
    return true;
}
// Reading the memory of chip-8
std::uint8_t Chip8::readMemory(std::uint16_t address) const
{
    if(address>=memory.size())
    {
        throw std::out_of_range("memory address out of range!");
    }
    return memory[address];
}
//reset function defination
void Chip8::reset()
{
    memory.fill(0);
    stack.fill(0);
    registers.fill(0); 
    pc={0x200};
    i={};
    sp={};
    delayTimer={};
    soundTimer={};
    keypad.fill(0);
    for(int i =0 ; i<32 ; i++ ){
        frameBuffer[i].fill(0);
    }
    //loading the fontset to the memory at the address - 0x50
    loadFont();
}


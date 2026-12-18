#include "../include/chip8.hpp"  //Access the chip8 class declaration
#include <fstream>    //Read ROM files
#include <vector>     //Temporarily store ROM bytes
#include <string>     //Handle file paths
#include <cstdint>    //Fixed-width integer types
#include <algorithm>  //used for copying file contents
#include <iostream>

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


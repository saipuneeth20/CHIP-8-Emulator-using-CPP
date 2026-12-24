#include "../include/chip8.hpp"
#include<iostream>
#include <stdexcept>  //provides std::out_of_range
int main(int argc, char* argv[]){
    Chip8 chip8;
    std::string path = {};
    if(argc < 2){std::cerr<<"the user did not provide a path!"; return 1;}else{path = argv[1];}
    try
    {
    if(chip8.loadROM(path)){chip8.cycle();}else{std::cerr<<"ROM loading has failed !!";return 2;}
    }
    catch(const std::exception& e)
    {
        std::cerr<<"Error: " << e.what() << '\n';
        return 1;
    }
    std::cout <<"Successful excecution";
    return 0;
}
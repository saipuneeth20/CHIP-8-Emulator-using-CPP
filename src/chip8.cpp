#include "../include/chip8.hpp"  //Access the chip8 class declaration.
#include <fstream>    //Read ROM files.
#include <vector>     //Temporarily store ROM bytes.
#include <string>     //Handle file paths.
#include <cstdint>    //Fixed-width integer types.
#include <algorithm>  //used for copying file contents.
#include <iostream>   //Used to print message on console.
#include <stdexcept>  //provides std::out_of_range
#include <random>     //provides with random number with provided seed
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
Chip8::Chip8():gen(std::random_device{}())
{
    reset();
}
//loading the fontset to the memory at the address - 0x50
void Chip8::loadFont()
{
std::copy(fontSet.begin(),fontSet.end(),memory.begin()+0x50);
}
//the defination of the function loadROM(const std::string& path);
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
//writing the memory of chip-8
void Chip8::writeMemory(std::uint16_t address, std::uint8_t value)
{
    if(address>=memory.size())
    {
        throw std::out_of_range("memory address out of range!");
    }
    memory[address] = value;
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
//Fetching Opcode from pc
std::uint16_t Chip8::fetchOpcode()
{
    if(static_cast<std::uint32_t>(pc) + 2 > 4096)
    {throw std::runtime_error("pc out of bounds during fetch!");}
    std::uint16_t opcode = 
    static_cast<std::uint16_t> (readMemory(pc))<<8 | readMemory(pc+1);
    return opcode;
}
//execution cycle implementation.
void Chip8::cycle()
{
    std::uint16_t opcode = fetchOpcode();
    pc +=2 ;
    executeOpcode(opcode);
}
//Timer implimentation
void Chip8::updateTimers()
{
    if(delayTimer>0){--delayTimer;}
    if(soundTimer>0){--soundTimer;}
}
std::uint8_t Chip8::getSoundTimer()const
{
    return soundTimer;
}
//return the register value.
std::uint8_t Chip8::getRegister(std::uint8_t index )const
{
    return registers[index];
}
//set the index register value.
void Chip8::setIndexRegister(std::uint16_t value)
{
    i = value;
}
//get the register value.
std::uint16_t Chip8::getIndexRegister()const
{
    return i;
}
//identifies the instruction and performs the corresponding operation.
void Chip8::executeOpcode(std::uint16_t opcode)
{
    std::uint8_t instruction = opcode >> 12 & 0x0f; // 6xnn
    std::uint8_t x = opcode >> 8 & 0x0f;
    std::uint8_t y = opcode >> 4 & 0x0f ;
    std::uint8_t nn = opcode & 0xff;
    std::uint16_t nnn = opcode & 0xfff;
    std::uint8_t n = opcode & 0x0f;
    switch(instruction)
    {
    case(0x06)://Set register VX to the immediate value NN.
    registers[x] = nn;
    break;
    case(0x07)://Add immediate value NN to register VX (8-bit wraparound).
    registers[x] = registers[x]+nn;
    break;
    case(0x0a)://Load the 12-bit address NNN into index register I.
    i = nnn;
    break;
    case(0x0b):
    pc = nnn+ registers[0];
    break;
    case(0x01):// Jump to memory address NNN by updating the program counter (PC).
    pc = nnn;
    break;
    case(0x03)://Skip the next instruction if register VX equals NN.
    if(registers[x]==nn)
    {
        pc+=2;
    }break;
    case(0x04)://Skip the next instruction if register VX does not equal NN.
    if(registers[x]!=nn)
    {
        pc+=2;
    }break;
    case(0x05)://Skip the next instruction if VX equals VY.
    if(n==0){if(registers[x] == registers[y])
    {
        pc += 2;
    }}else{throw std::runtime_error("invalid opcode encoding.!");}break;
    case(0x09)://Skip the next instruction if VX does not equal VY.
    if(n==0){if(registers[x] != registers[y])
    {
        pc += 2;
    }}else{throw std::runtime_error("invalid opcode encoding.!");}break;
    case(0x08):
        switch(n)
        {
        case(0x0):// 8XY0: Copy the value of VY into VX.
        registers[x]=registers[y];
        break;
        case(0x1):// 8XY1: Perform bitwise OR between VX and VY.
        registers[x]=registers[x]|registers[y];
        break;
        case(0x2):// 8XY2: Perform bitwise AND between VX and VY.
        registers[x]=registers[x]&registers[y];
        break;
        case(0x3):// 8XY3: Perform bitwise XOR between VX and VY.
        registers[x]=registers[x]^registers[y];
        break;
        case(0x4):// 8XY4: Add VY to VX and set VF if a carry occurs.
        {std::uint16_t checksum=registers[x]+registers[y];
        if(checksum > 255)
        {
        registers[0xf]=1;
        }
        else{registers[0xf]=0;}
        registers[x]=checksum;
        break;}
        case(0x5):// 8XY5: Subtract VY from VX and set VF if no borrow occurs.
        {
        std::uint8_t result =registers[x]-registers[y];
        if(registers[x]<registers[y])
        {
        registers[0xf]=0;
        }
        else{registers[0xf]=1;}
        registers[x]=result;
        break;}
        case(0x6):// 8XY6: Shift VX right by one bit and store the shifted-out bit in VF.
        {std::uint8_t lsb = registers[x] & 0x01;
        registers[0xf]=lsb;
        registers[x]= registers[x]>>1;
        break;}
        case(0x7):// 8XY7: Subtract VX from VY, store the result in VX, and set VF if no borrow occurs.
        {std::uint8_t result =registers[y]-registers[x];
        if(registers[y]>=registers[x])
        {
        registers[0xf]=1;
        }
        else{registers[0xf]=0;}
        registers[x]=result;
        break;}
        case(0xe):
        {std::uint8_t msb = registers[x] & 0x80;
        registers[0xf]=msb>>7;
        registers[x]= registers[x]<<1;
        break;}
        default:
        throw std::runtime_error("Invalid Opcode error : 8XYN family!");
        }
    break;
    case(0x02):// 2NNN: Save the return address and jump to subroutine NNN.
    if(sp<stack.size()){stack[sp]=pc;
    sp++;
    pc = nnn;}
    else{throw std::runtime_error("stack over flow : 2NNN");}
    break;
    case(0x0):// Decode instructions beginning with 0NNN.
        switch(nn)
        {
        case(0xee):// 00EE: Return from the current subroutine using the stack.
        if(sp>0){sp--;
        pc = stack[sp];}
        else{throw std::runtime_error("stack underflow: 00EE");}
        break;
        case(0xe0):// 00E0: Clear all pixels in the display framebuffer.
        for(auto& row : frameBuffer){
        row.fill(0);
        }
        break;
        default:
        throw std::runtime_error("Invalid Opcode : 00NN family!");
        }
    break;
    case(0x0c):// CXNN: Generate a random byte, AND it with NN, and store the result in VX.
    {
    std::uniform_int_distribution<int> dist(0,255);
    std::uint8_t randomnum = dist(gen);
    registers[x]= randomnum & nn;
    break;}
    case(0x0d):// DXYN: Draw an N-row sprite at VX, VY using XOR and detect collisions.
    {
    std::uint8_t hpos = registers[x];
    std::uint8_t vpos = registers[y];
    std::uint8_t height = n;
    registers[0xf] = 0 ;
    if(static_cast<std::uint32_t>(i)+height>4096)
    {throw std::runtime_error("sprite memory inaccessible outof bounds!");}
    for(int row = 0 ; row < height ; row++)
    {
    std::uint8_t spriteByte =readMemory(i+row);
    for(int bit=7 ; bit>=0 ; bit--){
    int pixel = spriteByte >> bit & 0x1;
    int hoffset = 7 - bit;
    int xcordinate = (hpos + hoffset) % 64;
    int ycordinate = (vpos + row) % 32;
    if(pixel == 1){
        if(frameBuffer[ycordinate][xcordinate]==1){
            registers[0x0f]=1;
        }
        frameBuffer[ycordinate][xcordinate] = frameBuffer[ycordinate][xcordinate] ^1;
    }}}break;}
    case (0x0E):
    switch (nn)
    {
        case 0x9E: // Skip next instruction if key VX is pressed.
        {
            std::size_t index = registers[x];

            if (index >= keypad.size())
                throw std::runtime_error("Keypad index out of bounds!");

            if (keypad[index] == 1)
                pc += 2;

            break;
        }

        case 0xA1: // Skip next instruction if key VX is not pressed.
        {
            std::size_t index = registers[x];

            if (index >= keypad.size())
                throw std::runtime_error("Keypad index out of bounds!");

            if (keypad[index] == 0)
                pc += 2;

            break;
        }

        default:
            throw std::runtime_error("Invalid opcode: EXNN family!");
    }

    break;
    case(0x0f):
        switch(nn)
        {
        case(0x07):// Copy the current delay timer value into VX.
        registers[x]=delayTimer;
        break;
        case(0x0a):// Wait for a key press and store the pressed key index in VX.
        {
        bool flag = false;
        for(int i = 0 ; i <= 15 ; i++){
        if(keypad[i] == 1){
            registers[x] = i;
            flag = true;
            break;}
        }
        if(flag == false){
        pc -= 2;
        }}
        break;
        case(0x15):// Set the delay timer to the value stored in VX.
        delayTimer = registers[x];
        break;
        case(0x18):
        soundTimer= registers[x];
        break;
        case(0x1e):// Add VX to the index register I.
        i = (registers[x] + i) & 0x0fff;
        break;
        case(0x29):// Set I to the memory address of the font sprite for the character in VX.
        {
        std::uint8_t chr = registers[x];
        if(chr > 0x0f){throw std::runtime_error("sprite memory out of bounds!");}
        else{std::uint16_t adr = 0x50 +(chr*5);
        i = adr;}
        break;
        }
        case(0x33):// Convert VX into BCD and store its hundreds, tens, and units digits in memory.
        {
        int value = registers[x];
        int hundreds = value/100;
        int tens = (value%100)/ 10 ;
        int single = value % 10;
        if(i+3>4096){throw std::runtime_error("BCD conversion failed couldn't write : out of bounds!");}
        writeMemory(i,hundreds);
        writeMemory(i+1,tens);
        writeMemory(i+2,single);
        break;}
        case(0x55)://Store registers V0 through Vx
        if(static_cast<std::uint32_t>(i)+(x+1)>4096){throw std::runtime_error("unable to store/write registers : out of bounds!");}
        for(int li =0 ; li<=x ; li++)
        {
            writeMemory(i,registers[li]);
            i++;
        }
        break;
        case(0x65):
        if(static_cast<std::uint32_t>(i)+(x+1)>4096)
        {throw std::runtime_error("unable to store/read registers : out of bounds!");}
        for(int li = 0; li<=x ; li++){
        registers[li]=readMemory(i);
        i++;
        }
        break;
        default:
        throw std::runtime_error("Invalid Opcode : FXNN family!");
        }
    break;   
    default:
    throw std::runtime_error("Invalid/unsupported opcode!");
    }   
} 
const std::array<std::array<std::uint8_t, 64>, 32>& Chip8::getFrameBuffer()const
{
    return frameBuffer;
}
void Chip8::setKeyState(std::uint8_t key, bool pressed)
{
    if(key<keypad.size())
    {
        keypad[key] = pressed ? 1 : 0;
    }
    else{throw std::out_of_range("Invalid CHIP-8 key");}
}

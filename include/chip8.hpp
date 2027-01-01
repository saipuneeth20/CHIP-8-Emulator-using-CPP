#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <random>
class Chip8{
private:
    std::array<std::uint8_t, 4096> memory = {};
    std::array<std::uint8_t, 16> registers = {};
    std::array<std::uint16_t , 16> stack ={};
    std::uint16_t pc = {};
    std::uint16_t i = {}; 
    std::uint8_t sp = {};
    std::uint8_t delayTimer = {};
    std::uint8_t soundTimer = {};
    std::array<std::array<std::uint8_t, 64> , 32>frameBuffer ={};
    std::array<std::uint8_t , 16>keypad ={}; 
    std::mt19937 gen;
    void loadFont();
public:
Chip8();
void setIndexRegister(std::uint16_t value);
std::uint16_t getIndexRegister()const;
bool loadROM(const std::string& path);
void writeMemory(std::uint16_t address, std::uint8_t value);
std::uint8_t readMemory(std::uint16_t address) const;
std::uint8_t getRegister(std::uint8_t index)const;
void updateTimers();
std::uint8_t getSoundTimer() const;
const std::array<std::array<std::uint8_t, 64>, 32>& getFrameBuffer()const;
void setKeyState(std::uint8_t key, bool pressed);
std::uint16_t fetchOpcode();
void executeOpcode(std::uint16_t opcode);
void cycle();
void reset();
};

                    
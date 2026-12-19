#include <array>
#include <cstdint>
#include <string>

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
public:
Chip8();
bool loadROM(const std::string& path);
void loadFont();
std::uint8_t readMemory(std::uint16_t address) const;
void reset();
};


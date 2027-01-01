# CHIP-8 Emulator

A CHIP-8 interpreter written in C++17 using SDL2. This project explores low-level programming concepts, virtual CPU architecture, instruction decoding, memory management, graphics rendering, keyboard input, and audio.

## Features

- **CPU Emulation:** CHIP-8 instruction fetch, decode, and execution cycle.
- **Memory Management:** 4 KB memory with ROM loading and boundary validation.
- **Registers and Stack:** 16 general-purpose registers and a 16-level stack.
- **Instruction Set:** Arithmetic, logical, control-flow, stack, timer, keypad, and graphics instructions.
- **Graphics:** 64 × 32 monochrome display with configurable foreground and background RGBA colours.
- **Keyboard Input:** CHIP-8 keypad mapped to the computer keyboard.
- **Timers:** Delay and sound timers operating at approximately 60 Hz.
- **Audio:** Generated square-wave beep using SDL2 audio.
- **ROM Loading:** Load ROM files through command-line arguments.
- **Error Handling:** Validation for ROM loading, memory boundaries, and unsupported instruction encodings.

## Technologies

- C++17
- SDL2
- GCC
- Linux / Ubuntu (WSL2 supported)

## Project Structure

```text
CHIP-8/
├── include/
│   ├── chip8.hpp
│   └── display.hpp
├── src/
│   ├── chip8.cpp
│   ├── display.cpp
│   └── main.cpp
├── roms/
├── build.sh
├── .gitignore
├── LICENSE
└── README.md
```

## Requirements

- C++17-compatible compiler (GCC recommended)
- SDL2 development libraries
- SDL2 configuration utility (`sdl2-config`)

On Ubuntu:

```bash
sudo apt update
sudo apt install build-essential libsdl2-dev
```

## Build

Clone the repository and navigate into the project directory.

```bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
cd CHIP-8
```

Build the emulator:

```bash
./build.sh
```

## Run

Run a ROM using its path:

```bash
./chip8 roms/Pong.ch8
```

You can also provide another ROM:

```bash
./chip8 path/to/your_rom.ch8
```

## Keyboard Mapping

The CHIP-8 hexadecimal keypad is mapped as follows:

```text
CHIP-8 Keypad       Computer Keyboard

1 2 3 C             1 2 3 4
4 5 6 D             Q W E R
7 8 9 E             A S D F
A 0 B F             Z X C V
```

## Display and Audio

The emulator uses SDL2 for window creation, rendering, keyboard events, and audio output.

- Internal display resolution: 64 × 32 pixels.
- Configurable foreground and background RGBA colours.
- Sound output generated when the CHIP-8 sound timer is active.

## Learning Objectives

This project was developed to gain practical experience with:

- CPU instruction cycles and opcode decoding.
- Bitwise operations and binary representation.
- Memory addressing and data structures.
- Stack operations and register management.
- Timing and execution loops.
- Event-driven keyboard input.
- Graphics and audio integration using SDL2.
- C++ resource management and error handling.

## Current Status

**Core implementation and SDL2 integration completed.**

The emulator successfully builds and runs CHIP-8 ROMs, including Pong. Core CPU execution, graphics, keyboard input, timers, and audio have been integrated.

## License

See [LICENSE](LICENSE) for details.
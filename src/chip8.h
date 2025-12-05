#include <iostream>
#include <chrono>
#include <random>
#include <cstdint>
#include <fstream>
#include <string>
#include <string.h>
#ifndef CHIP8_H
#define CHIP8_H
#define VIDEO_WIDTH 64
#define VIDEO_HEIGHT 32

constexpr uint32_t START_ROM_ADDRESS = 0x200;
constexpr uint32_t FONTSET_START_ADDRESS = 0x50;
const unsigned int FONTSET_SIZE = 80;

uint8_t fontset[FONTSET_SIZE] =
{
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};
class chip8 {
private:
    std::default_random_engine randGen;
    std::uniform_int_distribution<uint8_t> randByte;
    uint8_t registers[16]{};
    uint8_t memory[4096]{};
    uint16_t pc{};
    uint16_t stack[16]{};
    uint16_t index{};
    uint8_t sp{};
    uint8_t delayTimer{};
    uint8_t soundTimer{};
    uint8_t keypad[16]{};
    uint32_t video[VIDEO_WIDTH * VIDEO_HEIGHT]{};
    uint16_t opcode{};
public:
    chip8();
    void loadROM(const std::string& filename);
    void test();

    // chip8 has 34 different opcodes listed here: http://devernay.free.fr/hacks/chip8/C8TECH10.HTM
    void OP_00E0(); // clears screen
    void OP_00EE(); // RET
    void OP_1NNN(); // JP addr
    void OP_2NNN(); // call addr
    void OP_3XKK(); // SE Vx, byte skip next instruction if Vx == byte
    void OP_4XKK(); // SNE Vx, byte skip next instruction if
    void OP_5XY0(); // SE Vx, Vy skip next instruction if Vx == Vy
    void OP_6XKK(); // LD Vx, byte set Vx = byte
    void OP_7XKK(); // ADD Vx, byte set Vx = V
    void OP_8XY0(); // LD Vx, Vy set Vx = Vy
    void OP_8XY1(); // OR Vx, Vy set Vx = Vx OR Vy
    void OP_8XY2(); // AND Vx, Vy set Vx = Vx and Vy
    void OP_8XY3(); // XOR Vx, Vy set Vx = Vx XOR Vy
    void OP_8XY4(); // ADD Vx, Vy set Vx = Vx + Vy set Vf = carry
    void OP_8XY5(); // SUB Vx, Vy set Vx = Vx - Vy
    void OP_8XY6(); // SHR Vx {, Vy} set Vx = Vy SHR 1
    void OP_8XY7(); // SUBN Vx, Vy set Vx = Vy - Vx
    void OP_8XYE(); // SHL Vx {, Vy} set V
    void OP_9XY0(); // SNE Vx, Vy skip next instruction if Vx != Vy
    void OP_ANNN(); // LD I, addr set I = addr
    void OP_BNNN(); // JP V0, addr jump to location addr + V
    void OP_CXKK(); // RND Vx, byte set Vx = random byte AND kk
    void OP_DXYN(); // DRW Vx, Vy, nibble display n
    void OP_EX9E(); // SKP Vx skip next instruction if key with the value of Vx is pressed
    void OP_EXA1(); // SKNP Vx skip next instruction if key with the
    void OP_FX07(); // LD Vx, DT set Vx = delay timer value
    void OP_FX0A(); // LD Vx, K wait for a key press
    void OP_FX15(); // LD DT, Vx set delay timer = Vx
    void OP_FX18(); // LD ST, Vx set sound timer = Vx
    void OP_FX1E(); // ADD I, Vx set I = I +
    void OP_FX29(); // LD F, Vx set I = location of sprite for digit Vx
    void OP_FX33(); // LD B, Vx store BCD representation of V
    void OP_FX55(); // LD [I], Vx store registers V0 through Vx in memory starting at location I
    void OP_FX65(); // LD Vx, [I] read registers V0



};

#endif
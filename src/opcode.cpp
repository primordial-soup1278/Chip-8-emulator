#include "chip8.h"

void chip8::OP_00E0() {
    memcpy(video, 0, sizeof(video));
}

void chip8::OP_00EE() {
    sp--;
    pc = stack[sp];
}

void chip8::OP_1NNN() {
    // extracting the 12 bit address from the opcode
    uint16_t address = opcode & 0x0FFF;
    pc = address;
}

void chip8::OP_2NNN() {
    uint16_t address = opcode & 0x0FFF;
    stack[sp] = pc;
    sp++;
    pc = address;
}

void chip8::OP_3XKK() {
    // extracting the x
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    // extracting the kk
    uint8_t kk = (opcode & 0x0FFu);

    if (registers[Vx] == kk) {
        pc += 2;
    }
}

void chip8::OP_4XKK() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t kk = (opcode & 0x0FFu);

    if(registers[Vx] != kk) {
        pc += 2;
    }
}

void chip8::OP_5XY0() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if(registers[Vx] == registers[Vy]) {
        pc += 2;
    }
}

void chip8::OP_6XKK() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t kk = (opcode & 0x0FFu);
    registers[Vx] = kk;
}

void chip8::OP_7XKK() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t kk = (opcode & 0x00FFu);

    registers[Vx] += kk;
}

void chip8::OP_8XY0() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] = registers[Vy];
}

void chip8::OP_8XY1() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] = (registers[Vx] | registers[Vy]);
}

void chip8::OP_8XY2() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] &= registers[Vy];
}

void chip8::OP_8XY3() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] ^= registers[Vy];
}

/*
The values of Vx and Vy are added together. If the result is greater than 8 bits (i.e., > 255,) 
VF is set to 1, otherwise 0. Only the lowest 8 bits of the result are kept, and stored in Vx.
This is an ADD with an overflow flag. If the sum is greater than what can fit into a byte (255), register VF will be set to 1 as a flag.
*/
void chip8::OP_8XY4() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    uint16_t sum = registers[Vx] + registers[Vy];
    // chip8 stores carry in Vf which is index 0xF
    if (sum > 255u) {
        registers[0xF] = 1;
    }
    else {
        registers[0xF] = 0;
    }

    registers[Vx] = (sum & 0x00FFu);
}

/*
Set Vx = Vx - Vy, set VF = NOT borrow.
If Vx > Vy, then VF is set to 1, otherwise 0. Then Vy is subtracted from Vx, and the results stored in Vx.
*/
void chip8::OP_8XY5() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if(registers[Vx] > registers[Vy]) {
        registers[0xF] = 1;
    }
    else {
        registers[0xF] = 0;
    }

    registers[Vx] -= registers[Vy];
}
/*
Set Vx = Vx SHR 1.
If the least-significant bit of Vx is 1, then VF is set to 1, otherwise 0. Then Vx is divided by 2.
A right shift is performed (division by 2), and the least significant bit is saved in Register VF.
*/
void chip8::OP_8XY6() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    registers[0xF] = (registers[Vx] & 0x01u);
    registers[Vx] = (registers[Vx]) >> 1;
}
/*
Set Vx = Vy - Vx, set VF = NOT borrow.
If Vy > Vx, then VF is set to 1, otherwise 0. Then Vx is subtracted from Vy, and the results stored in Vx.
*/
void chip8::OP_8XY7() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if(registers[Vy] > registers[Vx]) {
        registers[0xF] = 1;
    }
    else {
        registers[0xF] = 0;
    }
   
    registers[Vx] -= registers[Vy];
}



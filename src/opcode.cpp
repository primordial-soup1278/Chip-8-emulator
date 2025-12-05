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
    uint16_t address = opcode & 0x0FFFu;
    pc = address;
}

void chip8::OP_2NNN() {
    uint16_t address = opcode & 0x0FFFu;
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


/*
Set Vx = Vx SHL 1.
If the most-significant bit of Vx is 1, then VF is set to 1, otherwise to 0. Then Vx is multiplied by 2.
A left shift is performed (multiplication by 2), and the most significant bit is saved in Register VF.
*/
void chip8::OP_8XYE() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    registers[0xF] = (registers[Vx] >> 7u);

    registers[Vx] <<= 1;
}

void chip8::OP_9XY0() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if (registers[Vx] == registers[Vy]) {
        pc += 2;
    }
}

void chip8::OP_ANNN() {
    uint16_t addr = (opcode & 0x0FFFu);
    index = addr;
}

// jump to address = address + V0
// v0 is index 0 in registers
void chip8::OP_BNNN() {
    uint16_t addr = (opcode & 0x0FFFu);

    pc = registers[0] + addr;
}

void chip8::OP_CXKK() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t kk = (opcode & 0x00FFu);
    registers[Vx] = randByte(randGen) & kk;
}

/*
Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = collision.
We iterate over the sprite, row by row and column by column. We know there are eight columns because 
a sprite is guaranteed to be eight pixels wide.
If a sprite pixel is on then there may be a collision with what’s already being displayed, so we check if our screen 
pixel in the same location is set. If so we must set the VF register to express collision.
Then we can just XOR the screen pixel with 0xFFFFFFFF to essentially XOR it with the sprite pixel (which we now know is on). 
We can’t XOR directly because the sprite pixel is either 1 or 0 while our video pixel is either 0x00000000 or 0xFFFFFFFF.
*/
void chip8::OP_DXYN() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    uint8_t height = (opcode & 0x000Fu);

    // wraps around the screen if beyond the bounday
    uint8_t xpos = registers[Vx] % VIDEO_WIDTH;
    uint8_t ypos = registers[Vy] % VIDEO_HEIGHT;

    registers[0xF] = 0;

    for (unsigned int row = 0; row < height; row++) {
        uint8_t sprite_byte = memory[index + row];

        for(unsigned int col = 0; col < 8; col++) {
            uint8_t sprite_pixel = sprite_byte & (0x80u >> col);
            uint32_t* screen_pixel =  &video[(ypos + row) * VIDEO_WIDTH + (xpos + col)];
            if (sprite_pixel) {
                // screen pixel also on 
                if(*screen_pixel == 0xFFFFFFFF) {
                    registers[0xF] = 1;
                }

                // means xoring it w/ sprite pixel
                // can't xor directly w/ sprite pixel cause 8 bit
                // either 0x00000000 or 0xFFFFFFFF
                *screen_pixel ^= 0xFFFFFFFF;
            }
        }
    }
}

void chip8::OP_EX9E() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    if(keypad[registers[Vx]]) {
        pc += 2;
    }
}

void chip8::OP_EXA1() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    if(!keypad[registers[Vx]]) {
        pc +=2;
    }
}

void chip8::OP_FX07() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    
    registers[Vx] = delayTimer;
}

void chip8::OP_FX0A() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    bool pressed = false;

    for (int i = 0 ; i < 16; i++) {
        if (keypad[i]) {
            registers[Vx] = i;
            pressed = true;
            break;
        }
    }

    if (!pressed)
        pc -= 2;
}

void chip8::OP_FX15() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;

    delayTimer = registers[Vx];
}

void chip8::OP_FX18() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;

    soundTimer = registers[Vx];
}

void chip8::OP_FX1E() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;

    index += registers[Vx];
}

void chip8::OP_FX29() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;
    uint8_t digit = registers[Vx];

    index = FONTSET_START_ADDRESS + (digit * 5);
}

void chip8::OP_FX33() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;
    
    memory[index + 2] = registers[Vx] % 10;
    memory[index + 1] = (registers[Vx] / 10) % 10;
    memory[index] = (registers[Vx] / 100) % 10;
}

void chip8::OP_FX55() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;

    for (uint8_t i = 0; i <= Vx; i++) {
        memory[index + i] = registers[i];
    }
}

void chip8::OP_FX65() {
    uint8_t Vx = (opcode & 0x0F00U) >> 8U;

    for (uint8_t i = 0; i <= Vx; i++) {
        registers[i] = memory[index + i];
    }
}



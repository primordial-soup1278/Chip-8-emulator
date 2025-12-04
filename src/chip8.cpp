#include "chip8.h"

void chip8::test()  {
    std::cout << "Chip-8 test func called!" << std::endl;
}
chip8::chip8() : randGen(std::chrono::system_clock::now().time_since_epoch().count()) {
    // this is where ROMS first instrction is 
    pc = START_ROM_ADDRESS;
    // loading fontset into memory

    for (int i = 0; i < FONTSET_SIZE; i++) {
        memory[FONTSET_START_ADDRESS + i] = fontset[i];
    }
    randByte = std::uniform_int_distribution<uint8_t>(0, 255U); 
}


void chip8::loadROM(const std::string& filename) {
    // openning the file in as a stream of binary and moving file pointer to end
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if(file.is_open()) {
        
        // allocate a buffer to hold the contents of the file
        std::streampos size = file.tellg();
        char* buffer = new char[size];

        // go to beginning of file and fill the buffer with data
        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        // load content of buffer into chip8 memory
        for(int i = 0; i < size; i++) {
            memory[START_ROM_ADDRESS + i] = buffer[i];
        }

        delete[] buffer;

    }
}



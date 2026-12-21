//64 mB RAM
//Each block = 64Byte

// DRAM specification:
// banks: 16
// Column size: 64 B
// # Columns per row: 128
// # Rows per bank: 512
// Bank capacity total: 4 MiB
// # Banks: 16
// RAM capacity total: 64 MiB
#ifndef RISC_V_CPU_SIMULATOR_RAM_H
#define RISC_V_CPU_SIMULATOR_RAM_H
#include <cstdint>
#include<vector>

constexpr int RAM_LATENCY = 100;
constexpr int BUS_TRANSFER_CYCLES = 5;

using namespace std;
struct bank
{
    int id;
    uint8_t data_stored_in_bank [512][8192];
};

class RAM {
public:
    int ram_latency = RAM_LATENCY;
    int bus_transfer_cycles = BUS_TRANSFER_CYCLES;
    bank memory[16];
    RAM() { //initialize
        for (int i=0; i<16; i++) {
            memory[i].id = i;
            for (int row=0; row<512; row++) {
                for (int byte = 0; byte < 8192; byte++) {
                    memory[i].data_stored_in_bank[row][byte] = 0b0;
                }
            }
        }
    }

    // rewrite ports below to fit the new layout

    uint8_t readCell(uint32_t address) {
        uint32_t row = address / (8192 * 16);
        uint32_t bank = (address / 8192) % 16;
        uint32_t offset = address % 8192;
        return memory[bank].data_stored_in_bank[row][offset];
    }

    void writeCell(uint32_t address, uint8_t data) {
        uint32_t row = address / (8192 * 16);
        uint32_t bank = (address / 8192) % 16;
        uint32_t offset = address % 8192;
        memory[bank].data_stored_in_bank[row][offset] = data;
    }


    //functions below are for debug only
    void loadCommands(const uint32_t commands[], uint32_t count, uint32_t startAddr = 0){
        uint32_t addr = startAddr;
        for(uint32_t i = 0; i < count; i++)
        {
            uint32_t cmd = commands[i];
            writeCell(addr, cmd & 0xff);
            writeCell(addr+1, (cmd >> 8) & 0xff);
            writeCell(addr+2, (cmd >> 16) & 0xff);
            writeCell(addr+3, (cmd >> 24) & 0xff);
            addr += 4;
        }
    }

};
#endif //RISC_V_CPU_SIMULATOR_RAM_H

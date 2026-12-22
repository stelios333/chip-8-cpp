#pragma once

#include <cstdint>
#include <string>
#include <chrono>
#include "audio.h"


struct DebugInfo {
    uint16_t* stack; //16 16bit values can be stored in stack
    uint16_t* I;
    uint16_t* pc;
    uint8_t* V; 
    uint16_t* keypad;
};

typedef struct {
    uint8_t ram[4096];

    uint8_t V[16];

    uint16_t I;
    uint16_t PC;

    uint16_t stack[16];
    uint8_t SP;

    uint8_t delay_timer;
    uint8_t sound_timer;

    bool display[64 * 32];

    uint16_t keypad;
} Chip8State;

inline uint32_t crc32_bitwise(const uint8_t* data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int k = 0; k < 8; ++k)
            crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320u : (crc >> 1);
    }
    return ~crc;
}

class Chip8
{
private:
    //CPU
    uint16_t I;
    uint16_t pc;
    uint8_t V[16]; 
    uint8_t sp; //16 bit register I,16 bit program counter, 8 bit stack pointer
    static constexpr uint8_t stack_size = 16;
    uint16_t stack[stack_size]; //16 16bit values can be stored in stack


    uint8_t delay_timer, sound_timer; //delay and sound 8 bit registers

    //MEMORY
    uint8_t memory[4096]; //4k RAM

    //DISPLAY
    bool display[64 * 32]; //64*382 display

    const unsigned char chip8_fontset[80] =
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
    //KEYPAD
    uint16_t keypad; //hexadecimal keypad

    //flags
    bool draw_flag; //if true, need to draw
    bool paused = 0;

    //helper functions
    uint8_t get_nibble(int, int, int); //returns 4 bits from 1st argument
    // right shifting by second argument number of bits with optional third argument to & first


    using Clock = std::chrono::steady_clock;
    Clock::time_point last_timer_update;
    ToneGenerator audio;

    uint32_t rom_crc32;
    
    DebugInfo debug_info {stack, &I, &pc, V, &keypad};
    

public:
    Chip8(); //constructor
    bool load_rom(std::string); //returns false if any error occurs while loading
    void write_save_state(Chip8State &buffer);
    void read_save_state(Chip8State &buffer);
    bool get_draw_flag();

    void set_draw_flag(bool);
    void seed_prng();
    int single_cycle(bool trace_mode, bool sound_on, bool shift_quirk=false, bool I_quirk=false, bool wrap_sprites=false);
    bool get_display_value(int);
    bool* get_display_buffer();

    void set_keypad_value(int, bool);
    void set_paused(bool);
    bool get_paused();
    void decrease_delay_timer();
    void decrease_sound_timer();
    void reset();
    DebugInfo& get_debug_info();
    
    uint8_t* get_memory();
    uint32_t get_rom_crc32();
    uint8_t get_delay_timer();
    uint8_t get_sound_timer();


    ~Chip8(); // destructor
};


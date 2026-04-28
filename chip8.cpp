#include <SDL.h>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "chip8.h"

using namespace std;

void Chip8::Init() {
    for (int i = 0; i < 4096; i++) memory[i] = 0x00;
    for (int i = 0; i < 80; i++)   memory[i] = Fontset[i];
    for (int i = 0; i < 16; i++) {
        Stack[i] = 0x0000;
        V[i] = 0x00;
        Key[i] = 0x00;
    }
    for (int i = 0; i < 64 * 32; i++) Gfx[i] = 0x00;

    Sp = 0;
    Pc = 0x200;
    I = 0;
    Delay_timer = 0;
    Sound_timer = 0;
    Opcode = 0;
    srand(time(0));
}

void Chip8::Load(std::string Path) {
    ifstream file(Path, ios::binary | ios::ate);
    if (file.is_open()) {
        int FileSize = file.tellg();
        if (FileSize > 4096 - 512) {
            printf("Plik jest za duży\n");
            exit(2);
        }
        file.seekg(0, ios::beg);
        file.read((char *)&memory[0x200], FileSize);
        file.close();
    }
}

void Chip8::Cycle(SDL_Event event, SDL_Renderer *renderer, SDL_Window *window) {
    Opcode = memory[Pc] << 8 | memory[Pc + 1];
    bool CanPC = true;

    uint8_t X = (Opcode & 0x0F00) >> 8;
    uint8_t Y = (Opcode & 0x00F0) >> 4;
    uint8_t NN = (Opcode & 0x00FF);
    uint16_t NNN = (Opcode & 0x0FFF);

    switch (Opcode & 0xF000) {
        case 0x0000:
            switch (Opcode & 0x00FF) {
                case 0x00E0: // CLS
                    for (int i = 0; i < 64 * 32; i++) Gfx[i] = 0;
                    break;
                case 0x00EE: // RET
                    Sp--;
                    Pc = Stack[Sp];
                    break;
            }
            break;

        case 0x1000: // JP addr
            Pc = NNN;
            CanPC = false;
            break;

        case 0x2000: // CALL addr
            Stack[Sp] = Pc;
            Sp++;
            Pc = NNN;
            CanPC = false;
            break;

        case 0x3000: // SE VX, byte
            if (V[X] == NN) Pc += 2;
            break;

        case 0x4000: // SNE VX, byte
            if (V[X] != NN) Pc += 2;
            break;

        case 0x5000: // SE VX, VY
            if (V[X] == V[Y]) Pc += 2;
            break;

        case 0x6000: // LD VX, byte
            V[X] = NN;
            break;

        case 0x7000: // ADD VX, byte
            V[X] += NN;
            break;

        case 0x8000:
            switch (Opcode & 0x000F) {
                case 0x0: V[X] = V[Y]; break;
                case 0x1: V[X] |= V[Y]; break;
                case 0x2: V[X] &= V[Y]; break;
                case 0x3: V[X] ^= V[Y]; break;
                case 0x4: {
                    uint16_t sum = V[X] + V[Y];
                    V[0xF] = (sum > 255) ? 1 : 0;
                    V[X] = sum & 0xFF;
                    break;
                }
                case 0x5: {
                    V[0xF] = (V[X] > V[Y]) ? 1 : 0;
                    V[X] -= V[Y];
                    break;
                }
                case 0x6: // 8XY6 - Shift Right
                    V[0xF] = V[X] & 0x1; // Najmłodszy bit do VF
                    V[X] >>= 1;
                    break;

                case 0xE: // 8XYE - Shift Left
                    V[0xF] = (V[X] & 0x80) >> 7; // Najstarszy bit do VF
                    V[X] <<= 1;
                    break;
            }
            break;

        case 0x9000: // SNE VX, VY
            if (V[X] != V[Y]) Pc += 2;
            break;

        case 0xA000: // LD I, addr
            I = NNN;
            break;

        case 0xC000: // RND VX, byte
            V[X] = (rand() % 256) & NN;
            break;

        case 0xD000: { // DRW VX, VY, nibble
            V[0xF] = 0;
            for (int row = 0; row < (Opcode & 0x000F); row++) {
                uint8_t pixelByte = memory[I + row];
                for (int col = 0; col < 8; col++) {
                    if ((pixelByte & (0x80 >> col)) != 0) {
                        int posX = (V[X] + col) % 64;
                        int posY = (V[Y] + row) % 32;
                        if (Gfx[posY * 64 + posX] == 1) V[0xF] = 1;
                        Gfx[posY * 64 + posX] ^= 1;
                    }
                }
            }
            break;
        }

        case 0xE000:
            if (NN == 0x9E) { if (Key[V[X]] != 0) Pc += 2; }
            else if (NN == 0xA1) { if (Key[V[X]] == 0) Pc += 2; }
            break;

        case 0xF000:
            switch (NN) {
                case 0x07: V[X] = Delay_timer; break;
                case 0x15: Delay_timer = V[X]; break;
                case 0x18: Sound_timer = V[X]; break;
                case 0x1E: I += V[X]; break;
                case 0x29: I = V[X] * 5; break;
                case 0x33:
                    memory[I] = V[X] / 100;
                    memory[I+1] = (V[X] / 10) % 10;
                    memory[I+2] = V[X] % 10;
                    break;
                case 0x55: for (int i = 0; i <= X; i++) memory[I + i] = V[i]; break;
                case 0x65: for (int i = 0; i <= X; i++) V[i] = memory[I + i]; break;
            }
            break;
    }

    if (CanPC) Pc += 2;
}
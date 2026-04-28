#include "chip8.h"
#include <iostream>
#include <SDL.h>
#include <fstream>

#define DEF_WIN_WIDTH 64
#define DEF_WIN_HEIGHT 32
#define DRAW_BLACK SDL_SetRenderDrawColor(renderer, 0, 80, 0, 255)
#define DRAW_WHITE SDL_SetRenderDrawColor(renderer, 0, 240, 0, 255)

int LoadSDL2(SDL_Renderer* &renderer, SDL_Window* &window);

int main(int argc, char* argv[]) {

    std::string Path; 

    std::cout << "Podaj nazwe Pliku z Rom:";
    std::cin >> Path;

    SDL_Event event;
    SDL_Renderer *renderer;
    SDL_Window *window;
    int timerDivider = 0;

    if (LoadSDL2(renderer, window) != 0) {
        exit(1);
    }
    
    load:

    Chip8 chip;
    chip.Init();
    chip.Load("../" + Path + ".ch8");

    while (1) {
        // 1. Obsługa klawiatury i zdarzeń
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) exit(0);

            if (event.key.keysym.sym == SDLK_F1)
                    goto load; 

            if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
                int state = (event.type == SDL_KEYDOWN) ? 1 : 0;
                switch (event.key.keysym.sym) {
                    case SDLK_1: chip.Key[0x1] = state; break;
                    case SDLK_2: chip.Key[0x2] = state; break;
                    case SDLK_3: chip.Key[0x3] = state; break;
                    case SDLK_4: chip.Key[0xC] = state; break;
                    case SDLK_q: chip.Key[0x4] = state; break;
                    case SDLK_w: chip.Key[0x5] = state; break;
                    case SDLK_e: chip.Key[0x6] = state; break;
                    case SDLK_r: chip.Key[0xD] = state; break; // Mapowanie r -> 7 lub D
                    case SDLK_a: chip.Key[0x7] = state; break;
                    case SDLK_s: chip.Key[0x8] = state; break;
                    case SDLK_d: chip.Key[0x9] = state; break;
                    case SDLK_f: chip.Key[0xE] = state; break;
                    case SDLK_z: chip.Key[0xA] = state; break;
                    case SDLK_x: chip.Key[0x0] = state; break;
                    case SDLK_c: chip.Key[0xB] = state; break;
                    case SDLK_v: chip.Key[0xF] = state; break;
                }
            }
        }

        // 2. Cykl procesora
        chip.Cycle(event, renderer, window);

        // 3. Renderowanie ekranu Gfx
        DRAW_BLACK;
        SDL_RenderClear(renderer);
        DRAW_WHITE;

        for (int y = 0; y < DEF_WIN_HEIGHT; y++) {
            for (int x = 0; x < DEF_WIN_WIDTH; x++) {
                if (chip.Gfx[y * DEF_WIN_WIDTH + x] == 1) {
                    SDL_RenderDrawPoint(renderer, x, y);
                }
            }
        }
        SDL_RenderPresent(renderer);

        // 4. Obsługa Timerów (60Hz)
        timerDivider++;
        if (timerDivider >= 8) {
            if (chip.Delay_timer > 0) chip.Delay_timer--;
            if (chip.Sound_timer > 0) chip.Sound_timer--;
            timerDivider = 0;
        }

        SDL_Delay(2); // Kontrola prędkości (ok. 500Hz)
    }

    SDL_Quit();
    return 0;
}

int LoadSDL2(SDL_Renderer* &renderer, SDL_Window* &window) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) return 1;
    // SDL_WINDOW_SHOWN lub SDL_WINDOW_RESIZABLE dla lepszego efektu
    SDL_CreateWindowAndRenderer(DEF_WIN_WIDTH * 10, DEF_WIN_HEIGHT * 10, 0, &window, &renderer);
    SDL_RenderSetLogicalSize(renderer, DEF_WIN_WIDTH, DEF_WIN_HEIGHT);
    return 0;
}
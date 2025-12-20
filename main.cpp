#include <SDL3/SDL.h>
#include <cstdio>
#include "chip8.h"

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32
#define SCALE 10

chip8 myChip8;

int main(int argc, char* argv[]){
    if(argc < 2){
        printf("Usage: chip8 <rom>\n");
        return 1;
    }

    if(!myChip8.loadApplication(argv[1])){
        return 1;
    }

    if(!SDL_Init(SDL_INIT_VIDEO)){
        printf("SDL init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "CHIP-8",
        SCREEN_WIDTH * SCALE,
        SCREEN_HEIGHT * SCALE,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if(!renderer){
        printf("Renderer creation failed: %s\n", SDL_GetError());
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while(running){
        // Input
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT)
                running = false;
            
            if(event.type == SDL_EVENT_KEY_DOWN    ||    event.type == SDL_EVENT_KEY_UP){
                bool pressed = (event.type == SDL_EVENT_KEY_DOWN);

                switch (event.key.key){
                    case SDLK_1: myChip8.key[0x1] = pressed; break;
                    case SDLK_2: myChip8.key[0x2] = pressed; break;
                    case SDLK_3: myChip8.key[0x3] = pressed; break;
                    case SDLK_4: myChip8.key[0xC] = pressed; break;

                    case SDLK_Q: myChip8.key[0x4] = pressed; break;
                    case SDLK_W: myChip8.key[0x5] = pressed; break;
                    case SDLK_E: myChip8.key[0x6] = pressed; break;
                    case SDLK_R: myChip8.key[0xD] = pressed; break;
                    
                    case SDLK_A: myChip8.key[0x7] = pressed; break;
                    case SDLK_S: myChip8.key[0x8] = pressed; break;
                    case SDLK_D: myChip8.key[0x9] = pressed; break;
                    case SDLK_F: myChip8.key[0xE] = pressed; break;

                    case SDLK_Z: myChip8.key[0xA] = pressed; break;
                    case SDLK_X: myChip8.key[0x0] = pressed; break;
                    case SDLK_C: myChip8.key[0xB] = pressed; break;
                    case SDLK_V: myChip8.key[0xF] = pressed; break;

                    case SDLK_ESCAPE: running = false; break;
                }
            }
        }

        // emulate
        myChip8.emulateCycle();

        // render
        if(myChip8.drawFlag){
            SDL_SetRenderDrawColor(renderer, 100, 50, 213, 255);
            SDL_RenderClear(renderer);

            SDL_SetRenderDrawColor(renderer, 205, 255, 155, 255);

            for(int y=0; y<SCREEN_HEIGHT; y++){
                for(int x=0; x<SCREEN_WIDTH; x++){
                    if(myChip8.gfx[y * SCREEN_WIDTH + x]){
                        SDL_FRect rect = {
                            (float)x*SCALE,
                            (float)y*SCALE,
                            (float)SCALE, 
                            (float)SCALE
                        };

                        SDL_RenderFillRect(renderer, &rect);
                    }
                }
            }

            SDL_RenderPresent(renderer);
            myChip8.drawFlag = false;
        }

        SDL_Delay(2);   // crude timing
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
#include <stdint.h>
#include <stdbool.h> // bool is not a default type, it has to be included
#include <SDL2/SDL.h>

#include "display.h"
#include "vector.h"

/////////////////////////////////////////////////////////////////////////////////////////////////
/// Declare and Array of vectors/points /////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////
#define N_POINTS (9 * 9 * 9)
vec3_t cube_points[N_POINTS]; // 9x9x9 cube

// Runtime
bool is_running = false;



void setup(void) {
    color_buffer = (uint32_t*) malloc(width * height * sizeof(uint32_t));
    
    if (!color_buffer) {
        // if the malloc result is a null pointer, the allocation failed
    }

    color_buffer_texture =SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    // Start loading my array of vectors
    // From -1 to 1 (in this 9x9x9 cube)
    const float step = 0.25;
    int pt_count = 0;
    for (float x = -1; x <=1; x += step) {
        for (float y = -1; y <=1; y += step) {
            for (float z = -1; z <=1; z += step) {
                vec3_t new_pt = { .x = x, .y = y, .z = z };
                cube_points[pt_count++] = new_pt; // increments after use
            }
        }
    }

}

void process_input(void) {
    // TODO: process user inputs    
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                is_running = false;
                return;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    is_running = false;
                    return;
                }
                break;
        }
    }
}

void update(void) {

}

void render(void) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderClear(renderer);
    draw_grid(50);
    draw_rect(width/2, height/2, 300, 150, 0xFF00FF00);
    render_color_buffer();
    clear_color_buffer(0xFF000000);
    SDL_RenderPresent(renderer);
}

int main(void) {
    // Create SDL Window & renderer
    is_running = initialize_window();

    if (!is_running) return -1;

    setup();

    while (is_running) {
        process_input();
        update();
        render();
    }

    destroy_window();

    return 0;
}



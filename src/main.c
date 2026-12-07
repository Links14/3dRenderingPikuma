#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h> // bool is not a default type, it has to be included
#include <SDL2/SDL.h>
#include <wchar.h>

// Runtime
bool is_running = false;

// SDL vars
SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
uint32_t* color_buffer = NULL;
SDL_Texture* color_buffer_texture = NULL;

// Window size
int width = 800;
int height = 600;


// void param explicity tells no parameters
// empty means any number of params
/**
 * @brief initialize an SDL Window
 * 
 * Initialize SDL, Creates a centered SDL Window of size width by height, and create a basic renderer for the window.
 * @param void - no parameters
 * @return return whether or not the window create succeeded
 * if it returns anything other than 0, its an error
 */
bool initialize_window(void) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Error initialing SDL...\n");
        return false;
    }

    // Query fullscreen dimensions with sql - dynamic window size
    SDL_DisplayMode display_mode;
    SDL_GetCurrentDisplayMode(0, &display_mode);
    width = display_mode.w;
    height = display_mode.h;

    // Create an SDL Window
    // const char* title = NULL to effectively leave no border
    window = SDL_CreateWindow(
        NULL,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_BORDERLESS
    );
    if (!window) {
        fprintf(stderr, "Error creating the SDL Window...\n");
        return false;
    }
    
    // Create SDL Renderer
    renderer = SDL_CreateRenderer(
        window,
        -1, // get default supporting the requested flags (gets the default driver)
        0 // no special flags
    );
    if (!renderer) {
        fprintf(stderr, "Error creating the SDL Renderer...\n");
        return false;
    }

    // implements the fullscreen video mode
    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

    return true;
};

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

}

void process_input(void) {
    // TODO: process user inputs    
    SDL_Event event;
    SDL_PollEvent(&event);

    switch (event.type) {
        case SDL_QUIT:
            is_running = false;
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                is_running = false;
            }
            break;
    }
}

void update(void) {

}

void draw_grid(int pixel_gap) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (y % pixel_gap == 0 || x % pixel_gap == 0) {
                color_buffer[(width * y) + x] = 0xFFFFFFFF;
            } else {
                color_buffer[(width * y) + x] = 0xFF000000;
            }
        }
    }
}

void render_color_buffer(void) {
    SDL_UpdateTexture(
        color_buffer_texture,
        NULL,
        color_buffer,
        (int) width * sizeof(uint32_t)
    );
    SDL_RenderCopy(renderer, color_buffer_texture, NULL, NULL);
}

void clear_color_buffer(uint32_t color) {
    int buffer_len = width * height;

    // (width * y ) + x = index of 1D matrix read as a 2D with xy position
    for (int i = 0; i < buffer_len; i++) {
        color_buffer[i] = color;
    }
}

void render(void) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderClear(renderer);
    render_color_buffer();
    // clear_color_buffer(0xFFFFFFFF);
    draw_grid(100);
    SDL_RenderPresent(renderer);
}

void destroy_window(void) {
    free(color_buffer);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(void) {
    // Create SDL Window & renderer
    is_running = initialize_window();

    setup();

    while (is_running) {
        process_input();
        update();
        render();
    }

    destroy_window();

    return 0;
}



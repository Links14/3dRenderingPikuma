#include "display.h"
#include <wchar.h>

// SDL vars
SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;

// SDL Texture and color information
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

void draw_pixel(int x, int y, uint32_t color) {
    if (x < width && y < height 
            && x > 0 && y > 0) 
    {
        color_buffer[y * width + x] = color;
    }
}

void draw_grid(int pixel_gap) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // int dx = abs(((time + x) % pixel_gap) - pixel_gap/2);
            // int dy = abs(((time + y) % pixel_gap) - pixel_gap/2);

            // int offset = 1;//abs(((y + x + time) % pixel_gap * .05));

            // int alias_5 = (int) (pixel_gap * offset * .02);
            // int alias_10 = (int) (pixel_gap * offset * .05);
            // int alias_15 = (int) (pixel_gap * offset * .1);
            // int alias_20 = (int) (pixel_gap * offset * .2);
            // int alias_40 = (int) (pixel_gap * offset * .4);
            
            // if (dx == 0 || dy == 0 ||
            //     (dy <= alias_15 && dx <= alias_15) ||
            //     (dx <= alias_15 && dy <= alias_15) ||
            //     (dy <= alias_10 && dx <= alias_20) ||
            //     (dx <= alias_10 && dy <= alias_20)||
            //     (dy <= alias_5 && dx <= alias_40) ||
            //     (dx <= alias_5 && dy <= alias_40)
            // )
            if (x % pixel_gap == 0 || y % pixel_gap == 0)
            {
                color_buffer[(width * y) + x] = 0xFFFFFFFF;
            } else {
                color_buffer[(width * y) + x] = 0xFF000000;
            }
        }
    }
}

void draw_rect(int x, int y, int w, int h, uint32_t color) {
    int limit_width = x + w;
    int limit_height = y + h;
    for (int i = y; i < limit_height; i++) {
        for (int j = x; j < limit_width; j++) {
            draw_pixel(j, i, color);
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

void destroy_window(void) {
    free(color_buffer);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}



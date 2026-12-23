#include "color.h"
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

// display modes
display_mode_e displayMode = RENDER_FILL_TRIANGLE_WIRE;
cull_method_e cullingMode = CULL_BACKFACE;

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
        SDL_RENDERER_ACCELERATED // Use Hardware Acceleration
        // 0 // no special flags
    );
    if (!renderer) {
        fprintf(stderr, "Error creating the SDL Renderer...\n");
        return false;
    }
    SDL_RendererInfo renderer_info;

    if (SDL_GetRendererInfo(renderer, &renderer_info) == 0) {
        printf("SDL Renderer: %s\n", renderer_info.name);

        if (renderer_info.flags & SDL_RENDERER_ACCELERATED) {
            printf("Hardware acceleration enabled\n");
        } else {
            printf("Software rendering enabled\n");
        }
    }

    // implements the fullscreen video mode
    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

    return true;
};

display_mode_e get_display_mode() {
    return displayMode;
}

cull_method_e get_culling_mode() {
    return cullingMode;
}

void set_display_mode(display_mode_e mode) {
    displayMode = mode;
}

void set_culling_mode(cull_method_e mode) {
    cullingMode = mode;
}


void draw_pixel(int x, int y, color_t color) {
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
            if (x % pixel_gap == 0 && y % pixel_gap == 0)
            {
                color_buffer[(width * y) + x] = 0xFF888888;
            } else {
                color_buffer[(width * y) + x] = 0xFF000000;
            }
        }
    }
}

void draw_rect(int x, int y, int w, int h, color_t color) {
    int limit_width = x + w;
    int limit_height = y + h;
    for (int i = y; i < limit_height; i++) {
        for (int j = x; j < limit_width; j++) {
            draw_pixel(j, i, color);
        }
    }
}

void draw_line(int x0, int y0, int x1, int y1, color_t color) {
    int delta_x = x1 - x0;
    int delta_y = y1 - y0;

    // use greater side length
    int side_length = abs(delta_x) >= abs(delta_y) ? abs(delta_x) : abs(delta_y);

    // Find how much we should increment in both x and y each step
    float x_step = delta_x / (float)side_length;
    float y_step = delta_y / (float)side_length;

    float current_x = x0;
    float current_y = y0;

    for (int i = 0; i <= side_length; i++) {
        draw_pixel(round(current_x), round(current_y), color);
        current_x += x_step;
        current_y += y_step;
    }
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, color_t color) {
    // first line
    draw_line(x0, y0, x1, y1, color);
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x0, y0, color);
    // draw_pixel(x0, y0, color);
    // draw_pixel(x1, y1, color);
    // draw_pixel(x2, y2, color);
    
}


void render_color_buffer(void) {
    SDL_UpdateTexture(
        color_buffer_texture,
        NULL,
        color_buffer,
        (int) width * sizeof(color_t)
    );
    SDL_RenderCopy(renderer, color_buffer_texture, NULL, NULL);
}

void clear_color_buffer(color_t color) {
    int buffer_len = width * height;

    // (width * y ) + x = index of 1D matrix read as a 2D with xy position
    for (int i = 0; i < buffer_len; i++) {
        color_buffer[i] = color;
    }
}

// Remove SDL references
void destroy_window(void) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}



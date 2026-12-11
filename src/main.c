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
vec2_t projected_points[N_POINTS];

vec3_t camera_position = { .x = 0, .y = 0, .z = -5 };
vec3_t cube_rotation = { .x = 0, .y = 0, .z = 0 };

float fov_factor = 640;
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

// Orthographic projection of a point to the camera/screen
vec2_t project_to_screen(vec3_t pt, float fov) {
    vec2_t projected_pt = {
        .x = (fov * pt.x) / pt.z,
        .y = (fov * pt.y) / pt.z
    };
    return projected_pt;
}

void update(void) {
    cube_rotation.x += 0.01;
    cube_rotation.y += 0.01;
    cube_rotation.z += 0.01;

    for (int i = 0; i < N_POINTS; i++) {
        vec3_t pt = cube_points[i];

        vec3_t transformed_pt = vec3_rotate_x(pt, cube_rotation.x);
        transformed_pt = vec3_rotate_y(transformed_pt, cube_rotation.y);
        transformed_pt = vec3_rotate_z(transformed_pt, cube_rotation.z);

        // Translate the points away from the camera
        transformed_pt.z -= camera_position.z;

        // project the current point
        vec2_t projected_pt = project_to_screen(transformed_pt, fov_factor);
        // Save the projected 2D vector to the projected_points array
        projected_points[i] = projected_pt;
    }

}

void render(void) {
    // draw_grid(10);
    
    float x_offset = width / 2;
    float y_offset = height / 2;

    // Loop all projected points and render them
    for (int i = 0; i < N_POINTS; i++) {
        vec2_t projected_pt = projected_points[i];
        draw_rect(
            projected_pt.x + x_offset,
            projected_pt.y + y_offset,
            4,
            4,
            0xFFFFFF00
        );
    }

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



#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include "color.h"

#define FPS (60)
#define FRAME_TARGET_TIME (1000 / FPS)

typedef enum {
    CULL_NONE = 0,
    CULL_BACKFACE = 1
} cull_method_e;

typedef enum {
    RENDER_WIRE_VERTEX = 1, // displays the wireframe and a small red dot for each triangle vertex
    RENDER_WIRE = 2, // displays only the wireframe lines
    RENDER_FILL_TRIANGLE = 3, // displays filled triangles with a solid color
    RENDER_FILL_TRIANGLE_WIRE = 4 // displays bothed filled triangles with wireframe lines overtop
} display_mode_e;

// SDL vars
extern SDL_Window* window;
extern SDL_Renderer* renderer;
// SDL Texture and color information
extern uint32_t* color_buffer;
extern SDL_Texture* color_buffer_texture;
// Window size
extern int width;
extern int height;

// Display settings
extern display_mode_e displayMode;
extern cull_method_e cullingMode;

// functions
bool initialize_window(void);
void draw_pixel(int x, int y, color_t color);
void draw_grid(int pixel_gap);
void draw_line(int x0, int y0, int x1, int y1, color_t color);
void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, color_t color);
void draw_rect(int x, int y, int w, int h, color_t color);
void render_color_buffer(void);
void clear_color_buffer(color_t color);
void destroy_window(void);

display_mode_e get_display_mode();
cull_method_e get_culling_mode();
void set_display_mode(display_mode_e mode);
void set_culling_mode(cull_method_e mode);


#endif
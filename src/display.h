#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>

// SDL vars
extern SDL_Window* window;
extern SDL_Renderer* renderer;
// SDL Texture and color information
extern uint32_t* color_buffer;
extern SDL_Texture* color_buffer_texture;
// Window size
extern int width;
extern int height;


bool initialize_window(void);
void draw_pixel(int x, int y, uint32_t color);
void draw_grid(int pixel_gap);
void draw_rect(int x, int y, int w, int h, uint32_t color);
void render_color_buffer(void);
void clear_color_buffer(uint32_t color);
void destroy_window(void);


#endif
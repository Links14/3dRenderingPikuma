#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdbool.h> // bool is not a default type, it has to be included
#include <SDL2/SDL.h>

// Runtime
bool is_running = false;

// SDL vars
SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;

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

    return true;
};

int main(void) {
    // Create SDL Window & renderer
    is_running = initialize_window();

    while (is_running) {
        // TODO: process user inputs

        // TODO: update the game state

        // TODO: render the game to the screen
        
    }

    return 0;
}



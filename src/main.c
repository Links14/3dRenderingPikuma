#include <stdint.h>
#include <stdbool.h> // bool is not a default type, it has to be included
#include <SDL2/SDL.h>

#include "array.h"
#include "color.h"
#include "mesh.h"
#include "display.h"
#include "vector.h"

#define STATIC_MESH_TO_RENDER "./assets/cube.obj"

// Array of triangles that should be rendered frame by frame
triangle_t* triangles_to_render = NULL;

vec3_t camera_position = { .x = 0, .y = 0, .z = -5 };

float fov_factor = 640;
// Runtime
bool is_running = false;
int frames = 0;

double previous_frame_time = 0.0;


int setup(void) {
    color_buffer = (uint32_t*) malloc(width * height * sizeof(uint32_t));
    
    if (!color_buffer) {
        // if the malloc result is a null pointer, the allocation failed
    }

    color_buffer_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        width, 
        height
    );

    return load_cube_mesh_data();
    //return load_obj_file_data(STATIC_MESH_TO_RENDER);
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
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE: // user pressed escape
                        is_running = false;
                        return; // trigger for immediate exit
                    case SDLK_1: // user pressed 1
                        // display only the wireframe lines of face with red dots at vertices
                        set_display_mode(RENDER_WIRE_VERTEX);
                        break;
                    case SDLK_2: // user pressed 2
                        // display only the wireframe lines of faces
                        set_display_mode(RENDER_WIRE);
                        break;
                    case SDLK_3: // user pressed 3
                        // display filled faces
                        set_display_mode(RENDER_FILL_TRIANGLE);
                        break;
                    case SDLK_4: // user pressed 4
                        // display filled faces with wireframe lines overtop
                        set_display_mode(RENDER_FILL_TRIANGLE_WIRE);
                        break;
                    case SDLK_c: // user pressed c
                        // turn on backface culling
                        set_culling_mode(CULL_BACKFACE);
                        break;
                    case SDLK_d: // user pressed d
                        // disable backface culling
                        set_culling_mode(CULL_NONE);
                        break;

                    default:
                        break;
                }
                break;
                
            default:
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
    //while (!SDL_TICKS_PASSED(SDL_GetTicks(), previous_frame_time + FRAME_TARGET_TIME));
    int time_to_wait = previous_frame_time + FRAME_TARGET_TIME - SDL_GetTicks();
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME) {
        SDL_Delay(time_to_wait);
    }

    frames++;

    previous_frame_time = SDL_GetTicks();

    // initialize the array of triangles to render
    triangles_to_render = NULL;

    mesh.rotation.x += 0.01; // sin(frames * 0.1) / 10000;
    mesh.rotation.y += 0.01;
    mesh.rotation.z += 0.01;

    // Loop all triangle faces of our mesh
    int num_faces = array_length(mesh.faces);
    for (int i = 0; i < num_faces; i++) {
        face_t current_face = mesh.faces[i];

        vec3_t face_vertices[3];
        face_vertices[0] = mesh.vertices[current_face.a - 1];
        face_vertices[1] = mesh.vertices[current_face.b - 1];
        face_vertices[2] = mesh.vertices[current_face.c - 1];

        vec3_t transformed_vertices[3];
        
        // Loop all three vertices of this current face and apply transformations
        for (int j = 0; j < 3; j++) {
            vec3_t transformed_vertex = face_vertices[j];

            transformed_vertex = vec3_rotate_x(transformed_vertex, mesh.rotation.x);
            transformed_vertex = vec3_rotate_y(transformed_vertex, mesh.rotation.y);
            transformed_vertex = vec3_rotate_z(transformed_vertex, mesh.rotation.z);

            // Translate the vertex away from the camera in z
            transformed_vertex.z += 5;

            // // time offset
            // transformed_vertex.y += sin(frames * .1) / 4;

            transformed_vertices[j] = transformed_vertex;
        }

        vec3_t vec_a = transformed_vertices[0]; /*   A   */
        vec3_t vec_b = transformed_vertices[1]; /*  / \  */
        vec3_t vec_c = transformed_vertices[2]; /* C---B */

        // get B-A C-A
        vec3_t vec_ba = vec3_subtract(vec_b, vec_a);
        vec3_t vec_ca = vec3_subtract(vec_c, vec_a);

        vec3_t tri_normal = vec3_cross_product(vec_ba, vec_ca);

        vec3_normalize(&tri_normal);

        // find the vector between a point in the triangle and the camera origin
        vec3_t camera_ray = vec3_subtract(vec_ba, vec_a);

        float dot = vec3_dot_product(camera_ray, tri_normal);
        
        // if the face is not pointing towards the camera, skip the projection and render queue step
        if (get_culling_mode() && dot < 0) continue;

        vec3_normalize(&vec_ba);
        vec3_normalize(&vec_ca);

        vec2_t projected_points[3];

        // loop all 3 vertices to perform projection
        for (int j = 0; j < 3; j++) {
            // Project the current vertex
            projected_points[j] = project_to_screen(transformed_vertices[j], fov_factor);

            // scale and translate to the middle of the screen
            projected_points[j].x += (width / 2);
            projected_points[j].y += (height / 2);
        }

        triangle_t projected_triangle = {
            .points = {
                { projected_points[0].x, projected_points[0].y },
                { projected_points[1].x, projected_points[1].y },
                { projected_points[2].x, projected_points[2].y }
            },
            .color = current_face.color
        };

        // save screen-space triangle coords as a triangle_t
        array_push(triangles_to_render, projected_triangle);
    }

}

void render(void) {
    draw_grid(20);

    // Loop all projected triangles and render them
    int num_of_tris = array_length(triangles_to_render);
    for (int i = 0; i < num_of_tris; i++) {
        triangle_t triangle = triangles_to_render[i];
        display_mode_e mode = get_display_mode();

        if (mode == 3 || mode == 4) {
            // Draw filled faces
            draw_filled_triangle(
                triangle.points[0].x, triangle.points[0].y,
                triangle.points[1].x, triangle.points[1].y,
                triangle.points[2].x, triangle.points[2].y,
                triangle.color
            );
        }
        if (mode == 1 || mode == 2 || mode == 4) {
            // Draw wireframe overtop of the faces
            draw_triangle(
                triangle.points[0].x, triangle.points[0].y,
                triangle.points[1].x, triangle.points[1].y,
                triangle.points[2].x, triangle.points[2].y,
                COLOR_WHITE
            );
        }
        if (mode == 1) {
            const int size = 6;
            const int offset = size / 2;

            for (int i = 0; i < 3; i++) {
                draw_rect(
                    triangle.points[i].x - offset, triangle.points[i].y - offset,
                    size, size,
                    COLOR_RED
                ); // red
            }
        }
    }

    // clear array of triangles to render every loop
    array_free(triangles_to_render);

    render_color_buffer();
    clear_color_buffer(COLOR_BLACK);

    SDL_RenderPresent(renderer);
}


// Free the memory that was dynamically allocated by the program
void free_resources(void) {
    free(color_buffer);
    array_free(mesh.faces);
    array_free(mesh.vertices);
}

int main(void) {
    // Create SDL Window & renderer
    is_running = initialize_window();

    // quit with failed result if initialization fails
    if (!is_running) return -1;
    
    if (setup() == 1) return 1;

    while (is_running) {
        process_input();
        update();
        render();;
    }

    destroy_window();
    free_resources();

    return 0;
}



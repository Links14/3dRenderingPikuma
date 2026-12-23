#include <stdio.h>
#include "mesh.h"
#include "array.h"

// TODO: Create implementation for mesh.h functions

mesh_t mesh = {
    .vertices = NULL,
    .faces = NULL,
    .rotation = {0, 0, 0}
};

vec3_t cube_verticies[N_CUBE_VERTICIES] = {
    { .x = -1, .y = -1, .z = -1}, // 1
    { .x = -1, .y =  1, .z = -1}, // 2
    { .x =  1, .y =  1, .z = -1}, // 3
    { .x =  1, .y = -1, .z = -1}, // 4
    { .x =  1, .y =  1, .z =  1}, // 5
    { .x =  1, .y = -1, .z =  1}, // 6
    { .x = -1, .y =  1, .z =  1}, // 7
    { .x = -1, .y = -1, .z =  1} // 8
};

face_t cube_faces[N_CUBE_FACES] = {
    // front
    { .a = 1, .b = 2, .c = 3, .color = COLOR_RED },
    { .a = 1, .b = 3, .c = 4, .color = COLOR_RED },
    // right
    { .a = 4, .b = 3, .c = 5, .color = COLOR_GREEN },
    { .a = 4, .b = 5, .c = 6, .color = COLOR_GREEN },
    // back
    { .a = 6, .b = 5, .c = 7, .color = COLOR_BLUE },
    { .a = 6, .b = 7, .c = 8, .color = COLOR_BLUE },
    // left
    { .a = 8, .b = 7, .c = 2, .color = COLOR_YELLOW },
    { .a = 8, .b = 2, .c = 1, .color = COLOR_YELLOW },
    // top
    { .a = 2, .b = 7, .c = 5, .color = COLOR_MAGENTA },
    { .a = 2, .b = 5, .c = 3, .color = COLOR_MAGENTA },
    // bottom
    { .a = 6, .b = 8, .c = 1, .color = COLOR_CYAN },
    { .a = 6, .b = 1, .c = 4, .color = COLOR_CYAN },
};

int load_cube_mesh_data(void) {
    // load cube verticies into mesh
    for (int i = 0; i < N_CUBE_VERTICIES; i++) {
        vec3_t cube_vertex = cube_verticies[i];
        array_push(mesh.vertices, cube_vertex);
    }
    // load cube faces into mesh
    for (int i = 0; i < N_CUBE_FACES; i++) {
        face_t cube_face = cube_faces[i];
        array_push(mesh.faces, cube_face);
    }

    return 0;
}

int load_obj_file_data(char* filename) {
    // open in read mode
    FILE* fptr = fopen(filename, "r");
    if (fptr == NULL) {
        perror("Openning file %c failed.");
        return 1;
    }
    
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
        switch (buffer[0]) {
            case 'v': { // vertex, vertexnormal, or vetrex texture
                // vertex based parsing -> "v@ # # #" where # is a decimal and @ is a veriable for ' ', 'n', or 't'
                switch (buffer[1]) {
                    case ' ': { // vertex
                        vec3_t vertex;

                        int items_read = sscanf(
                            &buffer[2],
                            "%f %f %f",
                            &vertex.x, &vertex.y, &vertex.z
                        );
                        if (items_read != 3) {
                            // failed to read all 3
                            break;
                        }

                        array_push(mesh.vertices, vertex);
                        break;
                    }
                    case 'n': { // vertex normal
                        // ignore
                        // float x, y, z;

                        // int items_read = sscanf(
                        //     &buffer[3],
                        //     "%f %f %f",
                        //     &x, &y, &z
                        // );
                        // if (items_read != 3) {
                        //     // failed to read all 3
                        //     break;
                        // }
                        break;
                    }
                    case 't': { // vertex texture
                        // ignore
                        break;
                    }

                    default:
                        break;                    
                }
                break;
            }
            case 'f': { // face parsing -> "f #/#/# #/#/# #/#/#" where # is an integer
                face_t face;
                int texture_indices[3];
                int normal_indices[3];
                
                int items_read = sscanf(
                    &buffer[2],
                    "%d/%d/%d %d/%d/%d %d/%d/%d",
                    &face.a, &texture_indices[0], &normal_indices[0],
                    &face.b, &texture_indices[1], &normal_indices[1],
                    &face.c, &texture_indices[2], &normal_indices[2]                    
                ); 

                if (items_read != 9) {
                    // failed to read all 9
                    break;
                }

                array_push(mesh.faces, face);
                break;
            }

            default:
                break;
        }
    }

    // close open pointer to the file
    fclose(fptr);
    return 0;
}

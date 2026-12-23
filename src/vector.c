#include <math.h>
#include "vector.h"

// Vector 2D
float vec2_length(vec2_t v){
    return sqrt(
        v.x * v.x +
        v.y * v.y
    );
}

float vec2_square_length(vec2_t v) {
    return 
    v.x * v.x +
    v.y * v.y;
}

vec2_t vec2_add(vec2_t v0, vec2_t v1) {
    vec2_t vec = { 
        .x = v0.x + v1.x, 
        .y = v0.y + v1.y 
    };
    return  vec;
}

vec2_t vec2_subtract(vec2_t v0, vec2_t v1) {
    vec2_t vec = { 
        .x = v0.x - v1.x, 
        .y = v0.y - v1.y 
    };
    return vec;
}

vec2_t vec2_multiply(vec2_t v, float factor) {
    vec2_t vec = { 
        .x = v.x * factor, 
        .y = v.y * factor 
    };
    return vec;
}

vec2_t vec2_divide(vec2_t v, float divisor) {
    vec2_t vec = { 
        .x = v.x / divisor, 
        .y = v.y / divisor 
    };
    return vec;
}

float vec2_cross_product(vec2_t v0, vec2_t v1) {
    return v0.x * v1.y - v0.y * v1.x;
}

float vec2_dot_product(vec2_t v0, vec2_t v1) {
    return v0.x * v1.x + v0.y * v1.y;
}

void vec2_normalize(vec2_t* v) {
    float length = sqrt(v->x * v->x + v->y * v->y);
    v->x /= length;
    v->y /= length;
}



// Vector 3D
float vec3_length(vec3_t v) {
    return sqrt(
        v.x * v.x +
        v.y * v.y +
        v.z * v.z
    );
}

float vec3_square_length(vec3_t v) {
    return  v.x * v.x +
            v.y * v.y +
            v.z * v.z;
}

vec3_t vec3_add(vec3_t v0, vec3_t v1) {
    vec3_t vec = { 
        .x = v0.x + v1.x, 
        .y = v0.y + v1.y, 
        .z = v0.z + v1.z
    };
    return  vec;
}

vec3_t vec3_subtract(vec3_t v0, vec3_t v1) {
    vec3_t vec = { 
        .x = v0.x - v1.x, 
        .y = v0.y - v1.y, 
        .z = v0.z - v1.z 
    };
    return vec;
}

vec3_t vec3_multiply(vec3_t v, float factor) {
    vec3_t vec = {
        .x = v.x * factor,
        .y = v.y * factor,
        .z = v.z * factor
    };
    return vec;
}

vec3_t vec3_divide(vec3_t v, float divisor) {
    vec3_t vec = {
        .x = v.x / divisor,
        .y = v.y / divisor,
        .z = v.z / divisor,
    };
    return vec;
}

vec3_t vec3_cross_product(vec3_t v0, vec3_t v1) {
    vec3_t vec = {
        .x = (v0.y * v1.z - v0.z * v1.y),
        .y = (v0.z * v1.x - v0.x * v1.z),
        .z = (v0.x * v1.y - v0.y * v1.x)
    };
    return vec;
}

float vec3_dot_product(vec3_t v0, vec3_t v1) {
    return  v0.x * v1.x + 
            v0.y * v1.y +
            v0.z * v1.z;
}

void vec3_normalize(vec3_t* v) {
    float length = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x /= length;
    v->y /= length;
    v->z /= length;
}




// Vector 3D Rotations
vec3_t vec3_rotate_x(vec3_t v, float angle) {
    vec3_t rotated_vector = {
        .x = v.x,
        .y = v.y * cos(angle) - v.z * sin(angle),
        .z = v.y * sin(angle) + v.z * cos(angle)
    };
    return rotated_vector;
}

vec3_t vec3_rotate_y(vec3_t v, float angle) {
    vec3_t rotated_vector = {
        .x = v.x * cos(angle) - v.z * sin(angle),
        .y = v.y,
        .z = v.x * sin(angle) + v.z * cos(angle)
    };
    return rotated_vector;
}

vec3_t vec3_rotate_z(vec3_t v, float angle) {
    vec3_t rotated_vector = {
        .x = v.x * cos(angle) - v.y * sin(angle),
        .y = v.x * sin(angle) + v.y * cos(angle),
        .z = v.z
    };
    return rotated_vector;
}






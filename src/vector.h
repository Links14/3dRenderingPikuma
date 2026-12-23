#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    float x;
    float y;
} vec2_t;

typedef struct {
    float x;
    float y;
    float z;
} vec3_t;

// Vector2D
float vec2_length(vec2_t v);
float vec2_square_length(vec2_t v);
vec2_t vec2_add(vec2_t v0, vec2_t v1);
vec2_t vec2_subtract(vec2_t v0, vec2_t v1);
vec2_t vec2_multiply(vec2_t v0, float factor);
vec2_t vec2_divide(vec2_t v0, float divisor);
float vec2_cross_product(vec2_t v0, vec2_t v1);
float vec2_dot_product(vec2_t v0, vec2_t v1);
void vec2_normalize(vec2_t* v);
 
// Vector3D
float vec3_length(vec3_t v);
float vec3_square_length(vec3_t v);
vec3_t vec3_add(vec3_t v0, vec3_t v1);
vec3_t vec3_subtract(vec3_t v0, vec3_t v1);
vec3_t vec3_multiply(vec3_t v0, float factor);
vec3_t vec3_divide(vec3_t v0, float divisor);
vec3_t vec3_cross_product(vec3_t v0, vec3_t v1);
float vec3_dot_product(vec3_t v0, vec3_t v1);
void vec3_normalize(vec3_t* v);

// 3D Rotations
vec3_t vec3_rotate_x(vec3_t v, float angle);
vec3_t vec3_rotate_y(vec3_t v, float angle);
vec3_t vec3_rotate_z(vec3_t v, float angle);

#endif
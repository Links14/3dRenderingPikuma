#include "color.h"
#include "triangle.h"
#include "display.h"

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void fill_flat_bottom_triangle(int x0, int y0, int x1, int y1, int x2, int y2, color_t color) {
    // Find the two slopes (triangle legs)
    float inv_slope1 = (float)(x1 - x0) / (y1 - y0);
    float inv_slope2 = (float)(x2 - x0) / (y2 - y0);

    // Start x_start and x_end from the top vertex (x0, y0)
    float x_start = x0;
    float x_end = x0;

    // loop all the scanlines top to bottom
    for (int y = y0; y <= y2; y++) {
        draw_line(x_start, y, x_end, y, color);
        x_start += inv_slope1;
        x_end += inv_slope2;
    }
}

void fill_flat_top_triangle(int x0, int y0, int x1, int y1, int x2, int y2, color_t color) {
    // Find the two slopes (triangle legs)
    float inv_slope1 = (float)(x2 - x0) / (y2 - y0);
    float inv_slope2 = (float)(x2 - x1) / (y2 - y1);

    // Start x_start and x_end from the bottom vertex (x2, y2)
    float x_start = x2;
    float x_end = x2;

    // loop all the scanlines top to bottom
    for (int y = y2; y >= y0; y--) {
        draw_line(x_start, y, x_end, y, color);
        x_start -= inv_slope1;
        x_end -= inv_slope2;
    }
}


void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, color_t color) {
    // We need to sort the vertices by the y-coordinate ascendin (y0 < y1 < y2)
    // sort two
    if (y0 > y1) {
        swap(&y0, &y1);
        swap(&x0, &x1);
    }
    // sorts largest
    if (y1 > y2) {
        swap(&y2, &y1);
        swap(&x2, &x1);
    }
    // sorts the rest
    if (y0 > y1) {
        swap(&y0, &y1);
        swap(&x0, &x1);
    }

    // Protects from 0 division errors
    if (y0 == y2) {
        return; // This case returns a perpendicularly facing triangle
    } else if (y1 == y2) {
        // We can simply draw the flat-bottom triangle
        fill_flat_bottom_triangle(x0, y0, x1, y1, x2, y2, color);
        return;
    } else if (y0 == y1) {
        // We can simply draw the flat-top triangle
        fill_flat_top_triangle(x0, y0, x1, y1, x2, y2, color);
    } else {
        // Calculate the new vertex (Mx, My) using triangle similarity
        int My = y1;
        int Mx = ((float)(x2 - x0) * (y1 - y0)) / (float)(y2 - y0) + x0;

        // TODO: Draw flat-bottom triangle
        fill_flat_bottom_triangle(x0, y0, x1, y1, Mx, My, color);
        // TODO: Draw flat-top triangle
        fill_flat_top_triangle(x1, y1, Mx, My, x2, y2, color);    
    }    
}


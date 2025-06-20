#include <stdio.h>
#include <kvec.h>
#include <raylib.h>

#ifdef __cplusplus
extern "C" {
#endif
    #include "plumblism.h"
#ifdef __cplusplus
}
#endif

#define TILE_SIZE 60

void DrawX(int x, int y, Color color) {
    x = x * TILE_SIZE;
    y = y * TILE_SIZE;

    DrawLine(x, y, x + TILE_SIZE, y + TILE_SIZE, color);          // Top-left to bottom-right
    DrawLine(x + TILE_SIZE, y, x, y + TILE_SIZE, color);          // Top-right to bottom-left
}

int W, H;
int * buf = NULL;

bool is_within_bounds(spacial_t s, [[maybe_unused]] void * d) {
    return !(s.x < 0
        ||   s.y < 0
        ||   s.x > W
        ||   s.y > H
    );
}

bool my_clustered_is_blank(const spacial_t s, [[maybe_unused]] void * d) {
    return !buf[s.y * W + s.x];
}

#define SIMPLE_TILE_MAP
#define AT(s) \
    (s.y * W + s.x)
#define TO(n) (spacial_t) { \
    .x = (int)(n % W), \
    .y = (int)(n / W), \
}

#define IS_WITHIN_BOUNDS       is_within_bounds
#define IS_BLANK               my_clustered_is_blank

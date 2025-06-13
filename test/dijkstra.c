// @BAKE gcc -Iplumblism/source/ -I../source/ -o $*.out $@ plumblism/source/plumblism.c -lm -lraylib -ggdb
#include <stdio.h>

#include <kvec.h>
#include <raylib.h>
#include "plumblism.h"

#define TILE_SIZE 60

int W, H;
int * buf = NULL;

typedef struct {
    int x;
    int y;
} spacial_t;
typedef kvec_t(spacial_t) spacial_vector;

bool is_within_bounds(spacial_t s) {
    return !(s.x < 0
        ||   s.y < 0
        ||   s.x > W
        ||   s.y > H
    );
}

bool my_clustered_is_blank(const spacial_t s, [[maybe_unused]] void * d) {
    return !buf[s.y * W + s.x];
}

static inline
spacial_t up(const spacial_t i) {
    return (spacial_t) {
        .x = i.x,
        .y = i.y - 1,
    };
}

static inline
spacial_t down(const spacial_t i) {
    return (spacial_t) {
        .x = i.x,
        .y = i.y + 1,
    };
}

static inline
spacial_t right(const spacial_t i) {
    return (spacial_t) {
        .x = i.x + 1,
        .y = i.y,
    };
}

static inline
spacial_t left(const spacial_t i) {
    return (spacial_t) {
        .x = i.x - 1,
        .y = i.y,
    };
}

typedef spacial_t (*direction_fn)(const spacial_t);
const direction_fn directions[] = { up, down, left, right, NULL };

#define AT(s) \
    (s.y * W + s.x)
#define TO(n) (spacial_t) { \
    .x = (int)(n % W), \
    .y = (int)(n / W), \
}
#define CMP(s1, s2) s1.x == s2.x && s1.y == s2.y
#define IS_WITHIN_BOUNDS       is_within_bounds
#define IS_BLANK               my_clustered_is_blank
#define DIRECTIONS_BEGIN   directions
#define DIRECTIONS_NEXT(i) i++
#define DIRECTIONS_END     NULL

#include "dijkstra.inc"

void DrawX(int x, int y, Color color) {
    x = x * TILE_SIZE;
    y = y * TILE_SIZE;

    DrawLine(x, y, x + TILE_SIZE, y + TILE_SIZE, color);          // Top-left to bottom-right
    DrawLine(x + TILE_SIZE, y, x, y + TILE_SIZE, color);          // Top-right to bottom-left
}

signed main(void) {
    /* Map */
    FILE * f = fopen("test/small.pbm", "r");
    int len = read_pnm_header(f, PNM_BIT_BINARY, &W, &H, NULL);
    buf = alloca(len);
    read_pnm_data(f, PNM_BIT_BINARY, buf);
    fclose(f);
    /**/

    /* Raylib */
    InitWindow(W*TILE_SIZE, H*TILE_SIZE, "Pathos");
    SetTargetFPS(60);
    /**/

    /* Dijkstra */
    spacial_t start = (spacial_t) {
        .x = 0,
        .y = 0,
    };
    spacial_t end = (spacial_t) {
        .x = 6,
        .y = 6,
    };
    spacial_vector v = dijkstra(start, end, len, NULL);
    /**/

    while (!WindowShouldClose()) {
      BeginDrawing();

        ClearBackground(RAYWHITE);

        for (int i = 0; i < W; i++) {
            for (int h = 0; h < H; h++) {
                if (buf[h * W + i]) {
                    DrawRectangle(i*TILE_SIZE, h*TILE_SIZE, TILE_SIZE, TILE_SIZE, BLACK);
                }
            }
        }

        for (size_t i = 0; i < kv_size(v); i++) {
            spacial_t t = kv_A(v, i);
            DrawRectangle(t.x*TILE_SIZE, t.y*TILE_SIZE, TILE_SIZE, TILE_SIZE, YELLOW);
        }

        DrawX(start.x, start.y, BLUE);
        DrawX(end.x, end.y, RED);

      EndDrawing();
    }

    CloseWindow();

    return 0;
}

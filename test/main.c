// @BAKE $CC -I../source -o $*.out $@ plumblism/source/plumblism.c -std=c23 -Wall -Wextra -Wpedantic -lm -ldictate -lraylib -lgvc -lcgraph -ggdb
#include <stdlib.h>
#include <raylib.h>
#include <kvec.h>
#include "plumblism/source/plumblism.h"
#include <alloca.h>

typedef struct {
    int x;
    int y;
} spacial_t;
typedef kvec_t(spacial_t) spacial_vector;

#define TILE_SIZE 20

int width, height;
int * map;

const int cluster_size = 10;

#define COMA ,
#define OFF(a, n) a[n]

typedef struct {
    spacial_t pos; // NOTE: RELATIVE compared to other clusters
    spacial_vector e;
} cluster_t;

bool is_within_bounds(spacial_t s, cluster_t * d) {
    return !(s.x < (d->pos.x*cluster_size)
        ||   s.y < (d->pos.y*cluster_size)
        ||   s.x > (d->pos.x*cluster_size) + cluster_size - 1
        ||   s.y > (d->pos.y*cluster_size) + cluster_size - 1
    );
}

bool my_clustered_is_blank(const spacial_t s, [[maybe_unused]] cluster_t * d) {
    return !map[s.y * width + s.x];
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

//#define STAR_SUBNAME clustered
//#define STAR_NAME a_star_clustered
#define USER_TYPE cluster_t *
#define AT(s) \
    ((s.y-(user_data->pos.y*cluster_size)) * cluster_size + (s.x-(user_data->pos.x*cluster_size)))
#define TO(n) (spacial_t) { \
    .x = (int)( (n % cluster_size) + (user_data->pos.x * cluster_size) ), \
    .y = (int)( (n / cluster_size) + (user_data->pos.y * cluster_size) ), \
};
#define IS_WITHIN_BOUNDS       is_within_bounds
#define IS_BLANK               my_clustered_is_blank
#define DIRECTIONS_BEGIN   directions
#define DIRECTIONS_NEXT(i) i++
#define DIRECTIONS_END     NULL

void DrawTileLine(spacial_t a, spacial_t b) {
    int a_x = (a.x * TILE_SIZE) + (TILE_SIZE / 2);
    int a_y = (a.y * TILE_SIZE) + (TILE_SIZE / 2);
    int b_x = (b.x * TILE_SIZE) + (TILE_SIZE / 2);
    int b_y = (b.y * TILE_SIZE) + (TILE_SIZE / 2);
    DrawLine(a_x, a_y, b_x, b_y, BLUE);
}

void DrawClusters(void) {
    for (int i = 0; i < width; i++) {
        int h = TILE_SIZE*cluster_size*i;
        DrawLine(h, 0, h, TILE_SIZE*height, RED);
    }

    for (int i = 0; i < height; i++) {
        int h = TILE_SIZE*cluster_size*i;
        DrawLine(0, h, TILE_SIZE*width, h, RED);
    }
}

#include "hpa.h"

signed main(void) {
    /* Map */
    FILE * map_file = fopen("documentation/figure_1.pbm", "r");
    int map_size = read_pnm_header(map_file, PNM_BIT_BINARY, &width, &height, NULL);
    map = (int*)malloc(map_size);
    read_pnm_data(map_file, PNM_BIT_BINARY, map);
    /**/

    InitWindow(width*TILE_SIZE, height*TILE_SIZE, "Pathos");

    SetTargetFPS(60);

    /* HPA */
    hpa_preprocess(map);
    /**/

    while (!WindowShouldClose()) {
      BeginDrawing();

        ClearBackground(RAYWHITE);

        for (int i = 0; i < width; i++) {
            for (int h = 0; h < height; h++) {
                if (map[h * width + i]) {
                    DrawRectangle(i*TILE_SIZE, h*TILE_SIZE, TILE_SIZE, TILE_SIZE, BLACK);
                }
            }
        }

        for (size_t i = 0; i < kv_size(touched); i++) {
            spacial_t t = kv_A(touched, i);
            DrawRectangle(t.x*TILE_SIZE, t.y*TILE_SIZE, TILE_SIZE, TILE_SIZE, YELLOW);
        }

        for (size_t i = 0; i < kv_size(edges); i++) {
            edge_t e = kv_A(edges, i);
            DrawTileLine(e.a, e.b);
        }

        DrawClusters();

      EndDrawing();
    }

    CloseWindow();

    return 0;
}

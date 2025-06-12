// @BAKE g++ -o $*.out $@ plumblism/source/plumblism.c -std=c23 -lm -ldictate -lraylib -lgvc -lcgraph -ggdb
#include <stdlib.h>
#include <raylib.h>
#include <vector.h>
extern "C" {
#include "plumblism/source/plumblism.h"
}

using namespace std;

typedef struct {
    int x;
    int y;
} spacial_t;

typedef struct {
    spacial_t a;
    spacial_t b;
    int distance;
} edge_t;
vector<edge_t> edges;

vector<spacial_t> touched;

#define TILE_SIZE 20

int width, height;
int * map;

const int cluster_size = 10;

#define COMA ,
#define AT(a, s)  a[s.y * width + s.x]
#define OFF(a, n) a[n]

#include "a_star.inc"

class cluster {
    vetor<spacial_t> e;
};

void hpa(int * map) {
    build_entrances(map);
}

signed main(void) {
    /* Map */
    FILE * map_file = fopen("figure_1.pbm", "r");
    int map_size = read_pnm_header(map_file, PNM_BIT_BINARY, &width, &height, NULL);
    map = (int*)malloc(map_size);
    read_pnm_data(map_file, PNM_BIT_BINARY, map);
    /**/

    InitWindow(width*TILE_SIZE, height*TILE_SIZE, "Pathos");

    SetTargetFPS(60);

    /* A */
    map_width = width;
    map_height = height;
    map_star = map;
    /**/

    /* HPA */
    hpa(map);
    /**/

    while (!WindowShouldClose()) {
      BeginDrawing();

        ClearBackground(RAYWHITE);

        // Draw map
        for (int i = 0; i < width; i++) {
            for (int h = 0; h < height; h++) {
                if (map[h * width + i]) {
                    DrawRectangle(i*TILE_SIZE, h*TILE_SIZE, TILE_SIZE, TILE_SIZE, BLACK);
                }
            }
        }

        // Draw paths
        for (int i = 0; i < touched.size(); i++) {
            spacial_t t = touched[i];
            DrawRectangle(t.x*TILE_SIZE, t.y*TILE_SIZE, TILE_SIZE, TILE_SIZE, YELLOW);
        }

        // Draw edges
        for (int i = 0; i < edges.size(); i++) {
            edge_t e = edges[i];
            int a_x = (e.a.x * TILE_SIZE) + (TILE_SIZE / 2);
            int a_y = (e.a.y * TILE_SIZE) + (TILE_SIZE / 2);
            int b_x = (e.b.x * TILE_SIZE) + (TILE_SIZE / 2);
            int b_y = (e.b.y * TILE_SIZE) + (TILE_SIZE / 2);
            DrawLine(a_x, a_y, b_x, b_y, BLUE);
        }

        // Draw clusters 
        for (int i = 0; i < width; i++) {
            int h = TILE_SIZE*cluster_size*i;
            DrawLine(h, 0, h, TILE_SIZE*height, RED);
        }
        for (int i = 0; i < height; i++) {
            int h = TILE_SIZE*cluster_size*i;
            DrawLine(0, h, TILE_SIZE*width, h, RED);
        }

      EndDrawing();
    }

    CloseWindow();

    return 0;
}

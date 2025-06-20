/* @BAKE
    gcc -c plumblism/source/plumblism.c
    gcc -Iplumblism/source/ -I../source/ -o $*.out $@ plumblism.o -lm -lraylib -ggdb -Wall -Wextra -Wpedantic
    #g++ -std=c++23 -Iplumblism/source/ -I../source/ -o $*.out $@ plumblism.o -lm -lraylib -ggdb -Wall -Wextra -Wpedantic
   @STOP
*/
#include "simple_tile_map.inc"

#include "test_common.h"

#include "a_star.inc"

signed main(void) {
    /* Map */
    FILE * f = fopen("test/small.pbm", "r");
    int len = read_pnm_header(f, PNM_BIT_BINARY, &W, &H, NULL);
    buf = (int*)alloca(len);
    read_pnm_data(f, PNM_BIT_BINARY, buf);
    fclose(f);
    /**/

    /* Raylib */
    InitWindow(W*TILE_SIZE, H*TILE_SIZE, "Pathos - Dijkstra");
    SetTargetFPS(60);
    /**/

    /* A* */
    spacial_t start = (spacial_t) {
        .x = 0,
        .y = 0,
    };
    spacial_t end = (spacial_t) {
        .x = 6,
        .y = 6,
    };
    spacial_vector v = a_star(start, end, len, NULL);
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

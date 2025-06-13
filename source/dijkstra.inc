#include <string.h>
#include <limits.h>
#include <kvec.h>

#include "defaults.inc"

spacial_vector construct_dijkstra_path(
    spacial_t start,
    spacial_t end,
    int * distances,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;
    kv_init(r);

    kv_push(spacial_t, r, end);

    int min_distance = INT_MAX;
    spacial_t hit_node;

    while (true) {
        for (
          const direction_fn * d_fn = DIRECTIONS_BEGIN;
          *d_fn != DIRECTIONS_END;
          DIRECTIONS_NEXT(d_fn)
        ) {
            spacial_t node = (*d_fn)(kv_A(r, kv_size(r)-1));
            if (IS_WITHIN_BOUNDS(node, user_data)) {
                if (distances[AT(node)] < min_distance) {
                    min_distance = distances[AT(node)];
                    hit_node = node;
                }
            }
        }

        kv_push(spacial_t, r, hit_node);

        if (CMP(kv_A(r, kv_size(r)-1), start)) {
            break;
        }
    }

    return r;
}

spacial_vector dijkstra(
    spacial_t start,
    spacial_t end,
    size_t n_tiles,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;

    bool * visited   = (bool*)ALLOC(n_tiles*sizeof(bool));
    int  * costs     = (int*)ALLOC(n_tiles*sizeof(int));
    int  * distances = (int*)(DISTANCE_ALLOC(n_tiles*sizeof(int)));

    memset(visited, false, sizeof(bool)*n_tiles);

    for (size_t i = 0; i < n_tiles; i++) {
        costs[i] = (!IS_BLANK(TO(i), user_data)) * 1000 + 1;
    }
    costs[AT_(start)] = 0;
    costs[AT_(end)]   = 0;

    for (size_t i = 0; i < n_tiles; i++) {
        distances[i] = INT_MAX;
    }
    distances[AT_(start)] = 0;

    spacial_t current_node = start;
    while (true) {
        for (
          const direction_fn * d_fn = DIRECTIONS_BEGIN;
          *d_fn != DIRECTIONS_END;
          DIRECTIONS_NEXT(d_fn)
        ) {
            spacial_t potential_node = (*d_fn)(current_node);
            if (IS_WITHIN_BOUNDS(potential_node, user_data)) {
                if (!visited[AT_(potential_node)]) {
                    int distance = distances[AT_(current_node)]
                                 + costs[AT_(potential_node)]
                    ;

                    if (distance < distances[AT_(potential_node)]) {
                        distances[AT_(potential_node)] = distance;
                    }
                }
            }
        }

        visited[AT_(current_node)] = true;

        int n = INT_MAX;
        int h;
        for (size_t i = 0; i < n_tiles; i++) {
            if (!visited[i]
            &&  distances[i] < n) {
                n = distances[i];
                h = i;
            }
        }

        if (n == INT_MAX) {
            kv_init(r);
            goto end;
        }

        current_node = TO(h);

        if (CMP(current_node, end)) {
            break;
        }
    }

    r = construct_dijkstra_path(start, end, distances, user_data);
 
  end:
    FREE(visited);
    FREE(costs);
    DISTANCE_FREE(distances);

    return r;
}

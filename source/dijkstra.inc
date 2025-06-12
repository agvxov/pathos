#include <string.h>
#include <limits.h>
#include <kvec.h>
#include "list.h"

/*
    TODO:
        > C++ class interface
 */

typedef spacial_t (*direction_fn)(const spacial_t);

spacial_vector construct_dijkstra_path(spacial_t start, spacial_t end, int * distances) {
    spacial_vector r;
    kv_init(r);

    kv_push(spacial_t, r, end);

    int min_distance = INT_MAX;
    spacial_t hit_node;

    while (true) {
        for (int i = 0; directions[i] != NULL; i++) {
            spacial_t node = directions[i](kv_A(r, kv_size(r)-1));
            if (is_within_bounds(node)) {
                if (AT(distances, node) < min_distance) {
                    min_distance = AT(distances, node);
                    hit_node = node;
                }
            }
        }

        kv_push(spacial_t, r, hit_node);

        if (kv_A(r, kv_size(r)-1).x == start.x
        &&  kv_A(r, kv_size(r)-1).y == start.y) {
            break;
        }
    }

    return r;
}

spacial_vector dijkstra(spacial_t start, spacial_t end, boolean_fn is_blank, size_t n_tiles) {
    bool visited[n_tiles];
    int costs[n_tiles];
    int distances[n_tiles];

    memset(visited, false, sizeof(bool)*n_tiles);

    for (int i = 0; i < n_tiles; i++) {
        OFF(costs, i) = (!is_blank(i)) * 1000 + 1;
    }
    AT(costs, start) = 0;
    AT(costs, end)   = 0;

    for (int i = 0; i < n_tiles; i++) {
        OFF(distances, i) = INT_MAX;
    }
    AT(distances, start) = 0;

    spacial_t current_node = start;
    while (true) {
        for (const direction_fn * i = directions; *i != NULL; i++) {
            spacial_t potential_node = (*i)(current_node);
            if (is_within_bounds(potential_node)) {
                if (!AT(visited, potential_node)) {
                    int distance = AT(distances, current_node)
                                 + AT(costs, potential_node)
                    ;

                    if (distance < AT(distances, potential_node)) {
                        AT(distances, potential_node) = distance;
                    }
                }
            }
        }

        AT(visited, current_node) = true;

        spacial_t m;
        int n = INT_MAX;
        int h;
        for (int i = 0; i < n_tiles; i++) {
            if (!OFF(visited, i)
            &&  OFF(distances, i) < n) {
                n = OFF(distances, i);
                h = i;
            }
        }

        current_node = TO(h);

        if (current_node.x == end.x
        &&  current_node.y == end.y) {
            break;
        }
    }

    return construct_dijkstra_path(start, end, distances);
}

spacial_vector construct_a_star_path(spacial_t start, spacial_t end, int * come_from) {
    spacial_vector r;
    kv_init(r);

    //for (int i = 0; i < 5*7; i++) {
    //    dictate(OFF(come_from, i), " ");                   
    //    if ((i + 1) % map_width == 0) { dictate("\n"); }
    //}

    spacial_t current = end;
    while (AT(come_from, current)) {
        current = TO(AT(come_from, current));
        kv_push(spacial_t, r, current);
    }

    kv_push(spacial_t, r, start);

    return r;
}

spacial_vector a_star(spacial_t start, spacial_t end, boolean_fn is_blank, size_t n_tiles) {
    int come_from[n_tiles];
    int costs[n_tiles];
    int fscore[n_tiles];
    klist_t(spacial_t) open_nodes;
    kl_init(open_nodes);
    kl_add(spacial_t, open_nodes, start);

    AT(come_from, start) = 0;

    for (int i = 0; i < n_tiles; i++) {
        OFF(costs, i) = INT_MAX;
    }
    AT(costs, start) = 0;

    for (int i = 0; i < n_tiles; i++) {
        OFF(fscore, i) = INT_MAX;
    }
    AT(fscore, start) = H(start, end);

    while (kv_size(open_nodes) != 0) {
        kliter_t(spacial_t) n = kl_begin(open_nodes);
        for (kliter_t(spacial_t) i = kl_begin(open_nodes); i; i = kl_next(open_nodes, i)) {
            if (AT(fscore, kl_d(i)) < AT(fscore, kl_d(n))) {
                n = (void*)i;
            }

        }
        spacial_t current_node = kl_d(n);

        if (current_node.x == end.x
        &&  current_node.y == end.y) {
            kl_destroy(open_nodes);
            return construct_a_star_path(start, end, come_from);
        }

        kl_remove(open_nodes, n);

        for (const direction_fn * i = directions; *i != NULL; i++) {
            spacial_t potential_node = (*i)(current_node);
            if (is_within_bounds(potential_node)
            &&  is_blank(FROM(potential_node))) {
                int t = AT(costs, current_node) + 1;
                if (t < AT(costs, potential_node)) {
                    AT(come_from, potential_node) = FROM(current_node);
                    AT(costs, potential_node) = t;
                    AT(fscore, potential_node) = t + H(potential_node, end);

                    // XXX: duplication
                    kl_add(spacial_t, open_nodes, potential_node);
                }
            }
        }
    }

    kl_destroy(open_nodes);
    exit(1);
}

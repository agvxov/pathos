#include <limits.h>
#include "list.h"

int map_width;
int map_height;
int * map_star;

#define TO(n)     (spacial_t) { .x = n % map_width, .y = n / map_width, };
#define FROM(s)   s.y * map_width + s.x
#define H(s, e)   abs(e.x - s.x) + abs(e.y - s.x)

bool is_within_bounds(spacial_t s) {
    return !(s.x < 0
        ||   s.y < 0
        ||   s.x > (map_width-1)
        ||   s.y > (map_height-1)
    );
}

bool my_is_blank(const int i) {
    return !OFF(map, i);
}

static inline
spacial_t up(const spacial_t i) {
    return (spacial_t) {
        .x = i.x,
        .y = i.y + 1,
    };
}

static inline
spacial_t down(const spacial_t i) {
    return (spacial_t) {
        .x = i.x,
        .y = i.y - 1,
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

typedef bool (*boolean_fn)(const int);

vector<spacial_t> construct_a_star_path(spacial_t start, spacial_t end, int * come_from) {
    vector<spacial_t> r;
    kv_init(r);

    //for (int i = 0; i < 5*7; i++) {
    //    dictate(OFF(come_from, i), " ");                   
    //    if ((i + 1) % map_width == 0) { dictate("\n"); }
    //}

    spacial_t current = end;
    while (AT(come_from, current)) {
        current = TO(AT(come_from, current));
        r.push_back(r, current);
    }

    r.push_back(r, start);

    return r;
}

vector<spacial_t> a_star(spacial_t start, spacial_t end, boolean_fn is_blank, size_t n_tiles) {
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

    return vector<spacial_t>();
}

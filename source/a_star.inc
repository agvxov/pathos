// --- Defaults
#include "defaults.inc"

// --- Core
#include <hlist.h>
#include <limits.h>

spacial_vector NAME(construct_star)(
    spacial_t start,
    spacial_t end,
    int * come_from,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;
    hv_init(r);

    spacial_t current_point = end;
    while (come_from[AT(current_point)]) {
        current_point = TO(come_from[AT(current_point)]);
        hv_add(r, current_point);
    }

    hv_add(r, start);

    return r;
}

spacial_vector NAME(a_star) (
    const spacial_t start,
    const spacial_t end,
    const size_t n_tiles,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;

    assert(n_tiles > 0);

    int * come_from = (int*)ALLOC(n_tiles*sizeof(int));
    int * costs     = (int*)ALLOC(n_tiles*sizeof(int));
    int * fscore    = (int*)ALLOC(n_tiles*sizeof(int));
    hlist_t(spacial_t) open_nodes;
    hl_init(open_nodes);

    // ---
    hl_add(open_nodes, start);

  #if 1
    for (size_t i = 0; i < n_tiles; i++) {
        come_from[i] = 0;
    }
  #endif
    come_from[AT_(start)] = 0;

    for (size_t i = 0; i < n_tiles; i++) {
        costs[i] = INT_MAX;
    }
    costs[AT_(start)] = 0;

    for (size_t i = 0; i < n_tiles; i++) {
        fscore[i] = INT_MAX;
    }
    fscore[AT_(start)] = H(start, end);

    // ---
    while (hl_size(open_nodes) != 0) {
        hliter_t(open_nodes) min_iter = hl_begin(open_nodes);
        for (hliter_t(open_nodes) i = hl_begin(open_nodes); i; i = hl_next(open_nodes, i)) {
            if (fscore[AT_(hl_d(i))] < fscore[AT_(hl_d(min_iter))]) {
                min_iter = i;
            }
        }
        spacial_t current_node = hl_d(min_iter);

        if (current_node.x == end.x
        &&  current_node.y == end.y) {
            r = NAME(construct_star)(start, end, come_from, user_data);
            goto end;
        }

        hl_remove(open_nodes, min_iter);

        for (
          const direction_fn * d_fn = DIRECTIONS_BEGIN;
          *d_fn != DIRECTIONS_END;
          DIRECTIONS_NEXT(d_fn)
        ) {
            spacial_t potential_node = (*d_fn)(current_node);

            if (!IS_WITHIN_BOUNDS(potential_node, user_data)
            ||  !IS_BLANK(potential_node, user_data)) {
                continue;
            }

            int tentative_cost = costs[AT_(current_node)] + 1;
            if (tentative_cost < costs[AT_(potential_node)]) {
                come_from[AT_(potential_node)] = AT_(current_node);
                costs[AT_(potential_node)]     = tentative_cost;
                fscore[AT_(potential_node)]    = tentative_cost + H(potential_node, end);

                bool already_in_list = false;
                for (hliter_t(open_nodes) i = hl_begin(open_nodes); i; i = hl_next(open_nodes, i)) {
                    if (hl_d(i).x == potential_node.x
                    &&  hl_d(i).y == potential_node.y) {
                        already_in_list = true;
                        break;
                    }
                }

                if (!already_in_list) {
                    hl_add(open_nodes, potential_node);
                }
            }
        }
    }

    hv_init(r); // No path, empty return

  end:
    hl_delete(open_nodes);
    FREE(come_from);
    FREE(costs);
    FREE(fscore);

    return r;
}

#undef STAR_SUBNAME
#undef AT 
#undef USER_TYPE
#undef IS_WITHIN_BOUNDS

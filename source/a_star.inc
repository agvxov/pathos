/* This include file follows the X macro pattern.
 *
 * The following macros have to be defined correctly for it to work.
 *  STAR_NAME - a postfix for global unique identifiers
 *  USER_TYPE - typename for arbitrary user data, alternative to void*
 *
 * Along with the following possibly macro (recommended) functions:
 *  AT(s)        - map spacial_t to local buffer index
 *  FROM()       - 
 *
 *  H(s, e)      - heuristic function for A*; has default
 *
 *  STAR_ALLOC(n)
 *  STAR_FREE(p)
 *
 *  DIRECTIONS_BEGIN
 *  DIRECTIONS_NEXT(iterator)
 *  DIRECTIONS_END
 */

// --- Defaults
#ifndef USER_TYPE
#  define USER_TYPE void*
#endif
#ifndef H
#  define H(s, e)   abs(e.x - s.x) + abs(e.y - s.y)
#endif
#ifndef STAR_ALLOC
#  define STAR_ALLOC malloc
#  define STAR_FREE  free
/* Recommendation if allowed:
#  define STAR_ALLOC(n) alloca
#  define STAR_FREE(p)
*/
#endif

// --- Assertions
#include <assert.h>
#define AT_(s) (assert(AT(s) >= 0l && (size_t)AT(s) < n_tiles), AT(s))

// --- Core
#include <klist.h>
#include <limits.h>

spacial_vector CONSTRUCT_STAR_NAME(
    spacial_t start,
    spacial_t end,
    int * come_from,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;
    kv_init(r);

    spacial_t current_point = end;
    while (come_from[AT(current_point)]) {
        current_point = TO(come_from[AT(current_point)]);
        kv_push(spacial_t, r, current_point);
    }

    kv_push(spacial_t, r, start);

    return r;
}

//spacial_vector STAR_NAME (
spacial_vector a_star_clustered(
    const spacial_t start,
    const spacial_t end,
    const size_t n_tiles,
    [[maybe_unused]] USER_TYPE user_data
) {
    spacial_vector r;

    assert(n_tiles > 0);

    int * come_from = (int*)STAR_ALLOC(n_tiles*sizeof(int));
    int * costs     = (int*)STAR_ALLOC(n_tiles*sizeof(int));
    int * fscore    = (int*)STAR_ALLOC(n_tiles*sizeof(int));
    klist_t(spacial_t) open_nodes;
    kl_init(open_nodes);

    // ---
    kl_add(spacial_t, open_nodes, start);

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
    while (kl_size(open_nodes) != 0) {
        kliter_t(spacial_t) min_iter = kl_begin(open_nodes);
        for (kliter_t(spacial_t) i = kl_begin(open_nodes); i; i = kl_next(open_nodes, i)) {
            if (fscore[AT_(kl_d(i))] < fscore[AT_(kl_d(min_iter))]) {
                min_iter = (void*)i;
            }
        }
        spacial_t current_node = kl_d(min_iter);

        if (current_node.x == end.x
        &&  current_node.y == end.y) {
            kl_destroy(open_nodes);
            r = CONSTRUCT_STAR_NAME(start, end, come_from, user_data);
            goto end;
        }

        kl_remove(open_nodes, min_iter);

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
                for (kliter_t(spacial_t) i = kl_begin(open_nodes); i; i = kl_next(open_nodes, i)) {
                    if (kl_d(i).x == potential_node.x
                    &&  kl_d(i).y == potential_node.y) {
                        already_in_list = true;
                        break;
                    }
                }

                if (!already_in_list) {
                    kl_add(spacial_t, open_nodes, potential_node);
                }
            }
        }
    }

    kv_init(r); // No path, empty return

  end:
    kl_destroy(open_nodes);
    STAR_FREE(come_from);
    STAR_FREE(costs);
    STAR_FREE(fscore);

    return r;
}

#undef STAR_SUBNAME
#undef AT 
#undef USER_TYPE
#undef IS_WITHIN_BOUNDS

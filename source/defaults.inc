/* This include library follows the X macro pattern.
 * The following macros have to be defined correctly for it to work.
 *
 * # Common:
 *  NAME      - a postfix for global unique identifiers
 *  USER_TYPE - typename for arbitrary user data, alternative to void*
 *  ALLOC(n)
 *  FREE(p)
 *
 * # Dijkstra:
 *  // useful for preserving the distance map
 *  // e.g. for showing a player what tiles are he can move to
 *  DISTANCE_ALLOC
 *  DISTANCE_FREE
 *
 * # A star:
 *  AT(s)        - map spacial_t to local buffer index
 *  FROM()       - 
 *
 *  H(s, e)      - heuristic function for A*; has default
 *
 *
 *  DIRECTIONS_BEGIN
 *  DIRECTIONS_NEXT(iterator)
 *  DIRECTIONS_END
 */

#ifndef USER_TYPE
#  define USER_TYPE void*
#endif

#ifndef H
#  define H(s, e)   abs(e.x - s.x) + abs(e.y - s.y)
#endif

#ifndef ALLOC
#  define ALLOC malloc
#  define FREE  free
/* Recommendation if allowed:
#  define ALLOC(n) alloca
#  define FREE(p)
*/
#endif

#ifndef DISTANCE_ALLOC
#  define DISTANCE_ALLOC ALLOC
#  define DISTANCE_FREE  FREE
#endif

// --- Biased defaults
#ifdef SIMPLE_TILE_MAP
#endif

// --- Assertions
#include <assert.h>
#define AT_(s) (assert(AT(s) >= 0l && (size_t)AT(s) < n_tiles), AT(s))

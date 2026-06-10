#include <hvec.h>

#ifndef SPACIAL_T
typedef struct {
  int x;
  int y;
} spacial_t;
#else
#  define spacial_t SPACIAL_T
#endif

typedef hvec_t(spacial_t) spacial_vector;

#define CMP(s1, s2) s1.x == s2.x && s1.y == s2.y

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

#define DIRECTIONS_BEGIN   directions
#define DIRECTIONS_NEXT(i) i++
#define DIRECTIONS_END     NULL

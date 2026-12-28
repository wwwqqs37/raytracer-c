#ifndef RNG_H
#define RNG_H

#include <stdint.h>

/* xorshift64：确定、可复现，渲染结果只取决于种子。 */
typedef struct {
  uint64_t state;
} rng;

static inline rng rng_new(uint64_t seed) {
  rng r;
  r.state = seed ? seed : 0x9E3779B97F4A7C15ULL;
  return r;
}

static inline uint64_t rng_next(rng *r) {
  r->state ^= r->state << 13;
  r->state ^= r->state >> 7;
  r->state ^= r->state << 17;
  return r->state;
}

/* [0, 1) 上的均匀分布。 */
static inline double rng_uniform(rng *r) {
  return (double)(rng_next(r) >> 11) / 9007199254740992.0;
}

static inline double rng_range(rng *r, double lo, double hi) { return lo + (hi - lo) * rng_uniform(r); }

#endif

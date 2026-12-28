#ifndef RAY_H
#define RAY_H

#include "vec3.h"

typedef struct {
  vec3 origin;
  vec3 dir;
} ray;

static inline vec3 ray_at(const ray *r, double t) { return vadd(r->origin, vscale(r->dir, t)); }

#endif

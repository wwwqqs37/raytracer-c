#ifndef AABB_H
#define AABB_H

#include "ray.h"

typedef struct {
  vec3 min;
  vec3 max;
} aabb;

aabb aabb_empty(void);
aabb aabb_sphere(vec3 center, double radius);
aabb aabb_union(aabb a, aabb b);
int aabb_hit(const aabb *box, const ray *r, double t_min, double t_max);

#endif

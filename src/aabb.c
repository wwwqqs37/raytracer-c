#include "aabb.h"

#include <float.h>

aabb aabb_empty(void) {
  aabb box;
  box.min = v3(DBL_MAX, DBL_MAX, DBL_MAX);
  box.max = v3(-DBL_MAX, -DBL_MAX, -DBL_MAX);
  return box;
}

aabb aabb_sphere(vec3 center, double radius) {
  aabb box;
  box.min = v3(center.x - radius, center.y - radius, center.z - radius);
  box.max = v3(center.x + radius, center.y + radius, center.z + radius);
  return box;
}

aabb aabb_union(aabb a, aabb b) {
  aabb box;
  box.min = v3(fmin(a.min.x, b.min.x), fmin(a.min.y, b.min.y), fmin(a.min.z, b.min.z));
  box.max = v3(fmax(a.max.x, b.max.x), fmax(a.max.y, b.max.y), fmax(a.max.z, b.max.z));
  return box;
}

/* slab 法。方向分量接近 0 时单独判断，避免 0/0 产生 NaN 污染比较。 */
int aabb_hit(const aabb *box, const ray *r, double t_min, double t_max) {
  const double origin[3] = {r->origin.x, r->origin.y, r->origin.z};
  const double dir[3] = {r->dir.x, r->dir.y, r->dir.z};
  const double lo[3] = {box->min.x, box->min.y, box->min.z};
  const double hi[3] = {box->max.x, box->max.y, box->max.z};

  for (int i = 0; i < 3; i++) {
    if (fabs(dir[i]) < 1e-12) {
      if (origin[i] < lo[i] || origin[i] > hi[i]) return 0;
      continue;
    }
    double inv = 1.0 / dir[i];
    double t0 = (lo[i] - origin[i]) * inv;
    double t1 = (hi[i] - origin[i]) * inv;
    if (t0 > t1) {
      double tmp = t0;
      t0 = t1;
      t1 = tmp;
    }
    if (t0 > t_min) t_min = t0;
    if (t1 < t_max) t_max = t1;
    if (t_max < t_min) return 0;
  }
  return 1;
}

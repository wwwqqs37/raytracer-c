#ifndef VEC3_H
#define VEC3_H

#include <math.h>

typedef struct {
  double x, y, z;
} vec3;

static inline vec3 v3(double x, double y, double z) {
  vec3 v = {x, y, z};
  return v;
}

static inline vec3 vadd(vec3 a, vec3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline vec3 vsub(vec3 a, vec3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline vec3 vscale(vec3 a, double t) { return v3(a.x * t, a.y * t, a.z * t); }
static inline vec3 vmul(vec3 a, vec3 b) { return v3(a.x * b.x, a.y * b.y, a.z * b.z); }
static inline vec3 vneg(vec3 a) { return v3(-a.x, -a.y, -a.z); }
static inline double vdot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline vec3 vcross(vec3 a, vec3 b) {
  return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline double vlen(vec3 a) { return sqrt(vdot(a, a)); }

static inline vec3 vnormalize(vec3 a) {
  double len = vlen(a);
  return len > 0.0 ? vscale(a, 1.0 / len) : v3(0.0, 0.0, 0.0);
}

static inline vec3 vreflect(vec3 v, vec3 n) { return vsub(v, vscale(n, 2.0 * vdot(v, n))); }

#endif

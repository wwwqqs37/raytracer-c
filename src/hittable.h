#ifndef HITTABLE_H
#define HITTABLE_H

#include <stddef.h>

#include "aabb.h"
#include "ray.h"

typedef enum { HIT_SPHERE, HIT_LIST, HIT_BVH } hittable_kind;

typedef struct {
  int kind; /* 0 = lambert，1 = metal，2 = dielectric */
  vec3 albedo;
  double fuzz;
  double ir;
} material;

typedef struct {
  vec3 p;
  vec3 normal;
  double t;
  int front_face;
  const material *mat;
} hit_record;

typedef struct {
  vec3 center;
  double radius;
  material mat;
} sphere;

typedef struct hittable hittable;
struct hittable {
  hittable_kind kind;
  sphere sph;              /* HIT_SPHERE 时有效 */
  const hittable **items;  /* HIT_LIST / HIT_BVH 的子节点 */
  size_t count;
  aabb box;
};

hittable hittable_sphere(vec3 center, double radius, material mat);
hittable hittable_list(const hittable **items, size_t count);
int hittable_hit(const hittable *h, const ray *r, double t_min, double t_max, hit_record *rec);

#endif

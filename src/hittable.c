#include "hittable.h"

#include <math.h>

static int sphere_hit(const sphere *s, const ray *r, double t_min, double t_max, hit_record *rec) {
  vec3 oc = vsub(r->origin, s->center);
  double a = vdot(r->dir, r->dir);
  double half_b = vdot(oc, r->dir);
  double c = vdot(oc, oc) - s->radius * s->radius;
  double disc = half_b * half_b - a * c;
  if (disc < 0.0) return 0;

  double sq = sqrt(disc);
  double root = (-half_b - sq) / a;
  if (root < t_min || root > t_max) {
    root = (-half_b + sq) / a;
    if (root < t_min || root > t_max) return 0;
  }

  rec->t = root;
  rec->p = ray_at(r, root);
  vec3 outward = vscale(vsub(rec->p, s->center), 1.0 / s->radius);
  rec->front_face = vdot(r->dir, outward) < 0.0;
  rec->normal = rec->front_face ? outward : vneg(outward);
  rec->mat = &s->mat;
  return 1;
}

hittable hittable_sphere(vec3 center, double radius, material mat) {
  hittable h;
  h.kind = HIT_SPHERE;
  h.sph.center = center;
  h.sph.radius = radius;
  h.sph.mat = mat;
  h.items = NULL;
  h.count = 0;
  h.box = aabb_sphere(center, radius);
  return h;
}

hittable hittable_list(const hittable **items, size_t count) {
  hittable h;
  h.kind = HIT_LIST;
  h.items = items;
  h.count = count;
  h.box = aabb_empty();
  for (size_t i = 0; i < count; i++) h.box = aabb_union(h.box, items[i]->box);
  return h;
}

int hittable_hit(const hittable *h, const ray *r, double t_min, double t_max, hit_record *rec) {
  if (h->kind == HIT_SPHERE) return sphere_hit(&h->sph, r, t_min, t_max, rec);
  if (h->kind == HIT_BVH && !aabb_hit(&h->box, r, t_min, t_max)) return 0;

  int hit_any = 0;
  double closest = t_max;
  hit_record temp;
  for (size_t i = 0; i < h->count; i++) {
    if (hittable_hit(h->items[i], r, t_min, closest, &temp)) {
      hit_any = 1;
      closest = temp.t;
      *rec = temp;
    }
  }
  return hit_any;
}

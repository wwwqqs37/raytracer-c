#include "material.h"

#include <math.h>

vec3 random_in_unit_sphere(rng *g) {
  for (;;) {
    vec3 p = v3(rng_range(g, -1.0, 1.0), rng_range(g, -1.0, 1.0), rng_range(g, -1.0, 1.0));
    if (vdot(p, p) < 1.0) return p;
  }
}

vec3 random_unit_vector(rng *g) { return vnormalize(random_in_unit_sphere(g)); }

material material_lambert(vec3 albedo) {
  material m;
  m.kind = 0;
  m.albedo = albedo;
  m.fuzz = 0.0;
  m.ir = 1.0;
  return m;
}

material material_metal(vec3 albedo, double fuzz) {
  material m;
  m.kind = 1;
  m.albedo = albedo;
  m.fuzz = fuzz < 1.0 ? fuzz : 1.0;
  m.ir = 1.0;
  return m;
}

material material_dielectric(double ir) {
  material m;
  m.kind = 2;
  m.albedo = v3(1.0, 1.0, 1.0);
  m.fuzz = 0.0;
  m.ir = ir;
  return m;
}

static double schlick(double cosine, double ref_idx) {
  double r0 = (1.0 - ref_idx) / (1.0 + ref_idx);
  r0 = r0 * r0;
  return r0 + (1.0 - r0) * pow(1.0 - cosine, 5.0);
}

static void refract(vec3 uv, vec3 n, double etai_over_etat, vec3 *out) {
  double cos_theta = fmin(vdot(vneg(uv), n), 1.0);
  vec3 perp = vscale(vadd(uv, vscale(n, cos_theta)), etai_over_etat);
  double perp_len = vlen(perp);
  vec3 parallel = vscale(n, -sqrt(fabs(1.0 - perp_len * perp_len)));
  *out = vadd(perp, parallel);
}

int material_scatter(const material *m, const ray *r_in, const hit_record *rec, vec3 *attenuation,
                     ray *scattered, rng *g) {
  if (m->kind == 0) {
    vec3 target = vadd(vadd(rec->p, rec->normal), random_unit_vector(g));
    scattered->origin = rec->p;
    scattered->dir = vnormalize(vsub(target, rec->p));
    *attenuation = m->albedo;
    return 1;
  }

  if (m->kind == 1) {
    vec3 reflected = vreflect(vnormalize(r_in->dir), rec->normal);
    scattered->origin = rec->p;
    scattered->dir = vadd(reflected, vscale(random_in_unit_sphere(g), m->fuzz));
    *attenuation = m->albedo;
    return vdot(scattered->dir, rec->normal) > 0.0;
  }

  *attenuation = v3(1.0, 1.0, 1.0);
  double refraction_ratio = rec->front_face ? (1.0 / m->ir) : m->ir;
  vec3 unit_dir = vnormalize(r_in->dir);
  double cos_theta = fmin(vdot(vneg(unit_dir), rec->normal), 1.0);
  double sin_theta = sqrt(1.0 - cos_theta * cos_theta);
  int cannot_refract = refraction_ratio * sin_theta > 1.0;

  vec3 direction;
  if (cannot_refract || schlick(cos_theta, refraction_ratio) > rng_uniform(g)) {
    direction = vreflect(unit_dir, rec->normal);
  } else {
    refract(unit_dir, rec->normal, refraction_ratio, &direction);
  }
  scattered->origin = rec->p;
  scattered->dir = direction;
  return 1;
}

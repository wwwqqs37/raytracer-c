#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"
#include "rng.h"

material material_lambert(vec3 albedo);
material material_metal(vec3 albedo, double fuzz);
material material_dielectric(double ir);

vec3 random_in_unit_sphere(rng *g);
vec3 random_unit_vector(rng *g);

/* 返回 1 表示产生了散射光线；0 表示光线被吸收。 */
int material_scatter(const material *m, const ray *r_in, const hit_record *rec, vec3 *attenuation,
                     ray *scattered, rng *g);

#endif

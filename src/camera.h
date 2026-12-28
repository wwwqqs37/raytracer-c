#ifndef CAMERA_H
#define CAMERA_H

#include "ray.h"
#include "rng.h"

typedef struct {
  vec3 origin;
  vec3 lower_left;
  vec3 horizontal;
  vec3 vertical;
  vec3 u, v, w;
  double lens_radius;
} camera;

camera camera_new(vec3 lookfrom, vec3 lookat, vec3 vup, double vfov_deg, double aspect, double aperture,
                  double focus_dist);
ray camera_ray(const camera *c, double s, double t, rng *g);

#endif

#ifndef RENDER_H
#define RENDER_H

#include <stdint.h>
#include <stdio.h>

#include "camera.h"
#include "hittable.h"
#include "rng.h"

typedef struct {
  int width;
  int height;
  int samples;
  int max_depth;
} render_options;

typedef struct {
  unsigned long long rays;
} render_stats;

vec3 ray_color(const ray *r, const hittable *world, int depth, rng *g, render_stats *stats);
int render_ppm(FILE *out, const hittable *world, const camera *cam, const render_options *opt,
               uint64_t seed, render_stats *stats);

#endif

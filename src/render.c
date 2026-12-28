#include "render.h"

#include <math.h>

#include "material.h"

static vec3 sky(const ray *r) {
  vec3 unit = vnormalize(r->dir);
  double t = 0.5 * (unit.y + 1.0);
  return vadd(vscale(v3(1.0, 1.0, 1.0), 1.0 - t), vscale(v3(0.5, 0.7, 1.0), t));
}

vec3 ray_color(const ray *r, const hittable *world, int depth, rng *g, render_stats *stats) {
  if (stats) stats->rays += 1;
  if (depth <= 0) return v3(0.0, 0.0, 0.0);

  hit_record rec;
  if (!hittable_hit(world, r, 0.001, 1e30, &rec)) return sky(r);

  vec3 attenuation;
  ray scattered;
  if (!material_scatter(rec.mat, r, &rec, &attenuation, &scattered, g)) return v3(0.0, 0.0, 0.0);
  return vmul(attenuation, ray_color(&scattered, world, depth - 1, g, stats));
}

static double clamp01(double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); }

int render_ppm(FILE *out, const hittable *world, const camera *cam, const render_options *opt,
               uint64_t seed, render_stats *stats) {
  if (!out || !world || !cam || !opt) return 0;
  if (opt->width <= 0 || opt->height <= 0 || opt->samples <= 0) return 0;

  fprintf(out, "P6\n%d %d\n255\n", opt->width, opt->height);

  rng g = rng_new(seed);
  double scale = 1.0 / (double)opt->samples;
  double width_span = (double)(opt->width > 1 ? opt->width - 1 : 1);
  double height_span = (double)(opt->height > 1 ? opt->height - 1 : 1);

  for (int j = opt->height - 1; j >= 0; j--) {
    for (int i = 0; i < opt->width; i++) {
      vec3 pixel = v3(0.0, 0.0, 0.0);
      for (int s = 0; s < opt->samples; s++) {
        double u = ((double)i + rng_uniform(&g)) / width_span;
        double v = ((double)j + rng_uniform(&g)) / height_span;
        ray r = camera_ray(cam, u, v, &g);
        pixel = vadd(pixel, ray_color(&r, world, opt->max_depth, &g, stats));
      }
      /* gamma 2.0 */
      unsigned char rgb[3];
      rgb[0] = (unsigned char)(255.99 * sqrt(clamp01(pixel.x * scale)));
      rgb[1] = (unsigned char)(255.99 * sqrt(clamp01(pixel.y * scale)));
      rgb[2] = (unsigned char)(255.99 * sqrt(clamp01(pixel.z * scale)));
      fwrite(rgb, 1, 3, out);
    }
  }
  return 1;
}

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../src/aabb.h"
#include "../src/camera.h"
#include "../src/hittable.h"
#include "../src/material.h"
#include "../src/render.h"
#include "../src/rng.h"
#include "test_util.h"

int test_failures = 0;
int test_checks = 0;

int main(void) {
  /* ---- 包围盒 ---- */
  aabb box = aabb_sphere(v3(0.0, 0.0, 0.0), 1.0);
  ray front = {v3(0.0, 0.0, -5.0), v3(0.0, 0.0, 1.0)};
  ray above = {v3(0.0, 5.0, -5.0), v3(0.0, 0.0, 1.0)};
  ray inside_parallel = {v3(0.0, 0.0, 0.0), v3(0.0, 1.0, 0.0)};
  ray outside_parallel = {v3(0.0, 0.0, -5.0), v3(0.0, 1.0, 0.0)};
  CHECK(aabb_hit(&box, &front, 0.0, 1e30) == 1);
  CHECK(aabb_hit(&box, &above, 0.0, 1e30) == 0);
  CHECK(aabb_hit(&box, &inside_parallel, 0.0, 1e30) == 1);
  CHECK(aabb_hit(&box, &outside_parallel, 0.0, 1e30) == 0);

  /* ---- 随机数：同种子可复现 ---- */
  rng a = rng_new(123);
  rng b = rng_new(123);
  rng c = rng_new(124);
  int same = 1;
  int differs = 0;
  for (int i = 0; i < 8; i++) {
    double va = rng_uniform(&a);
    double vb = rng_uniform(&b);
    double vc = rng_uniform(&c);
    if (va != vb) same = 0;
    if (va != vc) differs = 1;
    CHECK(va >= 0.0 && va < 1.0);
  }
  CHECK(same == 1);
  CHECK(differs == 1);

  /* ---- 命中记录：正面命中时法线朝外 ---- */
  hittable ball = hittable_sphere(v3(0.0, 0.0, 0.0), 1.0, material_lambert(v3(0.8, 0.8, 0.8)));
  const hittable *one[1] = {&ball};
  hittable world = hittable_list(one, 1);
  hit_record rec;
  CHECK(hittable_hit(&world, &front, 0.001, 1e30, &rec) == 1);
  CHECK(rec.front_face == 1);
  CHECK_NEAR(rec.t, 4.0, 1e-9);
  CHECK_NEAR(rec.normal.z, -1.0, 1e-9);

  ray from_inside = {v3(0.0, 0.0, 0.0), v3(0.0, 0.0, 1.0)};
  CHECK(hittable_hit(&world, &from_inside, 0.001, 1e30, &rec) == 1);
  CHECK(rec.front_face == 0);

  /* ---- 着色：打到球有颜色，打空是天空渐变 ---- */
  rng g = rng_new(42);
  vec3 lit = ray_color(&front, &world, 8, &g, NULL);
  CHECK(lit.x > 0.0 || lit.y > 0.0 || lit.z > 0.0);

  const hittable *none[1] = {&ball};
  hittable empty = hittable_list(none, 0);
  ray up = {v3(0.0, 0.0, 0.0), v3(0.0, 1.0, 0.0)};
  vec3 sky = ray_color(&up, &empty, 8, &g, NULL);
  CHECK_NEAR(sky.x, 0.5, 1e-9);
  CHECK_NEAR(sky.y, 0.7, 1e-9);
  CHECK_NEAR(sky.z, 1.0, 1e-9);

  /* ---- 相机：视口中心的光线指向 lookat ---- */
  camera cam = camera_new(v3(0.0, 0.0, 0.0), v3(0.0, 0.0, -1.0), v3(0.0, 1.0, 0.0), 90.0, 1.0, 0.0, 1.0);
  ray center = camera_ray(&cam, 0.5, 0.5, &g);
  CHECK_NEAR(vnormalize(center.dir).z, -1.0, 1e-9);
  CHECK_NEAR(vnormalize(center.dir).x, 0.0, 1e-9);
  CHECK_NEAR(vnormalize(center.dir).y, 0.0, 1e-9);

  /* ---- 渲染：PPM 头正确、尺寸正确、同种子逐字节可复现 ---- */
  render_options opt;
  opt.width = 4;
  opt.height = 3;
  opt.samples = 4;
  opt.max_depth = 4;

  FILE *first = fopen("test_render_a.ppm", "wb");
  FILE *second = fopen("test_render_b.ppm", "wb");
  CHECK(first != NULL && second != NULL);
  if (first && second) {
    render_stats stats;
    stats.rays = 0;
    CHECK(render_ppm(first, &world, &cam, &opt, 99, &stats) == 1);
    CHECK(render_ppm(second, &world, &cam, &opt, 99, &stats) == 1);
    fclose(first);
    fclose(second);

    FILE *check = fopen("test_render_a.ppm", "rb");
    CHECK(check != NULL);
    if (check) {
      char header[16] = {0};
      size_t read = fread(header, 1, sizeof(header) - 1, check);
      CHECK(read > 0);
      CHECK(strncmp(header, "P6\n4 3\n255\n", 11) == 0);
      fclose(check);
    }

    FILE *fa = fopen("test_render_a.ppm", "rb");
    FILE *fb = fopen("test_render_b.ppm", "rb");
    CHECK(fa != NULL && fb != NULL);
    if (fa && fb) {
      int identical = 1;
      int ca;
      int cb;
      while ((ca = fgetc(fa)) != EOF) {
        cb = fgetc(fb);
        if (ca != cb) {
          identical = 0;
          break;
        }
      }
      if (fgetc(fb) != EOF) identical = 0;
      CHECK(identical == 1);
      fclose(fa);
      fclose(fb);
    }
  }
  remove("test_render_a.ppm");
  remove("test_render_b.ppm");

  /* 非法参数直接返回失败 */
  render_options bad;
  bad.width = 0;
  bad.height = 3;
  bad.samples = 1;
  bad.max_depth = 1;
  CHECK(render_ppm(NULL, &world, &cam, &opt, 1, NULL) == 0);
  CHECK(render_ppm(stdout, &world, &cam, &bad, 1, NULL) == 0);

  TEST_SUMMARY("test_render");
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "bvh.h"
#include "camera.h"
#include "hittable.h"
#include "material.h"
#include "render.h"

#define MAX_SPHERES 600

static hittable spheres[MAX_SPHERES];
static size_t sphere_count = 0;

static void add_sphere(vec3 center, double radius, material mat) {
  if (sphere_count >= MAX_SPHERES) return;
  spheres[sphere_count++] = hittable_sphere(center, radius, mat);
}

/* 经典随机场景：一个大地面球、三个主球，再铺一层随机小球。 */
static void build_scene(uint64_t seed) {
  rng g = rng_new(seed);
  add_sphere(v3(0.0, -1000.0, 0.0), 1000.0, material_lambert(v3(0.5, 0.5, 0.5)));
  add_sphere(v3(0.0, 1.0, 0.0), 1.0, material_dielectric(1.5));
  add_sphere(v3(-4.0, 1.0, 0.0), 1.0, material_lambert(v3(0.4, 0.2, 0.1)));
  add_sphere(v3(4.0, 1.0, 0.0), 1.0, material_metal(v3(0.7, 0.6, 0.5), 0.0));

  for (int a = -11; a < 11; a++) {
    for (int b = -11; b < 11; b++) {
      double choose = rng_uniform(&g);
      vec3 center = v3(a + 0.9 * rng_uniform(&g), 0.2, b + 0.9 * rng_uniform(&g));
      if (vlen(vsub(center, v3(4.0, 0.2, 0.0))) <= 0.9) continue;
      if (choose < 0.8) {
        vec3 albedo = vmul(v3(rng_uniform(&g), rng_uniform(&g), rng_uniform(&g)),
                            v3(rng_uniform(&g), rng_uniform(&g), rng_uniform(&g)));
        add_sphere(center, 0.2, material_lambert(albedo));
      } else if (choose < 0.95) {
        vec3 albedo = v3(0.5 + 0.5 * rng_uniform(&g), 0.5 + 0.5 * rng_uniform(&g), 0.5 + 0.5 * rng_uniform(&g));
        add_sphere(center, 0.2, material_metal(albedo, 0.5 * rng_uniform(&g)));
      } else {
        add_sphere(center, 0.2, material_dielectric(1.5));
      }
    }
  }
}

static void print_usage(void) {
  printf("用法: raytracer [选项]\n");
  printf("  --width N      图像宽度（默认 400）\n");
  printf("  --height N     图像高度（默认 225）\n");
  printf("  --samples N    每像素采样数（默认 50）\n");
  printf("  --depth N      最大反弹深度（默认 50）\n");
  printf("  --seed N       随机种子（默认 42）\n");
  printf("  --no-bvh       用线性列表代替 BVH（用于对比）\n");
  printf("  --out PATH     输出 PPM 路径（默认 out.ppm）\n");
  printf("  --help         显示本说明\n");
}

int main(int argc, char **argv) {
  render_options opt;
  opt.width = 400;
  opt.height = 225;
  opt.samples = 50;
  opt.max_depth = 50;
  int use_bvh = 1;
  const char *out_path = "out.ppm";
  uint64_t seed = 42;

  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "--width") && i + 1 < argc) {
      opt.width = atoi(argv[++i]);
    } else if (!strcmp(argv[i], "--height") && i + 1 < argc) {
      opt.height = atoi(argv[++i]);
    } else if (!strcmp(argv[i], "--samples") && i + 1 < argc) {
      opt.samples = atoi(argv[++i]);
    } else if (!strcmp(argv[i], "--depth") && i + 1 < argc) {
      opt.max_depth = atoi(argv[++i]);
    } else if (!strcmp(argv[i], "--seed") && i + 1 < argc) {
      seed = strtoull(argv[++i], NULL, 10);
    } else if (!strcmp(argv[i], "--out") && i + 1 < argc) {
      out_path = argv[++i];
    } else if (!strcmp(argv[i], "--no-bvh")) {
      use_bvh = 0;
    } else if (!strcmp(argv[i], "--help")) {
      print_usage();
      return 0;
    } else {
      fprintf(stderr, "未知参数: %s\n", argv[i]);
      print_usage();
      return 2;
    }
  }

  build_scene(seed);

  const hittable *items[MAX_SPHERES];
  for (size_t i = 0; i < sphere_count; i++) items[i] = &spheres[i];

  hittable flat = hittable_list(items, sphere_count);
  hittable *tree = use_bvh ? bvh_build(items, sphere_count) : NULL;
  const hittable *world = use_bvh ? tree : &flat;

  camera cam = camera_new(v3(13.0, 2.0, 3.0), v3(0.0, 0.0, 0.0), v3(0.0, 1.0, 0.0), 20.0,
                          (double)opt.width / (double)opt.height, 0.1, 10.0);

  FILE *out = fopen(out_path, "wb");
  if (!out) {
    fprintf(stderr, "无法写入 %s\n", out_path);
    return 1;
  }

  render_stats stats;
  stats.rays = 0;
  clock_t start = clock();
  int ok = render_ppm(out, world, &cam, &opt, seed, &stats);
  clock_t end = clock();
  fclose(out);

  if (!ok) {
    fprintf(stderr, "渲染失败\n");
    return 1;
  }

  double seconds = (double)(end - start) / (double)CLOCKS_PER_SEC;
  printf("球体 %zu 个，%s，%dx%d，%d spp，最大深度 %d\n", sphere_count, use_bvh ? "BVH" : "线性列表",
         opt.width, opt.height, opt.samples, opt.max_depth);
  printf("光线 %llu 条，用时 %.3f 秒", stats.rays, seconds);
  if (seconds > 0.0) printf("（%.2f 万光线/秒）", (double)stats.rays / seconds / 1e4);
  printf("\n输出：%s\n", out_path);
  return 0;
}

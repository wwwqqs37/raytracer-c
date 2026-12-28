#include <math.h>
#include <stdlib.h>

#include "../src/bvh.h"
#include "../src/hittable.h"
#include "../src/material.h"
#include "../src/rng.h"
#include "test_util.h"

int test_failures = 0;
int test_checks = 0;

#define N 64

int main(void) {
  static hittable spheres[N];
  rng g = rng_new(7);

  for (int i = 0; i < N; i++) {
    vec3 center = v3(rng_range(&g, -5.0, 5.0), rng_range(&g, 0.0, 2.0), rng_range(&g, -5.0, 5.0));
    spheres[i] = hittable_sphere(center, rng_range(&g, 0.1, 0.6), material_lambert(v3(0.5, 0.5, 0.5)));
  }

  const hittable *items[N];
  for (int i = 0; i < N; i++) items[i] = &spheres[i];

  hittable flat = hittable_list(items, N);
  hittable *tree = bvh_build(items, N);

  CHECK(tree != NULL);
  CHECK(tree->kind == HIT_BVH);
  CHECK(tree->count == 2);

  /* 根节点包围盒必须等于所有叶子包围盒的并集 */
  aabb expected = aabb_empty();
  for (int i = 0; i < N; i++) expected = aabb_union(expected, spheres[i].box);
  CHECK_NEAR(tree->box.min.x, expected.min.x, 1e-12);
  CHECK_NEAR(tree->box.min.y, expected.min.y, 1e-12);
  CHECK_NEAR(tree->box.max.x, expected.max.x, 1e-12);
  CHECK_NEAR(tree->box.max.z, expected.max.z, 1e-12);

  /* BVH 与线性列表对同一批随机光线必须给出同一个命中 */
  int mismatches = 0;
  int hits = 0;
  for (int k = 0; k < 500; k++) {
    ray r;
    r.origin = v3(rng_range(&g, -8.0, 8.0), rng_range(&g, 0.5, 6.0), rng_range(&g, -8.0, 8.0));
    r.dir = vnormalize(v3(rng_range(&g, -1.0, 1.0), rng_range(&g, -1.0, 0.2), rng_range(&g, -1.0, 1.0)));

    hit_record from_list;
    hit_record from_tree;
    int hit_list = hittable_hit(&flat, &r, 0.001, 1e30, &from_list);
    int hit_tree = hittable_hit(tree, &r, 0.001, 1e30, &from_tree);
    if (hit_list != hit_tree) {
      mismatches++;
      continue;
    }
    if (hit_list) {
      hits++;
      if (fabs(from_list.t - from_tree.t) > 1e-9) mismatches++;
    }
  }
  CHECK(mismatches == 0);
  CHECK(hits > 0); /* 场景里确实有球被击中，否则上面这条比较没有意义 */

  /* 退化输入 */
  CHECK(bvh_build(items, 1) == (hittable *)items[0]);
  CHECK(bvh_build(items, 0) == NULL);

  TEST_SUMMARY("test_bvh");
}

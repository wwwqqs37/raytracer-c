#include "bvh.h"

#include <stdlib.h>

/* qsort 的比较函数拿不到上下文，所以用文件级变量传当前排序轴（单线程渲染，安全）。 */
static int sort_axis = 0;

static double centroid_on(const hittable *h, int axis) {
  vec3 c = vscale(vadd(h->box.min, h->box.max), 0.5);
  return axis == 0 ? c.x : (axis == 1 ? c.y : c.z);
}

static int compare_centroid(const void *a, const void *b) {
  const hittable *left = *(const hittable *const *)a;
  const hittable *right = *(const hittable *const *)b;
  double lc = centroid_on(left, sort_axis);
  double rc = centroid_on(right, sort_axis);
  if (lc < rc) return -1;
  if (lc > rc) return 1;
  return 0;
}

hittable *bvh_build(const hittable **items, size_t count) {
  if (count == 0) return NULL;
  if (count == 1) return (hittable *)items[0];

  aabb bounds = aabb_empty();
  aabb centroid_bounds = aabb_empty();
  for (size_t i = 0; i < count; i++) {
    bounds = aabb_union(bounds, items[i]->box);
    vec3 c = vscale(vadd(items[i]->box.min, items[i]->box.max), 0.5);
    aabb point;
    point.min = c;
    point.max = c;
    centroid_bounds = aabb_union(centroid_bounds, point);
  }

  vec3 extent = vsub(centroid_bounds.max, centroid_bounds.min);
  sort_axis = (extent.x > extent.y && extent.x > extent.z) ? 0 : (extent.y > extent.z ? 1 : 2);

  const hittable **sorted = (const hittable **)malloc(count * sizeof(*sorted));
  if (!sorted) return NULL;
  for (size_t i = 0; i < count; i++) sorted[i] = items[i];
  qsort(sorted, count, sizeof(*sorted), compare_centroid);

  size_t mid = count / 2;
  hittable *left = bvh_build(sorted, mid);
  hittable *right = bvh_build(sorted + mid, count - mid);
  free(sorted);

  hittable *node = (hittable *)malloc(sizeof(*node));
  const hittable **children = (const hittable **)malloc(2 * sizeof(*children));
  if (!node || !children) {
    free(node);
    free(children);
    return NULL;
  }

  children[0] = left;
  children[1] = right;
  node->kind = HIT_BVH;
  node->items = children;
  node->count = 2;
  node->box = bounds;
  node->sph = items[0]->sph; /* 内部节点不用，只为让结构体字段有确定值 */
  return node;
}

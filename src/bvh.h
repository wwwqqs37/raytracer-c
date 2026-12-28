#ifndef BVH_H
#define BVH_H

#include "hittable.h"

/* 用中位数划分建一棵 BVH。count 为 0 返回 NULL，为 1 直接返回该叶子。 */
hittable *bvh_build(const hittable **items, size_t count);

#endif

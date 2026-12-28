#include "camera.h"

#include <math.h>

#include "material.h"

#define PI 3.14159265358979323846

camera camera_new(vec3 lookfrom, vec3 lookat, vec3 vup, double vfov_deg, double aspect, double aperture,
                  double focus_dist) {
  camera cam;
  double theta = vfov_deg * PI / 180.0;
  double viewport_height = 2.0 * tan(theta / 2.0);
  double viewport_width = aspect * viewport_height;

  cam.w = vnormalize(vsub(lookfrom, lookat));
  cam.u = vnormalize(vcross(vup, cam.w));
  cam.v = vcross(cam.w, cam.u);

  cam.origin = lookfrom;
  cam.horizontal = vscale(cam.u, focus_dist * viewport_width);
  cam.vertical = vscale(cam.v, focus_dist * viewport_height);
  cam.lower_left = vsub(vsub(vsub(cam.origin, vscale(cam.horizontal, 0.5)), vscale(cam.vertical, 0.5)),
                        vscale(cam.w, focus_dist));
  cam.lens_radius = aperture / 2.0;
  return cam;
}

/* 薄透镜景深：在透镜上随机取一点作为起点，方向指向成像平面上的 (s, t)。 */
ray camera_ray(const camera *cam, double s, double t, rng *g) {
  vec3 disk = vscale(random_in_unit_sphere(g), cam->lens_radius);
  vec3 offset = vadd(vscale(cam->u, disk.x), vscale(cam->v, disk.y));
  ray r;
  r.origin = vadd(cam->origin, offset);
  r.dir = vsub(vadd(vadd(cam->lower_left, vscale(cam->horizontal, s)), vscale(cam->vertical, t)), r.origin);
  return r;
}

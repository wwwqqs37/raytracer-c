#include <math.h>

#include "../src/vec3.h"
#include "test_util.h"

int test_failures = 0;
int test_checks = 0;

int main(void) {
  vec3 a = v3(1.0, 2.0, 3.0);
  vec3 b = v3(4.0, -5.0, 6.0);

  CHECK_NEAR(vdot(a, b), 1.0 * 4.0 + 2.0 * -5.0 + 3.0 * 6.0, 1e-12);

  vec3 c = vcross(a, b);
  CHECK_NEAR(c.x, 2.0 * 6.0 - 3.0 * -5.0, 1e-12);
  CHECK_NEAR(c.y, 3.0 * 4.0 - 1.0 * 6.0, 1e-12);
  CHECK_NEAR(c.z, 1.0 * -5.0 - 2.0 * 4.0, 1e-12);
  CHECK_NEAR(vdot(c, a), 0.0, 1e-12);
  CHECK_NEAR(vdot(c, b), 0.0, 1e-12);

  CHECK_NEAR(vlen(v3(3.0, 4.0, 0.0)), 5.0, 1e-12);
  CHECK_NEAR(vnormalize(v3(0.0, 3.0, 0.0)).y, 1.0, 1e-12);
  CHECK_NEAR(vlen(vnormalize(v3(1.0, 1.0, 1.0))), 1.0, 1e-12);
  CHECK_NEAR(vlen(vnormalize(v3(0.0, 0.0, 0.0))), 0.0, 1e-12);

  vec3 r = vreflect(v3(1.0, -1.0, 0.0), v3(0.0, 1.0, 0.0));
  CHECK_NEAR(r.x, 1.0, 1e-12);
  CHECK_NEAR(r.y, 1.0, 1e-12);

  vec3 s = vadd(vscale(a, 2.0), vneg(b));
  CHECK_NEAR(s.x, 2.0 - 4.0, 1e-12);
  CHECK_NEAR(s.y, 4.0 + 5.0, 1e-12);
  CHECK_NEAR(s.z, 6.0 - 6.0, 1e-12);

  TEST_SUMMARY("test_vec");
}

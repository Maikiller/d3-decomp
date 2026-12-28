#include <math.h>
struct V { float x, y; float n(); };
float V::n() {
  float l = sqrtf(x*x + y*y);
  if (!(l > 0.0001f)) return 0.0f;
  { float s = 1.0f / l; x *= s; y *= s; }
  return l;

}

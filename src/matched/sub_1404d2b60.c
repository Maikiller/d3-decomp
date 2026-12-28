#include <math.h>
#include <xmmintrin.h>
float f(float a, float b, float c, float d, float e){
  float q = b / a;
  if (e < 0.0001f) return (q - c) / d;
  float disc = d*d - (c - q) * (e * 4.0f);
  if (disc > 0.0f) {
    float s = sqrtf(disc);
    float inv = 0.5f / e;
    float r1 = (-s - d) * inv;
    float r2 = (s - d) * inv;
    return r1 > r2 ? r1 : r2;
  }
  return 0.0f;
}

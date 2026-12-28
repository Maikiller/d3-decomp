#include <xmmintrin.h>
struct S { char p0[12]; int type; __m128 v; float f; char p1[0x28]; int x; int y; };
void g(char*, S*);
void f(char* self, float* src, int a, int b){
  S s;
  s.v = _mm_loadu_ps(src);
  s.type = 5;
  s.f = src[4];
  s.x = a;
  s.y = b;
  g(self+0x2e78, &s);
}

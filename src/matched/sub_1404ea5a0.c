#include <xmmintrin.h>
struct E { float v[4]; __int64 a; int b; E(){ _mm_storeu_ps(v,_mm_setzero_ps()); a=0; b=0; } };
void fill(void*, E*);
void g(E*, int, void*, int, int, int);
void f(void* u, void* p, int a, int b, int c){
  E e[12];
  fill(u, e);
  g(e, 12, p, a, b, c);
}

#include <math.h>
#include <xmmintrin.h>
struct Desc { int a; int type; char p[0xa8]; float c[3]; float e[3]; float q[4]; char tail[0x58]; };
void get(void*, void*, void*, Desc*);
void f(void* a, void* b, void* c, float* out){
  Desc d;
  get(a,b,c,&d);
  switch (d.type) {
  case 1: {
    out[0] = d.c[0]; out[1] = d.c[1]; out[2] = d.c[2];
    float x = d.e[0], y = d.e[1], z = d.e[2];
    out[3] = sqrtf(y*y + x*x + z*z);
    break; }
  case 2: _mm_storeu_ps(out, _mm_loadu_ps(d.q)); break;
  }
}

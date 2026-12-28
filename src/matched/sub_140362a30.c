typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <xmmintrin.h>
struct G { u8 pad[0x10]; float x0, y0, x1, y1; u8 p2[0x10]; int ny; int nx; };
struct I2 { int x, y; };
__forceinline int ftoi(float v) { float t[4] = { v }; return _mm_cvttss_si32(_mm_load_ps(t)); }
void sub_140362a30(const G *g, const float *p, I2 *o) {
    o->y = ftoi((p[0] - g->x0) / (g->x1 - g->x0) * (float)g->nx);
    o->x = ftoi((p[1] - g->y0) / (g->y1 - g->y0) * (float)g->ny);
}

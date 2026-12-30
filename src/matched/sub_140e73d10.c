#include <xmmintrin.h>
extern "C" void sub_140163110(void *, const char *, ...);
extern "C" char g_141207d40[], g_141207880[], g_1412078a0[], g_1412078c0[], g_1412078e8[], g_141207928[], g_141207d60[], g_141207988[];
extern "C" void sub_140e73d10(char *self, char *def, int a, int b, void *out) {
    sub_140163110(out, g_141207d40);
    sub_140163110(out, g_141207880, a);
    sub_140163110(out, g_1412078a0, b);
    sub_140163110(out, g_1412078c0, *(unsigned char *)(def + 0xc2));
    __m128 p = *(__m128 *)(self + 0x10);
    sub_140163110(out, g_1412078e8, p.m128_f32[0], p.m128_f32[1], p.m128_f32[2]);
    __m128 q = *(__m128 *)(self + 0x20);
    sub_140163110(out, g_141207928, q.m128_f32[0], q.m128_f32[1], q.m128_f32[2]);
    sub_140163110(out, g_141207d60, *(float *)(self + 0x170));
    sub_140163110(out, g_141207988);
}

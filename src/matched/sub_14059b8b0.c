#include <string.h>
#include <xmmintrin.h>
typedef struct { int type; float k, a, b; } F;
extern float sub_14059b870(int);
static __forceinline int cvt(float x)
{
    union { float f[4]; } u;
    memset(&u.f[1], 0, 12);
    u.f[0] = x;
    return _mm_cvttss_si32(_mm_load_ss(&u.f[0]));
}
float sub_14059b8b0(float x, F *f)
{
    int t = f->type;
    if (t) {
        if (x > f->b) return 0.0f;
        if (x > f->a) {
            switch (t) {
            case 1:
                return 1.0f / ((x - f->a) * f->k / f->a + 1.0f);
            case 2:
                return 1.0f - (x - f->a) / (f->b - f->a);
            case 3:
                return sub_14059b870(cvt((x - f->a) * -50.0f / (f->b - f->a) * 100.0f));
            }
        }
    }
    return 1.0f;
}

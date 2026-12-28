#include <xmmintrin.h>
typedef struct { __m128 v; } Q;
extern const float flt_140fe94b8, flt_140fe94b4, flt_140fce4fc;
extern void *sub_1401eb900(void *a);
extern void sub_14022b190(void *a, Q *q, void *p, unsigned char al, unsigned int *col, float f);

void sub_14022ad20(char *a, unsigned char alpha, float *z)
{
    unsigned char m;
    if (!*(int *)(a + 0xd34))
        return;
    m = (unsigned char)((*(unsigned int *)(a + 0x4a8) >> 24) * alpha * 0x10203 >> 24);
    if (m) {
        float x = *z;
        float f = flt_140fe94b4 - x * flt_140fe94b8;
        Q q;
        void *p;
        *z = x + flt_140fce4fc;
        q = *(Q *)(a + 0x498);
        p = sub_1401eb900(a);
        if (*(int *)(a + 0xd34) == 1) {
            unsigned int col = *(unsigned int *)(a + 0x4a8);
            sub_14022b190(a, &q, p, m, &col, f);
        }
    }
}

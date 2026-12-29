#include <xmmintrin.h>
extern void sub_14017dba0(char *, char *);
extern void sub_1402df930(char *, char *);
char *sub_140301250(char *p, char *q) {
    *(__int64 *)p = *(__int64 *)q;
    sub_14017dba0(p + 0x8, q + 0x8);
    sub_14017dba0(p + 0x20, q + 0x20);
    sub_1402df930(p + 0x38, q + 0x38);
    _mm_storeu_ps((float *)(p + 0x308), _mm_loadu_ps((float *)(q + 0x308)));
    *(__int64 *)(p + 0x318) = *(__int64 *)(q + 0x318);
    return p;
}

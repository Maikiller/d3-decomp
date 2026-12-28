#include <xmmintrin.h>
void sub_140187150(void *a, char *b, float *r) { _mm_store_ss(r, _mm_load_ss((float *)(b + 0x18))); }

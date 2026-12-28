// flags: /O2 /GS- /TP
#include <xmmintrin.h>
extern "C" {
void c1(void*); void sub_140f443e0(float* p){ if(*(void**)(p+2)) c1(*(void**)(p+2)); _mm_storeu_ps(p,_mm_setzero_ps()); _mm_storeu_ps(p+4,_mm_setzero_ps()); }
}

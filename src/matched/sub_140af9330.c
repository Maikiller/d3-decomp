#include <intrin.h>
extern "C" void sub_140af8770(void *, unsigned);
extern "C" void sub_140af8530(void *, int);
void sub_140af9330(unsigned field, float value, void *p) {
    sub_140af8770(p, (field << 3) | 5);
    sub_140af8530(p, _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(value))));
}

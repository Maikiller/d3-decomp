typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#include <emmintrin.h>
void sub_140d6dad0(char *s) {
    *(int*)(s+0x18) = 0;
    *(int*)(s+0x50) = 0;
    _mm_storeu_ps((float*)(s+0x60), _mm_loadu_ps((float*)(s+0x18)));
    _mm_storeu_ps((float*)(s+0x70), _mm_loadu_ps((float*)(s+0x28)));
    _mm_storeu_ps((float*)(s+0x80), _mm_loadu_ps((float*)(s+0x38)));
    _mm_storeu_ps((float*)(s+0x90), _mm_loadu_ps((float*)(s+0x48)));
    _mm_store_sd((double*)(s+0xa0), _mm_load_sd((double*)(s+0x58)));
}

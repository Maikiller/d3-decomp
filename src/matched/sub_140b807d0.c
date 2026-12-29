#include <xmmintrin.h>
extern "C" char g_1414124c8;
struct sub_140b7b7e0 { char d[0x18]; sub_140b7b7e0(void *); ~sub_140b7b7e0(); };
struct sub_140b807d0 : sub_140b7b7e0 { float v[4]; int count; bool active; sub_140b807d0(); };
sub_140b807d0::sub_140b807d0() : sub_140b7b7e0(&g_1414124c8) { _mm_storeu_ps(v, _mm_setzero_ps()); count = 0; active = false; }

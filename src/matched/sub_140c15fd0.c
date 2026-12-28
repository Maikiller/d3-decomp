typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#include <emmintrin.h>
#pragma code_seg(".aux")
struct V { float a[4]; };
struct O { V v; __forceinline O(const V &s) : v(s) {} ~O(); };
#pragma code_seg()
O sub_140c15fd0(const V *s)
{
    return O(*s);
}

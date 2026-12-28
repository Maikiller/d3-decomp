#include <xmmintrin.h>
#pragma code_seg(".aux")
struct V { float f[4]; };
struct O { V v; bool has; __forceinline O(const V &s) : v(s), has(true) {} ~O(); };
#pragma code_seg()
O sub_140b77d30(const V *s)
{
    return O(*s);
}

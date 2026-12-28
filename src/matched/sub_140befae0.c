typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct V { u64 a; };
struct O { V v; bool has; __forceinline O(const V &s) : v(s), has(true) {} ~O(); };
#pragma code_seg()
O sub_140befae0(const V *s)
{
    return O(*s);
}

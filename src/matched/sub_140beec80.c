typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct V { u64 a; };
struct O { V v; __forceinline O(const V &s) : v(s) {} ~O(); };
#pragma code_seg()
O sub_140beec80(const V *s)
{
    return O(*s);
}

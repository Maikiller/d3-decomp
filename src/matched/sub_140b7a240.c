typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct V { float f[4]; };
struct O { V v; __forceinline O(const V &s) : v(s) {} ~O(); };
#pragma code_seg()
O sub_140b7a240(const V *s) { return O(*s); }

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".hlp")
static __forceinline u32 sf(u32 r, u32 f, int c) { return c ? (r | f) : r; }
#pragma code_seg()
u32 sub_14080a1e0(int a, int b, int c) { return sf(sf(a != 0, 2, b), 4, c); }

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct V : D { void * volatile p; int n; int buf; __forceinline V() { n = 0; p = &buf; p = 0; } };
struct W : D { V v; __forceinline W() {} };
#pragma code_seg()
void sub_1402d9d50(void *w) { new (w) W; }

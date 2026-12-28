typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct L { L *p, *n; __forceinline ~L() { n->p = p; p->n = n; n = this; p = this; } };
struct S { char pad[0x18]; L l; ~S(); };
#pragma code_seg()
S::~S() {}

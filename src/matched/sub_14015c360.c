typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct S { char p[0x28]; u32 n; u64 m[2]; __forceinline void set(u32 v) { n = v; u64 *d = m; *d++ = (v == 64 ? 0 : 1ULL << v) - 1; *d = 1ULL << (v - 1); } };
#pragma code_seg()
void sub_14015c360(S *o, u32 v) { o->set(v); }

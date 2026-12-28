typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct K { u64 *n; u64 x; u64 h; };
__forceinline bool emp(const K &k) { return !k.n || !*k.n; }
__forceinline bool eq(const K &a, const K &b) { if (!emp(a)) return a.h == b.h; return emp(b); }
#pragma code_seg()
K *sub_1402d9810(K *f, K *l, const K &v) { for (; f != l; ++f) if (eq(*f, v)) break; return f; }

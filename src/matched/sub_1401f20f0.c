typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct R { int bit; char p[0x10]; int start; int cnt; }; struct V { R **d; u64 n; __forceinline u64 size() const { return n; } __forceinline R *&operator[](u32 i) { return d[i]; } }; struct S { char p[0x28]; V v; };
__forceinline int has(const R *r, int x) { return (r->cnt ? x > r->start : x >= r->start) && x < r->cnt + r->start; }
#pragma code_seg()
int sub_1401f20f0(S &s, int x, u32 mask) { if (x >= 0) for (u32 i = 0; i < s.v.size(); i++) { R *r = s.v[i]; if (has(r, x) && ((mask >> r->bit) & 1)) return 1; } return 0; }

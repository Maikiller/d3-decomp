typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct S { u8 pad[0xb0]; u32 a[16]; };
static __forceinline u32 mn(u32 a, u32 b) { return a < b ? a : b; }
static __forceinline u32 g(const S *s, u32 n, u32 i) { if (n < 16) { if (n < 8) return 0; return s->a[i] - 1; } return 0; }
u32 sub_14038ffd0(const S *s, u32 n, u32 u, u32 i) { u32 v = g(s, n, i); return mn(v, s->a[i] - 1); }

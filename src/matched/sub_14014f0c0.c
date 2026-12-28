typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct E { char b[58]; };
struct V { E *b; E *e; u64 size() const { return e - b; } };
struct S { u8 pad[0x298]; V v; };
u32 sub_14014f0c0(const S *s) { int n = (int)s->v.size(); if ((u32)(n - 0x8000) <= 0x7fff) return 0x10000; u32 c = (u32)(n * 4) / 3; u32 r = 4; if (r < c) do r *= 2; while (r < c); return r; }

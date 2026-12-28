// sub_140bfa330 (16 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct E { u32 a[3]; }; struct S { u64 x; E *e; u32 i; };
E *f(S *s){ return &s->e[s->i]; }

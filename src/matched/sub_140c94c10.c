// sub_140c94c10 (45 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct S { char p[0xc8]; u32 a; u32 b; char p2[0x50]; u16 c; };
int f(S *s, u32 *x, u32 *y, u32 *z){ if(x) *x=s->a; if(y) *y=s->c; if(z) *z=s->b; return 0; }

// sub_140c49dd0 (13 bytes) EXACT flags: /O2 /GS-
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct R { const void *a; u32 b; u64 c; };
void f(const void *s, struct R *r){ r->a=s; r->b=0; r->c=0; }

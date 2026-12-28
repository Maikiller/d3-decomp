// sub_140c94c40 (63 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct I { u64 a; u64 size; char p[0x94]; u16 w; u16 h; };
int f(I **o, u64 *s, u32 *w, u32 *h){ if(!o) return 0x1f; I *i=*o; if(s) *s = i->size >> 20; if(w) *w = i->w; if(h) *h = i->h; return 0; }

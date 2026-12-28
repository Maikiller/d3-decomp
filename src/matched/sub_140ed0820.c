typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
__inline u64 mix(u64 k){ k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
#define COMB(s,h) (s) ^= (h) + 0x9e3779b9 + ((s)<<6) + ((s)>>2)
typedef struct{u8 p0[0x18]; u32 k; u8 p1[0x1c]; u32 a,b,c;} S;
u64 sub_140ed0820(void *t, S *s)
{
    u64 h1=mix(s->k)+0x13c6ef372ULL;
    u64 h2=mix(s->a)+0x9e3779b9;
    COMB(h2,mix(s->b));
    COMB(h2,mix(s->c));
    COMB(h1,h2);
    return h1;
}

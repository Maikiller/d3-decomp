typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x10]; u8 *buf; u8 p18[16]; u32 n; u8 p2c[0x16e4]; u16 bi; u8 p1712[2]; int bv;} S;
void sub_140c29f40(S *s){
 if(s->bv==16){ s->buf[s->n++]=(u8)s->bi; s->buf[s->n++]=(u8)(s->bi>>8); s->bi=0; s->bv=0; }
 else if(s->bv>=8){ s->buf[s->n++]=(u8)s->bi; s->bi>>=8; s->bv-=8; } }
u32 sub_2(u32 code,int len){ u32 res=0; do{ res|=code&1; code>>=1; res<<=1; }while(--len>0); return res>>1; }

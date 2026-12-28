typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0x2ca]; u8 f;} A;
typedef struct{u8 p0[0x20]; A *a; u8 p1[0x150-0x28]; int code; u8 p2[0xa2e-0x154]; u8 fa; u8 p3[0x1100-0xa2f]; void *q; u8 p4[0x1298-0x1108]; void *r; u8 p5[0x12ba-0x12a0]; u8 g; u8 p6[6]; u8 h;} S;
char sub_140c507e0(S *s){ int c=s->code;
 if(!s->fa || c<400) return 0;
 if(s->q && !s->g && c==416) return 0;
 if(c!=401){ if(c!=407) return 1; if(s->a->f) return s->h; return 1; }
 if(s->r) return s->h; return 1; }

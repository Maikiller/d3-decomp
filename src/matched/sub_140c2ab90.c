typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u16 fc,dl;} ct;
typedef struct{u8 p0[0xbc]; ct lt[573]; ct dt[61]; ct bl[39]; u8 p1[0x16f4-0xbc-673*4]; int matches; u8 p2[8]; u64 opt; u32 last;} S;
void sub_140c2ab90(S *s){ int n;
 for(n=0;n<286;n++) s->lt[n].fc=0;
 for(n=0;n<30;n++) s->dt[n].fc=0;
 for(n=0;n<19;n++) s->bl[n].fc=0;
 s->lt[256].fc=1; s->opt=0; s->last=0; s->matches=0; }

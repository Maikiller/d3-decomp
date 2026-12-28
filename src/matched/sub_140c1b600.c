typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u32 cp:24; u32 x:4; u32 len:2; u32 y:2;} B;
char sub_140c1b600(u8 c,B *s){ if((c&0xc0)!=0x80){ s->len=0; return 0; } s->cp=(s->cp<<6)|(c&0x3f); return 1; }

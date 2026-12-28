typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x10]; u8 *buf; u8 p18[16]; u32 n;} S;
void sub_140c27ce0(S *s,u32 v){ s->buf[s->n++]=(u8)(v>>8); s->buf[s->n++]=(u8)v; }

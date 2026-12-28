/* 0x1409f9d30 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 pad; u16 *b; u16 *c; u16 *e; u64 p[1]; u64 q; u64 r; u16 *buf; u64 len; } S;
int sub_1409f9d30(S *s){ u64 n=((char*)*(u16**)((char*)s+0x28)-(char*)*(u16**)((char*)s+0x20))>>1; u16 *c; if(n>s->len){ s->buf[n]=0; s->len=n; } s->e=s->b+s->len; c=s->c; if(c<s->e) return *c; return 0xffff; }

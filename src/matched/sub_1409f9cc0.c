typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p0[8]; u16 *eb; u16 *gp; u16 *ge; u16 *pb; u16 *pp; u16 *pe; u16 *buf; u64 len; } S;
int sub_1409f9cc0(S *s){ { u64 n = s->pp - s->pb; if (n > s->len) { s->buf[n] = 0; s->len = n; } } return 0; }

typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p0[8]; u16 *eb; u16 *gp; u16 *ge; u16 *pb; u16 *pp; u16 *pe; u16 *buf; u64 len; } S;
typedef struct { u64 off, st; } P;
P *sub_1409f9c40(S *s, P *r, P *p, int m){ { u64 n = s->pp - s->pb; if (n > s->len) { s->buf[n] = 0; s->len = n; } }
 if (m & 8) { u16 *q = s->eb + p->off; if (q > s->ge) goto fail; s->gp = q; }
 if (m & 0x10) { u16 *q = s->pb + p->off; if (q > s->pe) goto fail; s->pp = q; }
 *r = *p; return r;
fail: r->off = -1; return r; }

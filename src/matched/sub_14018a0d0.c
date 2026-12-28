typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct S S;
typedef struct { void *f0; int (*refill)(S *); } VT;
struct S { VT *vt; u8 *data; u64 limit; u64 pos; };
void sub_14018a0d0(S *s, u32 v, u64 n)
{
    while (n) {
        u64 off, k;
        u8 *p;
        u8 m, b; u64 pos;
        if (s->pos >= s->limit)
            s->vt->refill(s);
        pos = s->pos;
        off = pos & 7;
        k = 8 - off >= n ? n : 8 - off;
        p = &s->data[pos >> 3];
        m = (u8)((1 << k) - 1);
        n -= k;
        b = (u8)(v >> n) & m;
        *p = (u8)(b << off) | (*p & (u8)~(m << off));
        s->pos += k;
    }
}

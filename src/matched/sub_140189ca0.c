typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct S S;
typedef struct { void *f0; int (*refill)(S *); } VT;
struct S { VT *vt; u8 *data; u64 limit; u64 pos; };
int sub_140189ca0(S *s, u32 *out, u64 n)
{
    *out = 0;
    while (n) {
        u64 off, k;
        int r;
        if (s->pos >= s->limit) {
            r = s->vt->refill(s);
            if (r)
                return r;
        }
        off = s->pos & 7;
        k = 8 - off < n ? 8 - off : n;
        n -= k;
        *out |= (((s->data[s->pos >> 3] >> off) & ((1 << k) - 1))) << n;
        s->pos += k;
    }
    return 0;
}

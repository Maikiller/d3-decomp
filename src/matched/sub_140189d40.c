typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct S S;
typedef struct { void *f0; int (*refill)(S *); } VT;
struct S { VT *vt; u8 *data; u64 limit; u64 pos; };
int sub_140189d40(S *s, u32 *out, u64 n)
{
    *out = 0;
    while (n) {
        int r;
        if (s->pos >= s->limit) {
            r = s->vt->refill(s);
            if (r)
                return r;
        }
        *out = (*out << 8) | s->data[s->pos >> 3];
        s->pos += 8;
        n -= 8;
    }
    return 0;
}

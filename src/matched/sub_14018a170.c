typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct S S;
typedef struct { void *f0; int (*refill)(S *); } VT;
struct S { VT *vt; u8 *data; u64 limit; u64 pos; };
void sub_14018a170(S *s, u32 v, u64 n)
{
    while (n) {
        if (s->pos >= s->limit)
            s->vt->refill(s);
        n -= 8;
        s->data[s->pos >> 3] = (u8)(v >> n);
        s->pos += 8;
    }
}

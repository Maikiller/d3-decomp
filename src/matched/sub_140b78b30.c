typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *n, *p; } N;
void sub_140b78b30(N *h)
{
    N *e = h->n, *nx;
    if (e != h) {
        do { nx = e->n; e->n = e; e->p = e; e = nx; } while (nx != h);
    }
    h->n = h; h->p = h;
}

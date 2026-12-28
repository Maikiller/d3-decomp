typedef unsigned __int64 u64;
typedef struct N { struct N *next; u64 key; } N;
typedef struct { u64 cap; N **b; u64 count; float load; } H;
extern void sub_1401c55c0(H *, u64);
extern void *sub_140175bf0(int, const char *, int);
extern const char gfile[];
void sub_140eb31d0(char *self, u64 key)
{
    H *h = (H *)(self + 0x18);
    u64 k = key;
    N **pp, *n;
    k = (k ^ (k >> 33)) * 0xff51afd7ed558ccdULL;
    k = (k ^ (k >> 33)) * 0xc4ceb9fe1a85ec53ULL;
    k = k ^ (k >> 33);
    if (!h->b) sub_1401c55c0(h, h->cap);
    pp = &h->b[(h->cap - 1) & k];
    for (n = *pp; n && key != n->key; n = n->next)
        pp = (N **)n;
    if (!*pp) {
        N *e = (N *)sub_140175bf0(0x10, gfile, 0x34);
        e->next = 0;
        e->key = key;
        *pp = e;
        ++h->count;
        if ((float)h->count / (float)h->cap > h->load)
            sub_1401c55c0(h, h->cap * 2);
    }
}

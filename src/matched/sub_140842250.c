struct Pool {
    void **items;
    int used, count, capacity;
};
struct sub_140842b30 { char data[0x38]; sub_140842b30(); };
using Item = sub_140842b30;
extern "C" void sub_140ad2770(Pool *, int);
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" void *sub_140842250(Pool *p) {
    if (p->used < p->count)
        return p->items[p->used++];
    if (p->count == p->capacity)
        sub_140ad2770(p, p->capacity + 1);
    Item *item = new Item;
    ++p->count;
    p->items[p->used++] = item;
    return item;
}

struct Pool {
    void **items;
    int used, count, capacity;
};
struct sub_14095b480 { char data[0x28]; sub_14095b480(); };
using Item = sub_14095b480;
extern "C" void sub_140ad2770(Pool *, int);
extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
extern "C" void *sub_1406d9c90(Pool *p) {
    if (p->used < p->count)
        return p->items[p->used++];
    if (p->count == p->capacity)
        sub_140ad2770(p, p->capacity + 1);
    Item *item = new Item;
    ++p->count;
    p->items[p->used++] = item;
    return item;
}

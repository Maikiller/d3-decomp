extern "C" void sub_140175be0(void *);
extern "C" void sub_1407f86b0(void *);
struct V {
    char d[0x10];
    ~V() { sub_1407f86b0(this); }
};
struct KV {
    unsigned __int64 k;
    V v;
    ~KV() {}
};
struct Node {
    Node *next;
    KV kv;
    ~Node() {}
};
struct Map {
    unsigned __int64 n;
    Node **b;
    __int64 count;
};
__forceinline unsigned __int64 mix(unsigned __int64 k)
{
    k ^= k >> 0x21;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 0x21;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 0x21;
    return k;
}
__forceinline Node **find(Map *m, const unsigned __int64 &key)
{
    Node **pp = &m->b[mix(key) & (m->n - 1)];
    for (Node *c = *pp; c && key != c->kv.k; c = c->next)
        pp = &c->next;
    return pp;
}
int sub_1406a8870(Map *m, const unsigned __int64 *key)
{
    if (m->b) {
        Node **pp = find(m, *key);
        Node *x = *pp;
        if (x) {
            Node *nx = x->next;
            x->~Node();
            sub_140175be0(x);
            *pp = nx;
            --m->count;
            return 1;
        }
    }
    return 0;
}

typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
struct sub_140264e30 { char d[8]; ~sub_140264e30() noexcept(false); };
struct Fn {
    void (**table)(void *, void *, int);
    char buf[0x10];
    ~Fn() noexcept(false) { (*table)(buf, 0, 0); }
};
struct Value {
    void *head;
    Fn fn;
    sub_140264e30 m;
};
struct Pair { u64 key; Value value; };
struct Node { Node *next; Pair pair; };
struct Map { void *a; u64 buckets; Node **table; u64 size; };
static __forceinline void destroy(Node *n) { n->~Node(); sub_140175be0(n); }
static __forceinline u64 mix(u64 k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return k;
}
extern "C" void sub_1409071c0(Map *map, u64 key) {
    if (map->table) {
        Node **slot = &map->table[mix(key) & (map->buckets - 1)];
        for (Node *p = *slot; p && key != p->pair.key; p = *slot)
            slot = &p->next;
        Node *n = *slot;
        if (n) {
            Node *next = n->next;
            destroy(n);
            *slot = next;
            --map->size;
        }
    }
}

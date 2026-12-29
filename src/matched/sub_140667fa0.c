typedef unsigned __int64 U;
struct sub_1407f7e80 { char data[0x60]; sub_1407f7e80(); ~sub_1407f7e80(); };
struct Pair {
    U key;
    sub_1407f7e80 value;
    __forceinline Pair(const U &k) : key(k) {}
};
struct Node {
    Node *next;
    Pair item;
    __forceinline Node(Node *head, const U &k) : next(head), item(k) {}
};
struct Table { U count; Node **buckets; U size; float limit; };
extern "C" void sub_1401c55c0(Table *, U);
extern "C" void *sub_140175bf0(U, const char *, int);
extern "C" const char g_140fcd0f0[];
inline void *operator new(size_t, void *ptr) { return ptr; }
inline void operator delete(void *, void *) {}

static __forceinline U mix(U h) {
    h ^= h >> 0x21;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 0x21;
    h *= 0xc4ceb9fe1a85ec53ULL;
    return h ^ (h >> 0x21);
}
sub_1407f7e80 *sub_140667fa0(Table *p, const U *key) {
    if (!p->buckets) sub_1401c55c0(p, p->count);
    const U target = *key;
    const U index = mix(target) & (p->count - 1);
    Node **bucket = &p->buckets[index];
    Node **link = bucket;
    for (Node *cur = *bucket; cur && target != cur->item.key; cur = cur->next)
        link = &cur->next;
    Node *found = *link;
    if (!found) {
    void *mem = sub_140175bf0(0x40, g_140fcd0f0, 0x34);
    Node *node = ::new (mem) Node(*bucket, *key);
    *bucket = node;
    if ((float)++p->size / (float)p->count > p->limit)
        sub_1401c55c0(p, p->count * 2);
        return &node->item.value;
    }
    return &found->item.value;
}

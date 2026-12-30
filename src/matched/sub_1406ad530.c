typedef unsigned __int64 u64;
extern "C" { extern char g_140fcd0f0[]; void *sub_140175bf0(u64, const char *, int); void sub_140175be0(void *); }
struct Value { u64 a, b, c; __forceinline Value() : a(0), b(0), c(0) {} ~Value() { if (a) sub_140175be0((void *)a); } };
struct Pair { int key; Value value; __forceinline Pair(const int &k) : key(k) {} ~Pair() {} };
struct Node { Node *next; Pair pair; __forceinline Node(Node *x, const int &k) : next(x), pair(k) {} ~Node() {} };
inline void *operator new(u64, void *p) { return p; }
inline void operator delete(void *p, void *) { sub_140175be0(p); }
static __forceinline u64 mix(u64 h) {
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ULL;
    h ^= h >> 33;
    return h;
}
struct Map { u64 size; Node **buckets; u64 count; void sub_1402d3770(u64); void sub_1406b61a0(); };
extern "C" Value *sub_1406ad530(Map *m, const int &key) {
    if (!m->buckets) m->sub_1402d3770(m->size);
    int k = key;
    Node **head = &m->buckets[mix(k) & (m->size - 1)];
    Node **pp = head;
    Node *c;
    while ((c = *pp) != 0 && k != c->pair.key)
        pp = &c->next;
    if (!*pp) {
        void *mem = sub_140175bf0(0x28, g_140fcd0f0, 0x34);
        __assume(mem != 0);
        Node *n = ::new (mem) Node(*head, key);
        *head = n;
        m->count++;
        m->sub_1406b61a0();
        return &n->pair.value;
    }
    return &(*pp)->pair.value;
}

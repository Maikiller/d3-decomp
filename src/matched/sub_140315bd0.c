extern "C" char g_140fcd0f0[];
extern "C" void *sub_140175bf0(unsigned __int64, const char *, int);
extern "C" void sub_140843000(void *);
extern "C" void sub_1401c55c0(void *, unsigned __int64);
typedef unsigned __int64 u64;
inline void *operator new(u64, void *p) { return p; }
inline void operator delete(void *, void *) {}
struct V { char d[0x50]; V() { sub_140843000(this); } };
struct KeyT { u64 k; KeyT(u64 x) : k(x) {} ~KeyT(); };
struct Pair { KeyT key; V v; Pair(const u64 &k) : key(k) {} };
__forceinline void *operator new(u64 n, const char *f, int l) { void *p = sub_140175bf0(n, f, l); __assume(p != 0); return p; }
void operator delete(void *, const char *, int);
struct Node {
    Node *next; char kv[0x58];
    Node(Node *n, const u64 &k) : next(n) { new (kv) Pair(k); }

};
__forceinline u64 Mix(u64 k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdui64;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ui64;
    k ^= k >> 33;
    return k;
}
struct Map { u64 buckets; Node **data; u64 count; float load; };
extern "C" V *sub_140315bd0(Map *m, const u64 &key)
{
    if (!m->data)
        sub_1401c55c0(m, m->buckets);
    u64 h = Mix(key);
    h &= m->buckets - 1;
    Node **slot = &m->data[h];
    Node **prev = slot;
    Node *p = *slot;
    while (p && key != ((Pair *)p->kv)->key.k) {
        prev = &p->next;
        p = p->next;
    }
    p = *prev;
    if (!p) {
        p = new (g_140fcd0f0, 0x34) Node(*slot, key);
        *slot = p;
        ++m->count;
        if ((float)m->count / (float)m->buckets > m->load)
            sub_1401c55c0(m, m->buckets * 2);
        return &((Pair *)p->kv)->v;
    }
    return &((Pair *)p->kv)->v;
}

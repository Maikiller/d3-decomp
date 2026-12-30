struct Alloc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void *alloc(unsigned __int64, unsigned __int64);
};
struct Entry { char d[0x38]; };
struct Table {
    unsigned *buckets; Entry *entries; unsigned *next; Alloc *a; unsigned nbuckets; unsigned count; unsigned cap;
    void sub_140b8b090(unsigned n, unsigned c);
};
void Table::sub_140b8b090(unsigned n, unsigned c) {
    if (n) {
        buckets = (unsigned *)a->alloc(n * 4ull, 0x10);
        for (unsigned i = 0; i < n; ++i)
            buckets[i] = 0xffffffff;
    }
    if (c) {
        entries = (Entry *)a->alloc(c * (unsigned __int64)sizeof(Entry), 0x10);
        next = (unsigned *)a->alloc(c * 4ull, 0x10);
    }
    nbuckets = n;
    cap = c;
    count = 0;
}

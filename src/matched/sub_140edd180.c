/* 0x140edd180 */
struct Sub { int ByteSize() const; };
struct Str { char *p; unsigned n; };
struct Rep { Sub **e; int n; int cap; int alloc; Sub *Get(int i) const; };
struct Unk { void *a; void *b; };
struct Meta { Unk *p; };
extern int VarintSize32Fallback(unsigned v);
extern int UnknownSize(Meta *m);
extern int StrSize(const Str *s);
__forceinline int VarintSize32(unsigned v) { return v < 0x80 ? 1 : VarintSize32Fallback(v); }
__forceinline int Int32Size(int v) { return v < 0 ? 10 : VarintSize32(v); }
__forceinline int MsgSize(const Sub &m) { int s = m.ByteSize(); return VarintSize32(s) + s; }
__forceinline int StringSize(const Str &s) { return VarintSize32(s.n) + s.n; }
struct M {
    void *vt; Meta meta; unsigned has; int cached;
    Sub *m18; const Sub &g18() const { return m18 ? *m18 : *def->m18; }
    Sub *m20; const Sub &g20() const { return m20 ? *m20 : *def->m20; }
    Str *s28; unsigned *e30; int n38; int c3c; Rep r40;
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0xffu) {
        if (h0()) total += 1 + MsgSize(g18());
        if (h1()) total += 1 + MsgSize(g20());
        if (h2()) total += 1 + StrSize(s28);
    }
    { int data = 4 * n38; total += 1 * n38 + data; }
    total += 1 * r40.n;
    for (int i = 0; i < r40.n; i++) total += MsgSize(*r40.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

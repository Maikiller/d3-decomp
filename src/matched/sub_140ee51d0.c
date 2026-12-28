/* 0x140ee51d0 */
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
    Rep r20;
    Sub *m38; const Sub &g38() const { return m38 ? *m38 : *def->m38; }
    Sub *m40; const Sub &g40() const { return m40 ? *m40 : *def->m40; }
    Sub *m48; const Sub &g48() const { return m48 ? *m48 : *def->m48; }
    Sub *m50; const Sub &g50() const { return m50 ? *m50 : *def->m50; }
    bool h0() const { return (has & 0x1u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    bool h3() const { return (has & 0x8u) != 0; }
    bool h4() const { return (has & 0x10u) != 0; }
    bool h5() const { return (has & 0x20u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0xffu) {
        if (h0()) total += 1 + MsgSize(g18());
        if (h2()) total += 1 + MsgSize(g38());
        if (h3()) total += 1 + MsgSize(g40());
        if (h4()) total += 1 + MsgSize(g48());
        if (h5()) total += 1 + MsgSize(g50());
    }
    total += 1 * r20.n;
    for (int i = 0; i < r20.n; i++) total += MsgSize(*r20.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

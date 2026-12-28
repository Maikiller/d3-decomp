/* 0x1409aa7d0 */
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
    Rep r18;
    Sub *m30; const Sub &g30() const { return m30 ? *m30 : *def->m30; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0x1feu) {
        if (h1()) total += 1 + MsgSize(g30());
        if (h2()) total += 2;
    }
    total += 1 * r18.n;
    for (int i = 0; i < r18.n; i++) total += MsgSize(*r18.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

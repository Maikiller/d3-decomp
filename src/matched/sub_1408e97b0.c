/* 0x1408e97b0 */
struct Sub { int ByteSize() const; };
struct Str { char *p; unsigned n; };
struct Rep { Sub **e; int n; Sub *Get(int i) const; };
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
    Str *s18; unsigned v20, v24; Str *s28; Rep r30;
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    bool h3() const { return (has & 0x8u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0xffu) {
        if (h0()) total += 1 + VarintSize32(v20);
        if (h1()) total += 1 + StrSize(s18);
        if (h2()) total += 1 + StrSize(s28);
        if (h3()) total += 1 + VarintSize32(v24);
    }
    total += 1 * r30.n;
    for (int i = 0; i < r30.n; i++) total += MsgSize(*r30.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

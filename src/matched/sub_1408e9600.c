/* 0x1408e9600 */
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
    Str *s18, *s20; unsigned v28, v2c, v30, v34; Str *s38; Rep r40; unsigned v58;
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    bool h3() const { return (has & 0x8u) != 0; }
    bool h4() const { return (has & 0x10u) != 0; }
    bool h5() const { return (has & 0x20u) != 0; }
    bool h6() const { return (has & 0x40u) != 0; }
    bool h7() const { return (has & 0x80u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0xffu) {
        if (h0()) total += 1 + StrSize(s18);
        if (h1()) total += 1 + StrSize(s20);
        if (h2()) total += 1 + VarintSize32(v28);
        if (h3()) total += 1 + VarintSize32(v2c);
        if (h4()) total += 1 + VarintSize32(v30);
        if (h5()) total += 1 + VarintSize32(v34);
        if (h6()) total += 1 + VarintSize32(v58);
        if (h7()) total += 1 + StrSize(s38);
    }
    total += 1 * r40.n;
    for (int i = 0; i < r40.n; i++) total += MsgSize(*r40.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

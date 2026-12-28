/* 0x1409cd4f0 */
#include <stddef.h>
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
__forceinline size_t VarintSizeZ(unsigned v) { return v < 0x80 ? 1 : VarintSize32Fallback(v); }
__forceinline size_t StringSize(const Str &s) { return VarintSizeZ(s.n) + s.n; }
struct M {
    void *vt; Meta meta; unsigned has; int cached;
    Sub *m18; const Sub &g18() const { return m18 ? *m18 : *def->m18; }
    Str *s20; Rep r28;
    Sub *m40; const Sub &g40() const { return m40 ? *m40 : *def->m40; }
    int v48;
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    bool h4() const { return (has & 0x10u) != 0; }
    static M *def;
    int ByteSize();
};
int M::ByteSize() {
    int total = 0;
    if (has & 0xffu) {
        if (h0()) total += 1 + MsgSize(g18());
        if (h1()) total += 1 + StringSize(*s20);
        if (h2()) total += 1 + Int32Size(v48);
        if (h4()) total += 1 + MsgSize(g40());
    }
    total += 1 * r28.n;
    for (int i = 0; i < r28.n; i++) total += MsgSize(*r28.Get(i));
    if (meta.p && meta.p->b) total += UnknownSize(&meta);
    cached = total;
    return total;
}

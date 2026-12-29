typedef unsigned __int64 u64;
extern "C" { extern char g_14113bf10[], g_14108b940[]; extern char *g_1418098d8; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct R { char z; void sub_14071e3b0(const R &); void MergeFrom(const R &o) { sub_14071e3b0(o); } };
struct sub_1409e2b30 {
    char d[0x28];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_1409e2b30();
    void sub_1409e3210(const sub_1409e2b30 &);
};
struct Msg {
    void *vt; char unk[8]; unsigned has[1]; sub_1409e2b30 *x; R rep;
    bool has_x() const { return (has[0] & 1u) != 0; }
    sub_1409e2b30 *mutable_x() { has[0] |= 1u; if (!x) x = new sub_1409e2b30; return x; }
    const sub_1409e2b30 &get_x() const { return x ? *x : *((Msg *)g_1418098d8)->x; }
    void sub_1409c2970(const Msg &from);
};
void Msg::sub_1409c2970(const Msg &from)
{
    !(&from == this) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14113bf10, 0xbbe).sub_140ad1360(g_14108b940));
    R *a = &rep; a->sub_14071e3b0(from.rep);
    if (from.has[0] & 0xff) {
        if (from.has_x()) { sub_1409e2b30 *m = mutable_x(); m->sub_1409e3210(from.get_x()); }
    }
    sub_140af7270((char *)this + 0x8, (const char *)&from + 0x8);
}

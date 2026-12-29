typedef unsigned __int64 u64;
extern "C" { extern char g_141131a60[], g_14108b940[]; extern char *g_141808de8; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct R { char z; void sub_140933670(const R &); void MergeFrom(const R &o) { sub_140933670(o); } };
struct sub_140971e40 {
    char d[0x20];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_140971e40();
    void sub_140976930(const sub_140971e40 &);
};
struct Msg {
    void *vt; char unk[8]; unsigned has[1]; sub_140971e40 *x; R rep;
    bool has_x() const { return (has[0] & 1u) != 0; }
    sub_140971e40 *mutable_x() { has[0] |= 1u; if (!x) x = new sub_140971e40; return x; }
    const sub_140971e40 &get_x() const { return x ? *x : *((Msg *)g_141808de8)->x; }
    void sub_14097e9e0(const Msg &from);
};
void Msg::sub_14097e9e0(const Msg &from)
{
    !(&from == this) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141131a60, 0x6bf).sub_140ad1360(g_14108b940));
    R *a = &rep; a->sub_140933670(from.rep);
    if (from.has[0] & 0xff) {
        if (from.has_x()) { sub_140971e40 *m = mutable_x(); m->sub_140976930(from.get_x()); }
    }
    sub_140af7270((char *)this + 0x8, (const char *)&from + 0x8);
}

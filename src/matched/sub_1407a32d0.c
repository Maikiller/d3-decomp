typedef unsigned __int64 u64;
extern "C" { extern char g_1410b49a0[], g_14108b940[]; extern char *g_14178f458; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct R { char z; void sub_140782d20(const R &); void MergeFrom(const R &o) { sub_140782d20(o); } };
struct sub_1408aa960 {
    char d[0x28];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_1408aa960();
    void sub_1408ada20(const sub_1408aa960 &);
};
struct Msg {
    void *vt; char unk[8]; unsigned has[1]; sub_1408aa960 *x; R rep;
    bool has_x() const { return (has[0] & 1u) != 0; }
    sub_1408aa960 *mutable_x() { has[0] |= 1u; if (!x) x = new sub_1408aa960; return x; }
    const sub_1408aa960 &get_x() const { return x ? *x : *((Msg *)g_14178f458)->x; }
    void sub_1407a32d0(const Msg &from);
};
void Msg::sub_1407a32d0(const Msg &from)
{
    !(&from == this) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x11e2).sub_140ad1360(g_14108b940));
    R *a = &rep; a->sub_140782d20(from.rep);
    if (from.has[0] & 0xff) {
        if (from.has_x()) { sub_1408aa960 *m = mutable_x(); m->sub_1408ada20(from.get_x()); }
    }
    sub_140af7270((char *)this + 0x8, (const char *)&from + 0x8);
}

typedef unsigned __int64 u64;
extern "C" { extern char g_14112cd50[], g_14108b940[]; extern char *g_141808808; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct R { char z; void sub_1406d9d40(const R &); void MergeFrom(const R &o) { sub_1406d9d40(o); } };
struct sub_14095b2b0 {
    char d[0x30];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_14095b2b0();
    void sub_14095d040(const sub_14095b2b0 &);
};
struct Msg {
    void *vt; char unk[8]; unsigned has[1]; sub_14095b2b0 *x; R rep;
    bool has_x() const { return (has[0] & 1u) != 0; }
    sub_14095b2b0 *mutable_x() { has[0] |= 1u; if (!x) x = new sub_14095b2b0; return x; }
    const sub_14095b2b0 &get_x() const { return x ? *x : *((Msg *)g_141808808)->x; }
    void sub_14095d2c0(const Msg &from);
};
void Msg::sub_14095d2c0(const Msg &from)
{
    !(&from == this) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14112cd50, 0x6a0).sub_140ad1360(g_14108b940));
    R *a = &rep; a->sub_1406d9d40(from.rep);
    if (from.has[0] & 0xff) {
        if (from.has_x()) { sub_14095b2b0 *m = mutable_x(); m->sub_14095d040(from.get_x()); }
    }
    sub_140af7270((char *)this + 0x8, (const char *)&from + 0x8);
}

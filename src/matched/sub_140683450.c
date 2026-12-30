struct sub_14020b7b0 { char d[0x20]; ~sub_14020b7b0(); };
struct Mid { sub_14020b7b0 n; __forceinline ~Mid() {} };
struct Text { Mid n; __forceinline ~Text() {} };
Text sub_14049e7c0();
extern "C" { extern char g_141074c20[]; void sub_140569a10(void *, const char *, int, const Text &); }
struct Guild {
    void *vt;
    char p[0x8];
    void *club;
    void sub_140683030(void **, void *, void *);
};
struct Vt0 { int (*check)(Guild *); };
typedef int (*Perm)(Guild *, int);
extern "C" void sub_140683450(Guild *g, void *desc, void *cb)
{
    if (!g->club) {
        sub_140569a10(cb, g_141074c20, 0x4de18, sub_14049e7c0());
    } else if (!(*(int (***)(Guild *))g)[0](g)) {
        sub_140569a10(cb, g_141074c20, 0x4de45, sub_14049e7c0());
    } else if (!(*(Perm **)g)[0xc8 / 8](g, 0xf)) {
        sub_140569a10(cb, g_141074c20, 0x4de24, sub_14049e7c0());
    } else {
        void *club = g->club;
        g->sub_140683030(&club, desc, cb);
    }
}

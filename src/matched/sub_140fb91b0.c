struct Tag {};
extern "C" void **g_14146d1e0;
extern "C" __int64 g_14146d1e8;
extern "C" unsigned __int64 g_14146d1f0;
extern "C" void sub_140113190(void **, void **, Tag);
extern void sub_140175be0(void *);
extern "C" void sub_140fb91b0(void) {
    Tag tag;
    sub_140113190(g_14146d1e0, g_14146d1e0 + g_14146d1e8, tag);
    if (!(g_14146d1f0 & 0x8000000000000000)) {
        sub_140175be0(g_14146d1e0);
        g_14146d1e0 = 0;
    }
}

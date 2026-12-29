struct Desc { char d[0xc0]; Desc(); Desc(const char *, void *, int, void *, int); };
extern "C" Desc *sub_140189770(Desc *, const char *, void *, int, int, int);
extern "C" void *g_1413e02c0, *g_1413e03b0, *g_1413e0380;
static __forceinline Desc &make2() { __declspec(align(8)) char t[sizeof(Desc)]; return *sub_140189770((Desc *)t, "", g_1413e03b0, 0x18, 0x20, 4294967284); }
Desc g_1417ee6b0[3] = {
    Desc("", g_1413e02c0, 0xc, 0, 0),
    make2(),
    Desc(0, g_1413e0380, 0x20, 0, 0),
};

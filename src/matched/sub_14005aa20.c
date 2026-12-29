struct Desc { char d[0xc0]; Desc(); Desc(const char *, void *, int, void *, int); };
extern "C" Desc *sub_140189770(Desc *, const char *, void *, int, int, int);
extern "C" void *g_1413e02c0, *g_1413f98b0, *g_1413e0380;
static __forceinline Desc &make2() { __declspec(align(8)) char t[sizeof(Desc)]; return *sub_140189770((Desc *)t, "", g_1413f98b0, 0x10, 0x21, 8); }
Desc g_141705300[3] = {
    Desc("", g_1413e02c0, 0x18, 0, 0),
    make2(),
    Desc(0, g_1413e0380, 0x28, 0, 0),
};

struct Path {
    unsigned __int64 hash;
    char name[0x208];
    void sub_1401ba4e0(unsigned __int64, const char *);
    __forceinline Path &operator=(const Path &o) { if (this != &o) sub_1401ba4e0(o.hash, o.name); return *this; }
};
struct Widget { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void show(int); };
extern char *g_14167da48;
extern __int64 g_1414cb3d0;
extern "C" char g_141050d08[];
extern "C" int sub_14019cd20(const Path *);
Path sub_1401ba5a0(const Path &, const char *);
extern "C" Widget *sub_140197d90(const Path *);
extern "C" const Path *sub_1401ba3b0();
extern "C" const Path *sub_140197f30();
void sub_1403fc4a0()
{
    if (sub_14019cd20((Path *)(g_14167da48 + 0x210))) {
        Path *cur = (Path *)(g_14167da48 + 0x210);
        if (cur->hash != *(unsigned __int64 *)(g_14167da48 + 0x8))
            sub_140197d90(&sub_1401ba5a0(*cur, g_141050d08))->show(0);
    }
    *(Path *)(g_14167da48 + 0x210) = *sub_1401ba3b0();
    const Path *sel = sub_140197f30();
    if (sub_14019cd20(sel) && *(__int64 *)((char *)sub_140197d90(sel) + 0x238) == g_1414cb3d0) {
        sub_140197d90(&sub_1401ba5a0(*sel, g_141050d08))->show(1);
        *(Path *)(g_14167da48 + 0x210) = *sel;
    }
}

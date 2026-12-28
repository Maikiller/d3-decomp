struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(int x); };
extern Obj *sub_1402971a0(void);
extern int sub_1406ed110(void);
extern int sub_1401c4ca0(void);
extern unsigned int dword_141707b10;
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long);
extern void *sub_1401c4770(void *a, unsigned short id);
extern const char *sub_14017dce0(void *s);
extern void sub_1406f2c90(const char *s, void *o, Obj *p);

Obj *sub_140297840(void *a, void *b)
{
    void *o;
    Obj *p = sub_1402971a0();
    p->v9(1);
    o = 0;
    if (!sub_1406ed110()) {
        if (sub_1401c4ca0() == -1)
            return 0;
        unsigned short id = (unsigned short)sub_1401c4ca0();
        o = sub_1401c4770(**(void ***)(*(char **)*(char ***)TlsGetValue(dword_141707b10) + 0x198), id);
    }
    sub_1406f2c90(sub_14017dce0(b), o, p);
    return p;
}

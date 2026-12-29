extern "C" char *g_1416f5250;
extern "C" char g_1414ddac0[];
extern "C" void *sub_1401ba3b0(char *);
extern "C" void sub_1403e7010(void *);
extern "C" void *sub_140198140(void *);
extern "C" void *sub_14017dce0(void *);
extern "C" void sub_14017db80(void *);
struct Str { char d[0x20]; ~Str() { sub_14017db80(this); } };
extern "C" Str sub_1401fbaf0(unsigned);
struct V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36(void *, int);
};
extern "C" void sub_1403e7630(char *p) {
    unsigned n = *(unsigned *)(g_1416f5250 + 0x54);
    unsigned i = *(unsigned *)(p + 0x4);
    if (i < n) {
        sub_1403e7010(sub_1401ba3b0(p));
        return;
    }
    unsigned q = (i - n) / 60;
    void *obj = sub_140198140(g_1414ddac0);
    ((V *)obj)->m36(sub_14017dce0(&sub_1401fbaf0(q)), 0);
}

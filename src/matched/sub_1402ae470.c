extern "C" void sub_14017db80(void *);
extern "C" char g_140fe6110;
struct Str {
    char d[0x18];
    ~Str() { sub_14017db80(this); }
};
struct IBase {
    void *table;
    char pad[0x10];
    ~IBase() {}
};
struct Mid : IBase {
    Str a;
    char pad2[0x8];
    Str b;
    ~Mid() { table = &g_140fe6110; }
};
struct Wrap : Mid {
    ~Wrap() {}
};
struct Inner {
    Wrap w;
    ~Inner() {}
};
struct Outer {
    char p0[0x8];
    Str a;
    char p1[0x18];
    Str b;
    Inner inner;
};
extern "C" void sub_1402ae470(Outer *p) {
    p->~Outer();
}

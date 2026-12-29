extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
extern "C" void *g_141063ad0[];
struct Buf {
    void *p;
    char pad[0x8];
    long long cap;
    ~Buf() { if (cap >= 0) sub_140175be0(p); }
};
struct Data {
    Buf a;
    char pad[0x10];
    Buf b;
    char pad2[0x10];
};
struct Opt {
    char storage[0x50];
    bool has;
    ~Opt() { if (has) ((Data *)storage)->~Data(); }
};
struct W {
    Opt o;
    ~W() {}
};
struct W2 {
    W w;
    ~W2() {}
};
struct Obj {
    void *vt;
    W2 w;
    ~Obj() { vt = g_141063ad0; }
};
extern "C" Obj *sub_14056ca10(Obj *p, unsigned flags)
{
    p->~Obj();
    if (flags & 0x1)
        sub_140175470(p, 0x70);
    return p;
}

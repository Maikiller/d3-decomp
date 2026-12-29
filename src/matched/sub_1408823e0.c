extern "C" void *g_1417a5f20, *g_1417657d0;
extern "C" char *sub_1406fe1c0(void *, int, int);
extern "C" void sub_1406ff870(void *, char **);
extern "C" int sub_140882340(int, char *, int, int);
extern "C" int sub_14072f740(void *, int);
struct Ref { int id; short index; };
__forceinline void release(void *mgr, char *p) { sub_1406ff870(mgr, &p); }
struct HandleA {
    char *p;
    HandleA(int id) : p(sub_1406fe1c0(g_1417a5f20, id, 0)) {}
    ~HandleA() { release(g_1417a5f20, p); }
};
struct HandleB {
    char *p;
    HandleB(int id) : p(sub_1406fe1c0(g_1417657d0, id, 0)) {}
    ~HandleB() { release(g_1417657d0, p); }
};
extern "C" int sub_1408823e0(int a, Ref *r, int b, int c)
{
    if (r->id != -1) {
        HandleA h(r->id);
        int i = r->index;
        if (i >= 0 && i < *(int *)(h.p + 0x20))
            return sub_140882340(a, *(char **)(h.p + 0x18) + (__int64)i * 0xd0, b, c);
    }
    HandleB h(a);
    return sub_14072f740(*(void **)(h.p + 0x60), b);
}

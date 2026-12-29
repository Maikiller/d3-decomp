extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
extern "C" void *g_14180aec8;
extern "C" void *g_1417a8ca8;
struct S {
    void *p; __int64 size, cap; char pad[0x10];
    ~S() { if (cap >= 0) sub_140175be0(p); }
    void operator delete(void *q, unsigned __int64 n) { sub_140175470(q, n); }
};
struct V { virtual ~V(); };
extern "C" void sub_14086a510(char *p) {
    S *s = *(S **)(p + 0x70);
    if (s != g_14180aec8)
        delete s;
    if (p != g_1417a8ca8) {
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
        delete *(V **)(p + 0x30);
        delete *(V **)(p + 0x50);
        delete *(V **)(p + 0x90);
    }
}

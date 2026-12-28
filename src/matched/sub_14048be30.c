extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_1402a2b50 { char c[0x18]; ~sub_1402a2b50(); };
struct W {
    sub_1402a2b50 m;
    void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" W *g_1416c5f08;
extern "C" void sub_14048be30() {
    delete g_1416c5f08;
    g_1416c5f08 = 0;
}

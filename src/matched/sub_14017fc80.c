extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_14017fc20 { char c[0x58]; ~sub_14017fc20(); };
struct W {
    sub_14017fc20 m;
    void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" W *g_14146deb0;
extern "C" void sub_14017fc80() {
    delete g_14146deb0;
    g_14146deb0 = 0;
}

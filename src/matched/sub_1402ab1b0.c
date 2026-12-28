extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_1402aaf60 { char c[0x140]; ~sub_1402aaf60(); };
struct W {
    sub_1402aaf60 m;
    void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" W *g_14166eef8;
extern "C" void sub_1402ab1b0() {
    delete g_14166eef8;
    g_14166eef8 = 0;
}

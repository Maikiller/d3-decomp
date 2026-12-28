extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_1401ff7f0 { char c[0x20]; ~sub_1401ff7f0(); };
struct W {
    sub_1401ff7f0 m;
    void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" W *g_14180af80;
extern "C" void sub_140adb6b0() {
    delete g_14180af80;
    g_14180af80 = 0;
}

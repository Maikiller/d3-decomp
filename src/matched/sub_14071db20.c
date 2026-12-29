void *sub_140175460(unsigned __int64);
struct sub_14071d5b0 {
    char d[0xf8];
    sub_14071d5b0();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" sub_14071d5b0 *g_141707b00;
extern "C" void sub_14071db20() { g_141707b00 = new sub_14071d5b0; }

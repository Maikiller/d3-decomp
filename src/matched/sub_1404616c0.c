extern "C" {
    void *sub_140175460(unsigned __int64);
    void sub_1404618c0(void);
    extern int *g_1416c5c98;
    void sub_1404616c0(void *ctx) {
        int *volatile allocation;
        int *p = (int *)sub_140175460(4);
        allocation = p;
        if (p) *p = 0;
        g_1416c5c98 = p;
        sub_1404618c0();
    }
}

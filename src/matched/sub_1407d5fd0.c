extern void *g_1417915a0;
void sub_1407d5540(void*), sub_140175470(void*, size_t);
void sub_1407d5fd0(void) {
    void *p = g_1417915a0;
    if (p) {
        sub_1407d5540(p);
        sub_140175470(p, 0x78);
        g_1417915a0 = 0;
    }

}

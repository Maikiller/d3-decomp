struct Object { virtual ~Object(); };
extern Object *g_141808b38, *g_141808b70, *g_141808b40, *g_141808b88, *g_141808b48, *g_141808b98;
extern void *g_141808b78;
void sub_140175470(void *, size_t);
void sub_1409711a0() {
    delete g_141808b38;
    sub_140175470(g_141808b78, 0x30);
    delete g_141808b70;
    delete g_141808b40;
    delete g_141808b88;
    delete g_141808b48;
    delete g_141808b98;
}

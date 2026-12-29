struct Object { virtual ~Object(); };
extern Object *g_141872910, *g_141872948, *g_141872918, *g_141872960, *g_141872920, *g_141872970;
extern void *g_141872950;
void sub_140175470(void *, size_t);
void sub_140f2da90() {
    delete g_141872910;
    sub_140175470(g_141872950, 0x10);
    delete g_141872948;
    delete g_141872918;
    delete g_141872960;
    delete g_141872920;
    delete g_141872970;
}

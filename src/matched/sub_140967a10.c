struct V { virtual ~V(); };
extern "C" void *g_1418088d0;
extern "C" void sub_140967a10(char *p) {
    if (p != g_1418088d0) {
        delete *(V **)(p + 0x18);
        delete *(V **)(p + 0x20);
        delete *(V **)(p + 0x28);
    }
}
